/*
© 2026. Triad National Security, LLC. All rights reserved.

This program was produced under U.S. Government contract 89233218CNA000001 for 
Los Alamos National Laboratory (LANL), which is operated by Triad National 
Security, LLC for the U.S. Department of Energy/National Nuclear Security 
Administration. 
All rights in the program are reserved by Triad National Security, LLC, 
and the U.S. Department of Energy/National Nuclear Security Administration. 
The Government is granted for itself and others acting on its behalf a 
nonexclusive, paid-up, irrevocable worldwide license in this material to 
reproduce, prepare. derivative works, distribute copies to the public, 
perform publicly and display publicly, and to permit others to do so.

                          (End of Notice)
*/

#ifndef KXRFSOURCETERM_H
#define KXRFSOURCETERM_H

// Project includes
#include "katomicdata.h"
#include "kmath.h"
#include "kfilemanager.h"
#include "kparameterdata.h"
#include "kfwhmmodel.h"
// Fix for Ceres-Windows compatibility issues
#include <cmath>
#include <array>
#include <vector>
#include <utility>
#include <algorithm>
#ifdef isinf
#undef isinf
#endif
#ifdef isnan
#undef isnan
#endif
#include "ceres/ceres.h"
#include "ceres/jet.h"

/**---------------------------------------------------------------------------
 *  XRF source term - physics model for the XRF source term.
 * --------------------------------------------------------------------------**/
class KXRFSourceTerm
{
public:
  explicit KXRFSourceTerm(double a_energy_keV, 
                          double a_counts,
                          const KFWHMModel& a_FWHMModel);

  ~KXRFSourceTerm();

  inline static std::vector<std::pair<double, double>> m_muPuLorentz;
  inline static std::vector<std::pair<double, double>> m_muULorentz;

  static double evaluate(double E_keV,
                         const double* const p,
                         const KFWHMModel& w)
  {
    return model_impl<double>(E_keV, p, w);
  }

  template <typename T>
  bool operator()(const T* const p,
                  T* residual) const
  {
    const T model = model_impl<T>(T(x_), p, m_FWHMModel);
    const double sigma = std::sqrt(std::max(y_, 1.0));
    residual[0] = (T(y_) - model) / T(sigma);
    return true;
  }

  // -----------------------------------------------------------------------
  //  Czosnyka approximation to Voigt. 
  // -----------------------------------------------------------------------
  template <typename T>
  static T czosnyka_voigt(const T& a_energy, 
                          const T& a_lambda, 
                          const T& a_sigma,
                          const T& a_mu)
  {

    //non-indexed common parameters
    const T a = a_lambda/(T(2.0) * a_sigma);
    const T v = (a_energy - a_mu)/a_sigma;
    const T vsq = v*v;

    const T voigt =  (T(2.0) * a_lambda)/(a * a_sigma) *
        ( 
           ( (ka1*la1 + na1*(a + ma1))*(ka1*ka1 + (a + ma1)*(a + ma1) + v*v) - T(2.0)*ka1*la1*vsq)/
           ( (ka1*ka1 + (a + ma1)*(a + ma1) + vsq)*(ka1*ka1 + (a + ma1)*(a + ma1) + vsq) - T(4.0)*ka1*ka1*vsq ) +  

           ( (ka2*la2 + na2*(a + ma2))*(ka2*ka2 + (a + ma2)*(a + ma2) + vsq) - T(2.0) * ka2 * la2 * v * v)/
           ( (ka2*ka2 + (a + ma2)*(a + ma2) + vsq)*(ka2*ka2 + (a + ma2)*(a + ma2) + vsq) - T(4.0)*ka2*ka2*vsq ) + 

           ( (ka3*la3 + na3*(a + ma3))*(ka3*ka3 + (a + ma3)*(a + ma3) + vsq) - T(2.0) * ka3 * la3 * v * v)/
           ( (ka3*ka3 + (a + ma3)*(a + ma3) + vsq)*(ka3*ka3 + (a + ma3)*(a + ma3) + vsq) - T(4.0)*ka3*ka3*vsq )
        );

    return voigt;
  }

