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

#ifndef KFWHMCALIBRATION_H
#define KFWHMCALIBRATION_H

//Project includes
#include "kvaction.h"
#include "kxrfsourceterm.h"   // czosnyka_voigt, KAtomicData, ceres
#include "kfilemanager.h"
//C++ inclides
#include <cmath>
#include <algorithm>
#include <iostream>

// One emission line inside a fit group
struct KFitLine
{
  double m_energy_keV;   // nominal centroid
  double m_lambda_keV;   // natural (Lorentzian) FWHM in keV
  double m_weight;       // relative intensity inside the group (fixed)
};

// A group of lines fitted together with ONE shared sigma and ONE shared shift
struct KLineGroup
{
  std::string m_name;
  std::vector<KFitLine> m_lines;
};

struct KLineFitResult
{
  std::string m_name;
  bool   m_valid = false;
  double m_centroid_keV = 0.0;   // nominal energy of the strongest line + shift
  double m_shift_keV = 0.0;
  double m_energy_keV = 0.0; //centroid + shift
  double m_sigma_keV = 0.0;      // Gaussian sigma (the Lorentzian is separate)
  double m_sigmaErr_keV = -1.0;  // < 0 means the covariance failed
  double m_amplitude = 0.0;
  double m_chi2Red = 0.0;
  int    m_numChannels = 0;
  std::vector<double> m_fitROIEnergies;
  std::vector<double> m_fitROIDataCounts;
  std::vector<double> m_fitROIModelCounts;
  std::vector<double> m_residualsX;
  std::vector<double> m_residualsY;
};

struct KWidthModel
{
  bool   m_valid = false;
  double m_a = 0.0;          // FWHM^2 = a + b*E   (keV^2)
  double m_b = 0.0;          // keV
  int    m_numPoints = 0;
  double m_fallbackSigma_keV = 0.3;  // used when the line fit isn't possible
  // per-line calibration points, for plotting (all groups, valid or not)
  std::vector<double> m_pointEnergies;   // keV
  std::vector<double> m_pointFWHM;       // keV
  std::vector<double> m_pointFWHMErr;    // keV
  std::vector<bool>   m_pointUsed;       // true if used in the line fit
  std::vector<std::string> m_pointNames;

  static constexpr double k = 2.354820045;

  double sigma_at(double a_energy_keV) const
  {
    if (!m_valid) 
    { 
      return m_fallbackSigma_keV;
    }
    const double f2 = m_a + m_b*a_energy_keV;
    
    if (f2 <= 0.0) 
    { 
      return m_fallbackSigma_keV;
    }
    
    return std::sqrt(f2) / k;
  }

  double fwhm_at(double a_energy_keV) const
  {
    return k*sigma_at(a_energy_keV);
  }
};

class KFWHMCalibration : public KVAction
{

public:
  KFWHMCalibration();
  ~KFWHMCalibration();

  virtual void send(int a_message) override;
  virtual void receive(int a_message) override;

  /**
   * Returns sqrt(A1 + A2² + A3/E), the detector FWHM from the parameter-set 
   * calibration constants.
   **/
  static double calc_fwhm(double a_energy, double a_A1, double a_A2, double a_A3);

  /**
   * Builds the four groups of uranium lines that are fitted together. 
   * Each group holds its lines' energies, natural Lorentzian widths and 
   * relative intensities, all taken from KAtomicData
  **/
  static std::vector<KLineGroup> build_u_line_groups();

  /**
   * Fits one group in a window around its lines with a Ceres least-squares problem. 
   * The model is a shared-amplitude sum of Voigt peaks plus a linear background. 
   * Free parameters are the amplitude, a centroid shift, the Gaussian sigma and 
   * the two background terms. It returns a `KLineFitResult` with the fitted 
   * sigma and its error, chi-sq, the ROI data and model curve, and a valid flag.
   **/
  static KLineFitResult fit_line_group(const std::vector<double>& a_energies,
                                       const std::vector<double>& a_counts,
                                       const KLineGroup& a_group,
                                       double a_sigmaGuess_keV);

/**
 * Fits a straight line to FWHM*FWHM (Debertin & Helmer) vs. energy, 
 * using a weighted least-squares fit. 
 * It takes the per-line results (one `KLineFitResult` per line group) and 
 * returns a `KWidthModel` holding the line's intercept and slope.
 **/
  static KWidthModel fit_FWHM_model_debertin(const std::vector<KLineFitResult>& a_points);

  /**
   * This is the top-level routine. 
   * It fits every U group with `fit_line_group`, then calls `fit_width_line`. 
   * When at least two points are valid, it drops any point more than 3  sigma 
   * off the line and refits. It alos fills the model's plotting points. 
   * The per-line results go out through `a_pointsOut`.
   **/
  static KWidthModel fit_u_lines(const std::vector<double>& a_energies,
                                 const std::vector<double>& a_counts,
                                 std::vector<KLineFitResult>* a_pointsOut = nullptr);

private:
  //int m_message;


};

#endif 
