#include "kspectrumtools.h"

KSpectrumTools::KSpectrumTools()
{
  KDevLogger::getInstance().logEvent("KSpectrumTools object constructed");
}

KSpectrumTools::~KSpectrumTools()
{
  KDevLogger::getInstance().logEvent("KSpectrumTools object destructed");
}

std::vector<Peak> KSpectrumTools::find_peaks_prominence(const std::vector<double>& a_data,
                                                        double a_min_prominence,
                                                        size_t a_min_distance) 
{
  std::vector<Peak> candidates;
  if (a_data.size() < 3) return candidates;

  //Find all local maxima (handles flat plateaus by taking the midpoint)
  for (size_t i = 1; i < a_data.size() - 1; ) 
  {
    if (a_data[i] > a_data[i - 1]) 
    {
      size_t left_edge = i;
      while (i + 1 < a_data.size() && a_data[i] == a_data[i + 1]) 
      {
        ++i; // Walk across flat plateau
      }
      if (i + 1 < a_data.size() && a_data[i] > a_data[i + 1])  
      {
        size_t peak_idx = (left_edge + i) / 2;
        double peak_val = a_data[peak_idx];

        //Scan left until hitting a value strictly higher than peak_val
        double left_min = peak_val;
        for (size_t l = peak_idx; l > 0; --l) 
        {
          left_min = std::min(left_min, a_data[l - 1]);
          if (a_data[l - 1] > peak_val) break;
        }

        //Scan right until hitting a value strictly higher than peak_val
        double right_min = peak_val;
        for (size_t r = peak_idx + 1; r < a_data.size(); ++r) 
        {
          right_min = std::min(right_min, a_data[r]);
          if (a_data[r] > peak_val) break;
        }

        //Prominence is drop to the higher of the two surrounding valleys
        double prom = peak_val - std::max(left_min, right_min);
        if (prom >= a_min_prominence) 
        {
          candidates.push_back({peak_idx, peak_val, prom});
        }
      }
    }
    ++i;
  }

  // Apply minimum distance filter (keep tallest peaks first)
  if (a_min_distance > 1 && candidates.size() > 1) 
  {
    std::sort(candidates.begin(), candidates.end(),
              [](const Peak& a, const Peak& b) { return a.value > b.value; });

    std::vector<Peak> filtered;
    for (const auto& cand : candidates) 
    {
      bool too_close = false;
      for (const auto& kept : filtered) 
      {
        size_t dist = (cand.index > kept.index)
                          ? (cand.index - kept.index)
                          : (kept.index - cand.index);
        if (dist < a_min_distance) 
        {
          too_close = true;
          break;
        }
      }
        if (!too_close) filtered.push_back(cand);
    }

    //Restore original left-to-right index order
    std::sort(filtered.begin(), filtered.end(),
              [](const Peak& a, const Peak& b) { return a.index < b.index; });
    return filtered;
  }

  return candidates;
}


bool KSpectrumTools::is_pu_present(const std::vector<double>& a_data)
{

  const std::vector<double>& energies = KFileManager::getInstance().m_XRFSampData.m_energies;
  if (energies.size() != a_data.size() || a_data.empty()) { return false; }
  
  std::vector<Peak> peaks = find_peaks_prominence(a_data, 0.01, 10);
  //const float offset = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(0);
  //const float linear = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(1);
  //const float quadratic = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(2);
  bool foundPuKalpha2 = false;
  bool foundPuKalpha1 = false;
  bool foundPuKbeta1  = false;

  for(const auto& peak : peaks)
  {
    //double energy = offset + linear*peak.index + quadratic*peak.index*peak.index;
    const double energy = energies[peak.index];
    if (!foundPuKalpha2 && is_peak_present(energy, KAtomicData::m_puKalpha2_energy)) 
    {
      foundPuKalpha2 = true;
    }
    if (!foundPuKalpha1 && is_peak_present(energy, KAtomicData::m_puKalpha1_energy)) 
    {
      foundPuKalpha1 = true;
    }
    if (!foundPuKbeta1 && is_peak_present(energy, KAtomicData::m_puKbeta1_energy)) 
    {
      foundPuKbeta1 = true;
    }
    //exit ionce all three are found
    if (foundPuKalpha2 && foundPuKalpha1 && foundPuKbeta1) 
    {
        return true;
    }
  }

  return false;
}

bool KSpectrumTools::is_peak_present(double a_a, double a_b, double a_epsilon) 
{
  return std::abs(a_a - a_b) <= a_epsilon;
}

std::vector<double> KSpectrumTools::normalize_data(const std::vector<double>& a_data)
{
  std::vector<double> normalizedData;
  double maxVal = 0.0;

  if (!a_data.empty()) 
  {
    auto max_it = std::max_element(a_data.begin(), a_data.end());
    maxVal = *max_it;
  }
  
  if (maxVal <= 0.0) 
  { 
    return std::vector<double>(a_data.size(), 0.0); 
  }
  
  for(int i=0; i<a_data.size(); i++)
  {
    normalizedData.push_back(a_data.at(i)/maxVal);
  }

  return normalizedData;
}