  //default czosnyka parameters
  static constexpr double ka1 =  0.;
  static constexpr double la1 =  0.;
  static constexpr double ma1 =  1.32272;
  static constexpr double na1 =  0.081905;
  static constexpr double ka2 =  1.09148;
  static constexpr double la2 =  0.090227;
  static constexpr double ma2 =  1.29081;
  static constexpr double na2 =  0.0093116;
  static constexpr double ka3 =  2.30556;
  static constexpr double la3 =  0.0035776;
  static constexpr double ma3 =  1.17417;
  static constexpr double na3 = -0.0116099;
  
private:
  // -----------------------------------------------------------------------
  //  Tunable controls
  // -----------------------------------------------------------------------
  static constexpr double m_minEdgeSmoothWidthKeV = 0.06;
  static constexpr double m_edgeSmoothFractionOfFwhm = 1.5;


  // -----------------------------------------------------------------------
  //  Scalar extraction helpers
  // -----------------------------------------------------------------------
  static double scalar_value(double x)
  {
    return x;
  }

  template <typename Scalar, int N>
  static double scalar_value(const ceres::Jet<Scalar, N>& x)
  {
    return static_cast<double>(x.a);
  }

  // -----------------------------------------------------------------------
  //  Table-domain helpers
  // -----------------------------------------------------------------------
  static bool is_within_table_domain(const std::vector<std::pair<double, double>>& table,
                                  double x)
  {
    if (table.empty())
    {
      return false;
    }
    return (x >= table.front().first) && (x <= table.back().first);
  }

  static double interp_mu(const std::vector<std::pair<double, double>>& table,
                          double x)
  {
    return KMath::loglog_linear_interpolation<double>(table, x);
    //return KMath::linear_interpolation<double>(table, x);
  }

  template <typename Scalar, int N>
  static ceres::Jet<Scalar, N> interp_mu(
      const std::vector<std::pair<double, double>>& table,
      const ceres::Jet<Scalar, N>& x)
  {
    return ceres::Jet<Scalar, N>(
        KMath::loglog_linear_interpolation<double>(table, static_cast<double>(x.a)));
        //KMath::linear_interpolation<double>(table, static_cast<double>(x.a)));
  }

  // -----------------------------------------------------------------------
  //  Smoothstep for local edge blending
  // -----------------------------------------------------------------------
  template <typename T>
  static T smooth_step_01(const T& x)
  {
    if (scalar_value(x) <= 0.0)
    {
      return T(0.0);
    }
    if (scalar_value(x) >= 1.0)
    {
      return T(1.0);
    }
    return x * x * (T(3.0) - T(2.0) * x);
  }

  template <typename T>
  static T edge_blend_weight(const T& E, double edgeKeV, double widthKeV)
  {
    // Maps [edge-width/2, edge+width/2] -> [0,1]
    return smooth_step_01((E - T(edgeKeV - 0.5 * widthKeV)) / T(widthKeV));
  }

  // -----------------------------------------------------------------------
  //  Common valid energy domain
  // -----------------------------------------------------------------------
  static double grid_min_energy()
  {
    return std::max({KAtomicData::m_muW.front().first,
                     KAtomicData::m_muCd.front().first,
                     KAtomicData::m_muFe.front().first,
                     KAtomicData::m_muU.front().first,
                     KAtomicData::m_muPu.front().first,
                     KAtomicData::m_muHNO3.front().first});
  }

  static double grid_max_energy()
  {
    const parameter_data::KParameterData& constants =
        KFileManager::getInstance().m_workingParameterSet;

    return std::min({KAtomicData::m_muW.back().first,
                     KAtomicData::m_muCd.back().first,
                     KAtomicData::m_muFe.back().first,
                     KAtomicData::m_muU.back().first,
                     KAtomicData::m_muPu.back().first,
                     KAtomicData::m_muHNO3.back().first,
                     constants.m_generatorHVSetpoint});
  }

  template <typename T>
  static bool is_physically_valid_energy(const T& E)
  {
    const double e = scalar_value(E);
    return (e > 0.0) && (e >= grid_min_energy()) && (e < grid_max_energy());
  }

