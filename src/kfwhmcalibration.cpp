#include "kfwhmcalibration.h"

template <typename T>
T roi_model(double x, double x0, const KFitROI& roi, bool sharedSigma,
            const T* amps, const T* sigmas, const T* tail)
{
  T m = tail[1] + tail[2] * T(x - x0);
  for (std::size_t i = 0; i < roi.m_lines.size(); ++i)
  {
    const KFitLine& l = roi.m_lines[i];
    m += amps[i] * KXRFSourceTerm::czosnyka_voigt<T>(
             T(x), T(l.m_lambda_keV), sigmas[sharedSigma ? 0 : i],
             T(l.m_energy_keV) + tail[0]);
  }
  return m;
}

namespace
{
  struct RoiFitCost
  {
    RoiFitCost(double x, double y, double x0, const KFitROI* roi, bool shared)
      : x_(x), y_(y), x0_(x0), roi_(roi), shared_(shared) {}
  
    template <typename T>
    bool operator()(T const* const* p, T* r) const
    {
      const T model = roi_model<T>(x_, x0_, *roi_, shared_, p[0], p[1], p[2]);
      r[0] = (T(y_) - model) / T(std::sqrt(std::max(y_, 1.0)));
      return true;
    }
    double x_, y_, x0_;
    const KFitROI* roi_;
    bool shared_;
  };
}

KFWHMCalibration::KFWHMCalibration()
{
  KDevLogger::getInstance().logEvent("KFWHMCalibration object constructed");
}

KFWHMCalibration::~KFWHMCalibration()
{
  KDevLogger::getInstance().logEvent("KFWHMCalibration object destructed");
}

void KFWHMCalibration::send(int a_message)
{
}

void KFWHMCalibration::receive(int a_message)
{
}


double KFWHMCalibration::calc_fwhm(double a_energy, double a_A1, double a_A2, double a_A3)
{
  return std::sqrt(a_A1 + a_A2*a_A2 + a_A3/a_energy);
}

std::vector<KFitROI> KFWHMCalibration::build_fit_rois(bool a_puPresent)
{
  // eV -> keV for the natural (Lorentzian) width. The yield only seeds start values.
  auto L = [](double a_energy, double a_width_eV, double a_yield)
  {
    return KFitLine{a_energy, a_width_eV / 1000.0, a_yield};
  };

  std::vector<KFitROI> rois;

  // ROI1: U Ka2 only. Always used.
  {
    KFitROI roi;
    roi.m_name     = "U Ka2";
    roi.m_lo_keV   = 93.6;
    roi.m_hi_keV   = 95.8;
    roi.m_mainLine = 0;
    roi.m_slot = 0;
    roi.m_lines.push_back(L(KAtomicData::m_uKalpha2_energy, KAtomicData::m_uKalpha2_width, KAtomicData::m_uKalpha2_yield));
    rois.push_back(roi);
  }

  // ROI2: U Ka1 + Pu Ka2. Always used. Pu Ka2 is only modelled if Pu is present.
  {
    KFitROI roi;
    roi.m_name     = "U Ka1";
    roi.m_lo_keV   = 97.3;
    roi.m_hi_keV   = 100.5;
    roi.m_mainLine = 0;                       // U Ka1 gives the reported width
    roi.m_slot = 1;
    roi.m_lines.push_back(L(KAtomicData::m_uKalpha1_energy, KAtomicData::m_uKalpha1_width, KAtomicData::m_uKalpha1_yield));
    if (a_puPresent)
    {
      roi.m_lines.push_back(L(KAtomicData::m_puKalpha2_energy, KAtomicData::m_puKalpha2_width, 1.0));
    }
    rois.push_back(roi);
  }

  // ROI3: Pu Ka1 only. Only used if Pu is present.
  if (a_puPresent)
  {
    KFitROI roi;
    roi.m_name       = "Pu Ka1";
    roi.m_lo_keV     = 102.5;
    roi.m_hi_keV     = 105.0;
    roi.m_mainLine   = 0;
    roi.m_slot = 2;
    roi.m_lines.push_back(L(KAtomicData::m_puKalpha1_energy, KAtomicData::m_puKalpha1_width, 1.0));
    rois.push_back(roi);
  }

  // ROI4: U Kb1 + U Kb3. Always used. Kb1 is the stronger line, so it is the main line.
  {
    KFitROI roi;
    roi.m_name     = "U Kb1";
    roi.m_lo_keV   = 109.2;
    roi.m_hi_keV   = 112.8;
    roi.m_mainLine = 0;
    roi.m_slot = 3;
    roi.m_lines.push_back(L(KAtomicData::m_uKbeta1_energy, KAtomicData::m_uKbeta1_width, KAtomicData::m_uKbeta1_yield));
    roi.m_lines.push_back(L(KAtomicData::m_uKbeta3_energy, KAtomicData::m_uKbeta3_width, KAtomicData::m_uKbeta3_yield));
    rois.push_back(roi);
  }

  return rois;
}

