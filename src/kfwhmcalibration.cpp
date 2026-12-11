#include "kfwhmcalibration.h"

template <typename T>
T group_model(double a_x, double a_x0, const KLineGroup& a_group, const T* const p)
{
  T model = p[3] + p[4] * T(a_x - a_x0);
  for (const KFitLine& l : a_group.m_lines)
  {
    model += p[0] * T(l.m_weight) *
             KXRFSourceTerm::czosnyka_voigt<T>(T(a_x), T(l.m_lambda_keV),
                                               p[2], T(l.m_energy_keV) + p[1]);
  }
  return model;
}

namespace
{
  struct RoiFitCost
  {
    RoiFitCost(double a_x, double a_y, double a_x0, const KLineGroup* a_group)
      : x_(a_x), y_(a_y), x0_(a_x0), group_(a_group) {}

    template <typename T>
    bool operator()(const T* const p, T* residual) const
    {
      const T model = group_model<T>(x_, x0_, *group_, p);
      residual[0] = (T(y_) - model) / T(std::sqrt(std::max(y_, 1.0)));
      return true;
    }

    double x_, y_, x0_;
    const KLineGroup* group_;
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

std::vector<KLineGroup> KFWHMCalibration::build_u_line_groups()
{
  //using namespace KAtomicData;
  auto L = [](double e, double w_eV, double y) { return KFitLine{e, w_eV / 1000.0, y}; };

  std::vector<KLineGroup> g;
  g.push_back({"U Ka2", { L(KAtomicData::m_uKalpha2_energy, KAtomicData::m_uKalpha2_width, KAtomicData::m_uKalpha2_yield),
                          L(KAtomicData::m_uKalpha3_energy, KAtomicData::m_uKalpha3_width, KAtomicData::m_uKalpha3_yield) }});
  g.push_back({"U Ka1", { L(KAtomicData::m_uKalpha1_energy, KAtomicData::m_uKalpha1_width, KAtomicData::m_uKalpha1_yield) }});
  g.push_back({"U Kb1", { L(KAtomicData::m_uKbeta1_energy, KAtomicData::m_uKbeta1_width, KAtomicData::m_uKbeta1_yield),
                          L(KAtomicData::m_uKbeta3_energy, KAtomicData::m_uKbeta3_width, KAtomicData::m_uKbeta3_yield),
                          L(KAtomicData::m_uKbeta5_energy, KAtomicData::m_uKbeta5_width, KAtomicData::m_uKbeta5_yield) }});
  g.push_back({"U Kb2", { L(KAtomicData::m_uKbeta2_energy, KAtomicData::m_uKbeta2_width, KAtomicData::m_uKbeta2_yield),
                          L(KAtomicData::m_uKbeta4_energy, KAtomicData::m_uKbeta4_width, KAtomicData::m_uKbeta4_yield),
                          L(KAtomicData::m_uKO23_energy,   KAtomicData::m_uKO23_width,   KAtomicData::m_uKO23_yield),
                          L(KAtomicData::m_uKP23_energy,   KAtomicData::m_uKP23_width,   KAtomicData::m_uKP23_yield) }});
  return g;
}

KLineFitResult KFWHMCalibration::fit_line_group(const std::vector<double>& a_energies,
                                                const std::vector<double>& a_counts,
                                                const KLineGroup& a_group,
                                                double a_sigmaGuess_keV)
{
  KLineFitResult result;
  result.m_name = a_group.m_name;

  // strongest line = nominal centroid; window spans the group +/- 1.5 keV
  const KFitLine* main = &a_group.m_lines.front();
  double eLo = main->m_energy_keV, eHi = main->m_energy_keV;
  for (const KFitLine& l : a_group.m_lines)
  {
    if (l.m_weight > main->m_weight) { main = &l; }
    eLo = std::min(eLo, l.m_energy_keV);
    eHi = std::max(eHi, l.m_energy_keV);
  }
  eLo -= 1.5;  eHi += 1.5;

  // normalize weights so the main line has weight 1
  KLineGroup grp = a_group;
  for (KFitLine& l : grp.m_lines) { l.m_weight /= main->m_weight; }

  ceres::Problem problem;
  double p[5] = {0.0, 0.0, a_sigmaGuess_keV, 0.0, 0.0};
  double maxY = 0.0, edgeSum = 0.0;
  int n = 0;
  for (std::size_t i = 0; i < a_energies.size(); ++i)
  {
    const double e = a_energies[i];
    if (e < eLo || e > eHi) { continue; }
    ++n;
    maxY = std::max(maxY, a_counts[i]);
    problem.AddResidualBlock(
        new ceres::AutoDiffCostFunction<RoiFitCost, 1, 5>(
            new RoiFitCost(e, a_counts[i], main->m_energy_keV, &grp)),
        nullptr, p);
    //store ROI data for plotting later
    result.m_fitROIEnergies.push_back(a_energies[i]);
    result.m_fitROIDataCounts.push_back(a_counts[i]);
  }
  result.m_numChannels = n;
  if (n < 12) { return result; }   // too few channels (5 params)

  p[3] = std::max(0.0, a_counts[0] * 0.0 + maxY * 0.05);   // crude bg start
  p[0] = maxY * a_sigmaGuess_keV * 2.5;                    // rough area-ish start
  problem.SetParameterLowerBound(p, 0, 0.0);
  problem.SetParameterLowerBound(p, 1, -0.3);
  problem.SetParameterUpperBound(p, 1,  0.3);
  problem.SetParameterLowerBound(p, 2,  0.03);
  problem.SetParameterUpperBound(p, 2,  1.0);

  ceres::Solver::Options options;
  options.linear_solver_type = ceres::DENSE_QR;   // only 5 parameters
  options.max_num_iterations = 100;
  options.minimizer_progress_to_stdout = false;
  ceres::Solver::Summary summary;
  ceres::Solve(options, &problem, &summary);

  if (!summary.IsSolutionUsable()) { return result; }

  result.m_amplitude = p[0];
  result.m_fitROIModelCounts.reserve(result.m_fitROIEnergies.size());
  for (double e : result.m_fitROIEnergies)
  {
    result.m_fitROIModelCounts.push_back(group_model<double>(e, main->m_energy_keV, grp, p));
  }
  result.m_shift_keV   = p[1];
  result.m_sigma_keV   = p[2];
  result.m_energy_keV  = main->m_energy_keV + p[1];
  result.m_chi2Red     = 2.0 * summary.final_cost / std::max(1, n - 5);

  // sigma uncertainty from the covariance
  ceres::Covariance::Options covOpt;
  ceres::Covariance cov(covOpt);
  std::vector<std::pair<const double*, const double*>> blocks;
  blocks.emplace_back(p, p);
  if (cov.Compute(blocks, &problem))
  {
    double c[25];
    cov.GetCovarianceBlock(p, p, c);
    const double var = c[2 * 5 + 2];                    // sigma-sigma element
    if (var > 0.0)
    {
      result.m_sigmaErr_keV = std::sqrt(var * std::max(1.0, result.m_chi2Red));
    }
  }

  // reject fits that sit on a bound or have a bad chi2
  const bool onBound = (p[2] <= 0.031) || (p[2] >= 0.999) || (std::abs(p[1]) >= 0.299);
  result.m_valid = !onBound && result.m_sigmaErr_keV > 0.0;
  return result;
}

KWidthModel KFWHMCalibration::fit_width_line(const std::vector<KLineFitResult>& a_points)
{
  constexpr double k = 2.354820045;   // FWHM = k * sigma
  KWidthModel m;

  double S = 0, Sx = 0, Sy = 0, Sxx = 0, Sxy = 0;
  int n = 0;
  for (const KLineFitResult& r : a_points)
  {
    if (!r.m_valid) { continue; }
    const double fwhm = k * r.m_sigma_keV;
    const double y    = fwhm * fwhm;
    const double sy   = 2.0 * fwhm * k * r.m_sigmaErr_keV;   // error on FWHM^2
    if (sy <= 0.0) { continue; }
    const double w = 1.0 / (sy * sy);
    S += w;  Sx += w * r.m_energy_keV;  Sy += w * y;
    Sxx += w * r.m_energy_keV * r.m_energy_keV;
    Sxy += w * r.m_energy_keV * y;
    ++n;
  }
  m.m_numPoints = n;
  if (n == 0) { return m; }

  if (n == 1)   // one point: constant width, b = 0
  {
    m.m_a = Sy / S;
    m.m_b = 0.0;
    m.m_valid = (m.m_a > 0.0);
    return m;
  }

  const double det = S * Sxx - Sx * Sx;
  if (std::abs(det) < 1e-12) { return m; }
  m.m_b = (S * Sxy - Sx * Sy) / det;
  m.m_a = (Sy - m.m_b * Sx) / S;
  m.m_valid = true;
  return m;
}

KWidthModel KFWHMCalibration::fit_u_lines(const std::vector<double>& a_energies,
                                          const std::vector<double>& a_counts,
                                          std::vector<KLineFitResult>* a_pointsOut)
{
  std::vector<KLineFitResult> points;
  for (const KLineGroup& g : build_u_line_groups())
  {
    points.push_back(fit_line_group(a_energies, a_counts, g, 0.3));
  }

  // simple outlier rejection: with 2+ valid points, drop any > 3 sigma off the line
  KWidthModel model = fit_width_line(points);
  if (model.m_valid && model.m_numPoints >= 2)
  {
    for (KLineFitResult& r : points)
    {
      if (!r.m_valid) { continue; }
      const double fwhm = 2.354820045 * r.m_sigma_keV;
      const double pred = model.m_a + model.m_b * r.m_energy_keV;
      const double sy   = 2.0 * fwhm * 2.354820045 * r.m_sigmaErr_keV;
      if (std::abs(fwhm * fwhm - pred) > 3.0 * sy) { r.m_valid = false; }
    }
    model = fit_width_line(points);
  }

  for (const KLineFitResult& r : points)
  {
    std::cout << r.m_name << ": valid=" << r.m_valid
              << " E=" << r.m_energy_keV
              << " FWHM=" << 2.354820045 * r.m_sigma_keV
              << " +/- " << 2.354820045 * r.m_sigmaErr_keV
              << " chi2r=" << r.m_chi2Red << "\n";
  }

  for (const KLineFitResult& r : points)
  {
    if (r.m_sigmaErr_keV <= 0.0) { continue; }   // fit failed, nothing to plot
    model.m_pointEnergies.push_back(r.m_energy_keV);
    model.m_pointFWHM.push_back(KWidthModel::sigmaToFWHM * r.m_sigma_keV);
    model.m_pointFWHMErr.push_back(KWidthModel::sigmaToFWHM * r.m_sigmaErr_keV);
    model.m_pointUsed.push_back(r.m_valid);
    model.m_pointNames.push_back(r.m_name);
  }
  *a_pointsOut = points;
  return model;
}