  // -----------------------------------------------------------------------
  //  U x-rays
  // -----------------------------------------------------------------------
  template <typename T>
  static T u_xray_impl(const T& E,
                       const T* const p,
                       const KFWHMModel& w)
  {
    const double e = scalar_value(E);
    const T uPks =  p[0]*czosnyka_voigt<double>(e, KAtomicData::m_uKalpha1_width/1000., w.sigma_at(KAtomicData::m_uKalpha1_energy), KAtomicData::m_uKalpha1_energy) + 
                    p[1]*czosnyka_voigt<double>(e, KAtomicData::m_uKalpha2_width/1000., w.sigma_at(KAtomicData::m_uKalpha2_energy), KAtomicData::m_uKalpha2_energy) + 
                    p[2]*czosnyka_voigt<double>(e, KAtomicData::m_uKalpha3_width/1000., w.sigma_at(KAtomicData::m_uKalpha3_energy), KAtomicData::m_uKalpha3_energy) + 
                    p[3]*czosnyka_voigt<double>(e, KAtomicData::m_uKbeta1_width/1000.,  w.sigma_at(KAtomicData::m_uKbeta1_energy),  KAtomicData::m_uKbeta1_energy) + 
                    p[4]*czosnyka_voigt<double>(e, KAtomicData::m_uKbeta2_width/1000.,  w.sigma_at(KAtomicData::m_uKbeta2_energy),  KAtomicData::m_uKbeta2_energy) + 
                    p[5]*czosnyka_voigt<double>(e, KAtomicData::m_uKbeta3_width/1000.,  w.sigma_at(KAtomicData::m_uKbeta3_energy),  KAtomicData::m_uKbeta3_energy) + 
                    p[6]*czosnyka_voigt<double>(e, KAtomicData::m_uKbeta4_width/1000.,  w.sigma_at(KAtomicData::m_uKbeta4_energy),  KAtomicData::m_uKbeta4_energy) + 
                    p[7]*czosnyka_voigt<double>(e, KAtomicData::m_uKbeta5_width/1000.,  w.sigma_at(KAtomicData::m_uKbeta5_energy),  KAtomicData::m_uKbeta5_energy) + 
                    p[8]*czosnyka_voigt<double>(e, KAtomicData::m_uKO23_width/1000.,    w.sigma_at(KAtomicData::m_uKO23_energy),    KAtomicData::m_uKO23_energy) + 
                    p[9]*czosnyka_voigt<double>(e, KAtomicData::m_uKP23_width/1000.,    w.sigma_at(KAtomicData::m_uKP23_energy),    KAtomicData::m_uKP23_energy);

    return uPks;
  }

  // -----------------------------------------------------------------------
  //  Pu x-rays
  // -----------------------------------------------------------------------
  template <typename T>
  static T pu_xray_impl(const T& E,
                        const T* const p,
                        const KFWHMModel& w)
  {
    const double e = scalar_value(E);
    const T puPks =  p[10]*czosnyka_voigt<double>(e, KAtomicData::m_puKalpha1_width/1000., w.sigma_at(KAtomicData::m_puKalpha1_energy), KAtomicData::m_puKalpha1_energy) + 
                     p[11]*czosnyka_voigt<double>(e, KAtomicData::m_puKalpha2_width/1000., w.sigma_at(KAtomicData::m_puKalpha2_energy), KAtomicData::m_puKalpha2_energy) + 
                     p[12]*czosnyka_voigt<double>(e, KAtomicData::m_puKalpha3_width/1000., w.sigma_at(KAtomicData::m_puKalpha3_energy), KAtomicData::m_puKalpha3_energy) + 
                     p[13]*czosnyka_voigt<double>(e, KAtomicData::m_puKbeta1_width/1000.,  w.sigma_at(KAtomicData::m_puKbeta1_energy), KAtomicData::m_puKbeta1_energy) + 
                     p[14]*czosnyka_voigt<double>(e, KAtomicData::m_puKbeta2_width/1000.,  w.sigma_at(KAtomicData::m_puKbeta2_energy), KAtomicData::m_puKbeta2_energy) + 
                     p[15]*czosnyka_voigt<double>(e, KAtomicData::m_puKbeta3_width/1000.,  w.sigma_at(KAtomicData::m_puKbeta3_energy), KAtomicData::m_puKbeta3_energy) + 
                     p[16]*czosnyka_voigt<double>(e, KAtomicData::m_puKbeta4_width/1000.,  w.sigma_at(KAtomicData::m_puKbeta4_energy), KAtomicData::m_puKbeta4_energy) + 
                     p[17]*czosnyka_voigt<double>(e, KAtomicData::m_puKbeta5_width/1000.,  w.sigma_at(KAtomicData::m_puKbeta5_energy), KAtomicData::m_puKbeta5_energy) + 
                     p[18]*czosnyka_voigt<double>(e, KAtomicData::m_puKO23_width/1000.,    w.sigma_at(KAtomicData::m_puKO23_energy), KAtomicData::m_puKO23_energy) + 
                     p[19]*czosnyka_voigt<double>(e, KAtomicData::m_puKP23_width/1000.,    w.sigma_at(KAtomicData::m_puKP23_energy), KAtomicData::m_puKP23_energy);

    return puPks;
  }