KLineFitResult KFWHMCalibration::fit_roi(const std::vector<double>& a_energies,
                                         const std::vector<double>& a_counts,
                                         const KFitROI& a_roi,
                                         double a_sigmaGuess_keV,
                                         bool a_sharedSigma)
{
  KLineFitResult result;
  result.m_name = a_roi.m_name;
  result.m_roiSlot = a_roi.m_slot;
  if (a_roi.m_lines.empty()) 
  { 
    return result; 
  }

  const std::size_t numLines  = a_roi.m_lines.size();
  const std::size_t numSigmas = a_sharedSigma ? 1 : numLines;
  const std::size_t mainLine  = static_cast<std::size_t>(a_roi.m_mainLine);
  const std::size_t mainSigma = a_sharedSigma ? 0 : mainLine;
  const KFitLine& main = a_roi.m_lines[mainLine];
  const int numParams  = static_cast<int>(numLines + numSigmas + 3);

  //parameter blocks: amplitudes, sigmas, tail = {shift, background offset, background slope}
  std::vector<double> amps(numLines, 1.0);
  std::vector<double> sigmas(numSigmas, a_sigmaGuess_keV);
  std::vector<double> tail(3, 0.0);

  //collect the channels inside the ROI
  for (std::size_t i = 0; i < a_energies.size(); ++i)
  {
    if (a_energies[i] < a_roi.m_lo_keV || a_energies[i] > a_roi.m_hi_keV) 
    { 
      continue; 
    }
    result.m_fitROIEnergies.push_back(a_energies[i]);
    result.m_fitROIDataCounts.push_back(a_counts[i]);
  }
  const int n = static_cast<int>(result.m_fitROIEnergies.size());
  result.m_numChannels = n;
  result.m_centroid_keV = main.m_energy_keV;
  if (n < numParams + 4) 
  { 
    return result;   // too few channels for the number of free parameters
  }

  //start values
  //background: mean of the 3 channels at each edge, linear between them
  double bgLow = 0.0, bgHigh = 0.0;
  for (int i = 0; i < 3; ++i)
  {
    bgLow  += result.m_fitROIDataCounts[i]         / 3.0;
    bgHigh += result.m_fitROIDataCounts[n - 1 - i] / 3.0;
  }
  const double span = std::max(a_roi.m_hi_keV - a_roi.m_lo_keV, 1e-6);
  //model background = tail[1] + tail[2]*(x - x0), x0 = main line energy
  tail[2] = (bgHigh - bgLow) / span;
  tail[1] = bgLow + tail[2] * (main.m_energy_keV - a_roi.m_lo_keV);

  //amplitude of each line: (height near the line - bg) / Voigt value at the centre
  for (std::size_t j = 0; j < numLines; ++j)
  {
    const KFitLine& l = a_roi.m_lines[j];
    double height = 0.0;
    for (int i = 0; i < n; ++i)
    {
      if (std::abs(result.m_fitROIEnergies[i] - l.m_energy_keV) <= 0.3)
      {
        height = std::max(height, result.m_fitROIDataCounts[i]);
      }
    }
    const double bgHere = tail[1] + tail[2] * (l.m_energy_keV - main.m_energy_keV);
    const double shape  = KXRFSourceTerm::czosnyka_voigt<double>(
        l.m_energy_keV, l.m_lambda_keV, a_sigmaGuess_keV, l.m_energy_keV);
    amps[j] = std::max(1.0, (height - bgHere) / std::max(shape, 1e-12));
  }
  //build the problem: one residual per channel, three parameter blocks
  ceres::Problem problem;
  for (int i = 0; i < n; ++i)
  {
    auto* cost = new ceres::DynamicAutoDiffCostFunction<RoiFitCost>(
        new RoiFitCost(result.m_fitROIEnergies[i], result.m_fitROIDataCounts[i],
                       main.m_energy_keV, &a_roi, a_sharedSigma));
    cost->AddParameterBlock(static_cast<int>(numLines));
    cost->AddParameterBlock(static_cast<int>(numSigmas));
    cost->AddParameterBlock(3);
    cost->SetNumResiduals(1);
    problem.AddResidualBlock(cost, nullptr, amps.data(), sigmas.data(), tail.data());
  }

  //bounds
  for (std::size_t j = 0; j < numLines; ++j)
  {
    problem.SetParameterLowerBound(amps.data(), static_cast<int>(j), 0.0);
  }
  for (std::size_t j = 0; j < numSigmas; ++j)
  {
    problem.SetParameterLowerBound(sigmas.data(), static_cast<int>(j), 0.03);
    problem.SetParameterUpperBound(sigmas.data(), static_cast<int>(j), 1.0);
  }
  problem.SetParameterLowerBound(tail.data(), 0, -0.3);   // shift
  problem.SetParameterUpperBound(tail.data(), 0,  0.3);

  ceres::Solver::Options options;
  options.linear_solver_type = ceres::DENSE_QR;
  options.max_num_iterations = 100;
  options.minimizer_progress_to_stdout = false;
  ceres::Solver::Summary summary;
  ceres::Solve(options, &problem, &summary);
  if (!summary.IsSolutionUsable()) 
  { 
    return result; 
  }

  //store the results (the main line gives the reported width)
  result.m_amplitude   = amps[mainLine];
  result.m_shift_keV   = tail[0];
  result.m_sigma_keV   = sigmas[mainSigma];
  result.m_energy_keV  = main.m_energy_keV + tail[0];
  result.m_chi2Red     = 2.0 * summary.final_cost / std::max(1, n - numParams);

  const double* ampPtr   = amps.data();
  const double* sigmaPtr = sigmas.data();
  const double* tailPtr  = tail.data();
  for (double e : result.m_fitROIEnergies)
  {
    result.m_fitROIModelCounts.push_back(
        roi_model<double>(e, main.m_energy_keV, a_roi, a_sharedSigma,
                          ampPtr, sigmaPtr, tailPtr));
  }

  //sigma error from the covariance of the sigma block
  ceres::Covariance::Options covOpt;
  ceres::Covariance cov(covOpt);
  std::vector<std::pair<const double*, const double*>> covBlocks;
  covBlocks.emplace_back(sigmas.data(), sigmas.data());
  if (cov.Compute(covBlocks, &problem))
  {
    std::vector<double> c(numSigmas * numSigmas);
    cov.GetCovarianceBlock(sigmas.data(), sigmas.data(), c.data());
    const double var = c[mainSigma * numSigmas + mainSigma];
    if (var > 0.0)
    {
      result.m_sigmaErr_keV = std::sqrt(var * std::max(1.0, result.m_chi2Red));
    }
  }

  const double s = sigmas[mainSigma];
  const bool onBound = (s <= 0.031) || (s >= 0.999) || (std::abs(tail[0]) >= 0.299);
  result.m_valid = !onBound && result.m_sigmaErr_keV > 0.0;
  return result;
}