  // -----------------------------------------------------------------------
  //  Np x-rays
  // -----------------------------------------------------------------------
  template <typename T>
  static T np_xray_impl(const T& E,
                        const T* const p,
                        const KFWHMModel& w)
  {
    const double e = scalar_value(E);
    const T npPks =  p[20]*czosnyka_voigt<double>(e, KAtomicData::m_npKalpha1_width/1000., w.sigma_at(KAtomicData::m_npKalpha1_energy), KAtomicData::m_npKalpha1_energy) + 
                     p[21]*czosnyka_voigt<double>(e, KAtomicData::m_npKalpha2_width/1000., w.sigma_at(KAtomicData::m_npKalpha2_energy), KAtomicData::m_npKalpha2_energy) + 
                     p[22]*czosnyka_voigt<double>(e, KAtomicData::m_npKalpha3_width/1000., w.sigma_at(KAtomicData::m_npKalpha3_energy), KAtomicData::m_npKalpha3_energy) + 
                     p[23]*czosnyka_voigt<double>(e, KAtomicData::m_npKbeta1_width/1000.,  w.sigma_at(KAtomicData::m_npKbeta1_energy), KAtomicData::m_npKbeta1_energy) + 
                     p[24]*czosnyka_voigt<double>(e, KAtomicData::m_npKbeta2_width/1000.,  w.sigma_at(KAtomicData::m_npKbeta2_energy), KAtomicData::m_npKbeta2_energy) + 
                     p[25]*czosnyka_voigt<double>(e, KAtomicData::m_npKbeta3_width/1000.,  w.sigma_at(KAtomicData::m_npKbeta3_energy), KAtomicData::m_npKbeta3_energy) + 
                     p[26]*czosnyka_voigt<double>(e, KAtomicData::m_npKbeta4_width/1000.,  w.sigma_at(KAtomicData::m_npKbeta4_energy), KAtomicData::m_npKbeta4_energy) + 
                     p[27]*czosnyka_voigt<double>(e, KAtomicData::m_npKbeta5_width/1000.,  w.sigma_at(KAtomicData::m_npKbeta5_energy), KAtomicData::m_npKbeta5_energy) + 
                     p[28]*czosnyka_voigt<double>(e, KAtomicData::m_npKO23_width/1000.,    w.sigma_at(KAtomicData::m_npKO23_energy), KAtomicData::m_npKO23_energy) + 
                     p[29]*czosnyka_voigt<double>(e, KAtomicData::m_npKP23_width/1000.,    w.sigma_at(KAtomicData::m_npKP23_energy), KAtomicData::m_npKP23_energy);
    return npPks;
  }

  // -----------------------------------------------------------------------
  //  Am x-rays
  // -----------------------------------------------------------------------
  template <typename T>
  static T am_xray_impl(const T& E,
                        const T* const p,
                        const KFWHMModel& w)
  {
    const double e = scalar_value(E);
    const T amPks =  p[30]*czosnyka_voigt<double>(e, KAtomicData::m_amKalpha1_width/1000., w.sigma_at(KAtomicData::m_amKalpha1_energy), KAtomicData::m_amKalpha1_energy) + 
                     p[31]*czosnyka_voigt<double>(e, KAtomicData::m_amKalpha2_width/1000., w.sigma_at(KAtomicData::m_amKalpha2_energy), KAtomicData::m_amKalpha2_energy) + 
                     p[32]*czosnyka_voigt<double>(e, KAtomicData::m_amKalpha3_width/1000., w.sigma_at(KAtomicData::m_amKbeta3_energy), KAtomicData::m_amKalpha3_energy) + 
                     p[33]*czosnyka_voigt<double>(e, KAtomicData::m_amKbeta1_width/1000.,  w.sigma_at(KAtomicData::m_amKbeta1_energy), KAtomicData::m_amKbeta1_energy) + 
                     p[34]*czosnyka_voigt<double>(e, KAtomicData::m_amKbeta2_width/1000.,  w.sigma_at(KAtomicData::m_amKbeta2_energy), KAtomicData::m_amKbeta2_energy) + 
                     p[35]*czosnyka_voigt<double>(e, KAtomicData::m_amKbeta3_width/1000.,  w.sigma_at(KAtomicData::m_amKbeta3_energy), KAtomicData::m_amKbeta3_energy) + 
                     p[36]*czosnyka_voigt<double>(e, KAtomicData::m_amKbeta4_width/1000.,  w.sigma_at(KAtomicData::m_amKbeta4_energy), KAtomicData::m_amKbeta4_energy) + 
                     p[37]*czosnyka_voigt<double>(e, KAtomicData::m_amKbeta5_width/1000.,  w.sigma_at(KAtomicData::m_amKbeta5_energy), KAtomicData::m_amKbeta5_energy) + 
                     p[38]*czosnyka_voigt<double>(e, KAtomicData::m_amKO23_width/1000.,    w.sigma_at(KAtomicData::m_amKO23_energy), KAtomicData::m_amKO23_energy) + 
                     p[39]*czosnyka_voigt<double>(e, KAtomicData::m_amKP23_width/1000.,    w.sigma_at(KAtomicData::m_amKP23_energy), KAtomicData::m_amKP23_energy);
    return amPks;
  }

  // -----------------------------------------------------------------------
  //  Cm x-rays
  // -----------------------------------------------------------------------
  template <typename T>
  static T cm_xray_impl(const T& E,
                        const T* const p,
                        const KFWHMModel& w)
  {
    const double e = scalar_value(E);
    const T cmPks =  p[40]*czosnyka_voigt<double>(e, KAtomicData::m_cmKalpha1_width/1000., w.sigma_at(KAtomicData::m_cmKalpha1_energy), KAtomicData::m_cmKalpha1_energy) + 
                     p[41]*czosnyka_voigt<double>(e, KAtomicData::m_cmKalpha2_width/1000., w.sigma_at(KAtomicData::m_cmKalpha2_energy), KAtomicData::m_cmKalpha2_energy) + 
                     p[42]*czosnyka_voigt<double>(e, KAtomicData::m_cmKalpha3_width/1000., w.sigma_at(KAtomicData::m_cmKalpha3_energy), KAtomicData::m_cmKalpha3_energy) + 
                     p[43]*czosnyka_voigt<double>(e, KAtomicData::m_cmKbeta1_width/1000.,  w.sigma_at(KAtomicData::m_cmKbeta1_energy), KAtomicData::m_cmKbeta1_energy) + 
                     p[44]*czosnyka_voigt<double>(e, KAtomicData::m_cmKbeta2_width/1000.,  w.sigma_at(KAtomicData::m_cmKbeta2_energy), KAtomicData::m_cmKbeta2_energy) + 
                     p[45]*czosnyka_voigt<double>(e, KAtomicData::m_cmKbeta3_width/1000.,  w.sigma_at(KAtomicData::m_cmKbeta3_energy), KAtomicData::m_cmKbeta3_energy) + 
                     p[46]*czosnyka_voigt<double>(e, KAtomicData::m_cmKbeta4_width/1000.,  w.sigma_at(KAtomicData::m_cmKbeta4_energy), KAtomicData::m_cmKbeta4_energy) + 
                     p[47]*czosnyka_voigt<double>(e, KAtomicData::m_cmKbeta5_width/1000.,  w.sigma_at(KAtomicData::m_cmKbeta5_energy), KAtomicData::m_cmKbeta5_energy) + 
                     p[48]*czosnyka_voigt<double>(e, KAtomicData::m_cmKO23_width/1000.,    w.sigma_at(KAtomicData::m_cmKO23_energy), KAtomicData::m_cmKO23_energy) + 
                     p[49]*czosnyka_voigt<double>(e, KAtomicData::m_cmKP23_width/1000.,    w.sigma_at(KAtomicData::m_cmKP23_energy), KAtomicData::m_cmKP23_energy);
    return cmPks;
  }