KWidthModel KFWHMCalibration::fit_FWHM_model_debertin(const std::vector<KLineFitResult>& a_points)
{
  constexpr double k = 2.354820045;   // FWHM = k * sigma
  KWidthModel model;

  /*
    The weighted sums used in the closed-form solution
    w = weight, x = energy, y = fwhm*fwhm
    S = SUM(w)
    Sx = SUM(w*x)
    Sy = SUM(w*y)
    Sxx = SUM(w*x*x)
    Sxy = SUM(w*x*y)
  */
  double S = 0, Sx = 0, Sy = 0, Sxx = 0, Sxy = 0;
  int numPoints = 0;

  for (const KLineFitResult& point : a_points)
  {
    if (!point.m_valid) 
    { 
      continue; 
    }
    const double fwhm = k * point.m_sigma_keV;
    const double y = fwhm * fwhm;//just the y-axis variable
    const double sigmaY   = 2.0 * fwhm * (k * point.m_sigmaErr_keV);   // error on FWHM^2
    if (sigmaY <= 0.0) 
    { 
      continue;
    }
    const double weight = 1.0 / (sigmaY * sigmaY); 
    S += weight;  Sx += weight * point.m_energy_keV;  Sy += weight * y;
    Sxx += weight * point.m_energy_keV * point.m_energy_keV;
    Sxy += weight * point.m_energy_keV * y;
    ++numPoints;
  }

  model.m_numPoints = numPoints;
  if (numPoints == 0) 
  { 
    return model; 
  }

  if (numPoints == 1)   // one point: constant width, b = 0
  {
    model.m_a = Sy / S;
    model.m_b = 0.0;
    model.m_valid = (model.m_a > 0.0);
    return model;
  }

  const double determinant = S * Sxx - Sx * Sx;
  if (std::abs(determinant) < 1e-12) 
  { 
    return model; 
  }
  model.m_b = (S * Sxy - Sx * Sy) / determinant;
  model.m_a = (Sy - model.m_b * Sx) / S;
  model.m_valid = true;
  return model;
}