  // -----------------------------------------------------------------------
  //  Empirical Bremmstrahlung continuum McElroy Eqn 16 App A
  // -----------------------------------------------------------------------
  template <typename T>
  static T mcelroy_bremm_cont_impl(const T& E,
                           const T* const p)
  {
    const parameter_data::KParameterData& constants = 
          KFileManager::getInstance().m_workingParameterSet;
    const double b3  = constants.m_backScattb3;
    const double b4  = constants.m_backScattb4;
    const double b5  = constants.m_backScattb5;
    const double b6  = constants.m_backScattb6;
    const double b7  = constants.m_backScattb7;
    const double b8  = constants.m_backScattb8;
    const double b9  = constants.m_backScattb9;
    const double b10 = constants.m_backScattb10;
    const double b11 = constants.m_backScattb11;
    const double b12 = constants.m_backScattb12;
    const double b13 = constants.m_backScattb13;
    const double b14 = constants.m_backScattb14;

    const double b1 = 85.283;
    const double b2 = b1 + 2.39;

    using ceres::cosh;
    using ceres::pow;
    const double e = scalar_value(E);
    const double shape =  (
                              b4  * safe_sech((e - b1) / b3) +
                              b5  * safe_sech((e - b2) / b3) +
                              b7  * safe_sech(pow(e - b1, 2) / b6) +
                              b8  * safe_sech(pow(e - b2, 2) / b6) +
                              b10 * safe_sech(pow(e - b1, 3) / b9) +
                              b11 * safe_sech(pow(e - b2, 3) / b9) +
                              b13 * safe_sech(pow(e - b1, 4) / b12) +
                              b14 * safe_sech(pow(e - b2, 4) / b12)
                            );
    return p[50] * shape;
  }

  template <typename T>
  static T safe_sech(const T& x)
  {
    using ceres::cosh;
    
    // For |x| > 20, sech(x) ≈ 0 (cosh overflows but sech → 0)
    const double abs_x = scalar_value(x);
    if (abs_x > 20.0)
    {
      return T(0.0);
    }
    
    // For moderate x, use standard formula
    if (abs_x < 1.0)
    {
      return T(1.0) / cosh(x);
    }
    
    // For 1 < |x| < 20, use exponential form to avoid overflow:
    // sech(x) = 2/(e^x + e^-x) = 2*e^-x / (1 + e^-2x)
    using ceres::exp;
    const T neg_x = -x;
    const T exp_neg_x = exp(neg_x);
    const T exp_neg_2x = exp(T(2.0) * neg_x);
    
    return T(2.0) * exp_neg_x / (T(1.0) + exp_neg_2x);
  }

//  // -----------------------------------------------------------------------
//  //  Allow for small shifts in energy calibration
//  // -----------------------------------------------------------------------
//  template <typename T>
//  static T corrected_energy(const T& E,
//                            const T* const p)
//  {
//    const parameter_data::KParameterData& constants =
//          KFileManager::getInstance().m_workingParameterSet;
//
//    const T Eref = T(0.5 * (constants.m_XRFFitLowerBound + constants.m_XRFFitUpperBound));
//
//    return E + p[12] + p[13] * (E - Eref);
//  }

  // -----------------------------------------------------------------------
  //  Public-facing full forward model
  // -----------------------------------------------------------------------
  template <typename T>
  static T model_impl(const T& E,
                      const T* const p,
                      const KFWHMModel& w)
  {
    /* 
       Change return statement to 'convolve_with_gaussian()' to do full 
       Gauss-Hermite quadrature. 
       Good but VERY slow
    */
    //return convolve_with_gaussian<T>(E, p, c);
    
    //const T E = corrected_energy(EObs, p);

    if (!is_physically_valid_energy(
      E))
    {
      return T(1.0e12);
    }

    return  u_xray_impl<T>(E, p, w) + 
            pu_xray_impl<T>(E, p, w) + 
            np_xray_impl<T>(E, p, w) + 
            am_xray_impl<T>(E, p, w) + 
            cm_xray_impl<T>(E, p, w) + 
            mcelroy_bremm_cont_impl<T>(E, p);
  }



  const double x_;  //x values (Energies in keV)
  const double y_;  //y-values (Bin counts)
  const KFWHMModel m_FWHMModel;


};

#endif