KWidthModel KFWHMCalibration::fit_u_lines(const std::vector<double>& a_energies,
                                          const std::vector<double>& a_counts,
                                          bool a_puPresent,
                                          std::vector<KLineFitResult>* a_pointsOut)
{
  constexpr double k = KWidthModel::k;   // FWHM = k * sigma
  std::vector<KLineFitResult> points;
  for (const KFitROI& roi : build_fit_rois(a_puPresent))
  {
    points.push_back(fit_roi(a_energies, a_counts, roi, 0.3));
  }

  //fit the model to the points
  KWidthModel model = fit_FWHM_model_debertin(points);

  //Check for outliers, reject them, then refit
  if (model.m_valid && model.m_numPoints >= 3)
  {
    for (KLineFitResult& point : points)
    {
      if (!point.m_valid)
      {
        continue;
      }
      const double fwhm       = k * point.m_sigma_keV;
      const double prediction = model.m_a + model.m_b * point.m_energy_keV;
      const double sigmaY     = 2.0 * fwhm * k * point.m_sigmaErr_keV;
      //drop any points > 3 sigma off the line
      if (std::abs(fwhm * fwhm - prediction) > 3.0 * sigmaY)
      {
        point.m_valid = false;
      }
    }
    model = fit_FWHM_model_debertin(points);
  }

  //points for plotting (the fit has to have produced an error estimate)
  for (const KLineFitResult& point : points)
  {
    if (point.m_sigmaErr_keV <= 0.0)
    {
      continue;
    }
    model.m_pointEnergies.push_back(point.m_energy_keV);
    model.m_pointFWHM.push_back(k * point.m_sigma_keV);
    model.m_pointFWHMErr.push_back(k * point.m_sigmaErr_keV);
    model.m_pointUsed.push_back(point.m_valid);
    model.m_pointNames.push_back(point.m_name);
  }

  if (a_pointsOut)
  {
    *a_pointsOut = points;
  }
  return model;
}