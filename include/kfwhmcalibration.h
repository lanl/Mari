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

struct KFitLine
{
  double m_energy_keV;
  double m_lambda_keV;
  double m_yield;        // used ONLY for start values, not in the model
};

struct KFitROI
{
  std::string m_name;
  double m_lo_keV;
  double m_hi_keV;
  int    m_mainLine = 0;
  int    m_slot = -1;
  std::vector<KFitLine> m_lines;   // m_lines[m_mainLine] gives the width and energy for the FWHM plot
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
  int    m_roiSlot = -1; 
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
   * Builds the ROIs, and that ROI3 and the Pu Kalpha2 line is only included 
   * when Pu is present.
   * Each group holds its lines' energies, natural Lorentzian widths and 
   * relative intensities, all taken from KAtomicData
  **/
  static std::vector<KFitROI> build_fit_rois(bool a_puPresent);

  /**
   * Fits one ROI with a Ceres least-squares problem. Every line in the ROI has
   * its own free amplitude. By default every line also has its own free Gaussian
   * sigma, because the ROIs have lines of different elements and yields.
   * The shift (energy calibration offset) and the linear background are shared.
   * The result reports the sigma of the main line (roi.m_mainLine).
   * Set a_sharedSigma true to force one sigma for all lines in the ROI.
   **/
  static KLineFitResult fit_roi(const std::vector<double>& a_energies,
                                const std::vector<double>& a_counts,
                                const KFitROI& a_roi,
                                double a_sigmaGuess_keV,
                                bool a_sharedSigma = false);

  static KWidthModel fit_u_lines(const std::vector<double>& a_energies,
                                 const std::vector<double>& a_counts,
                                 bool a_puPresent,
                                 std::vector<KLineFitResult>* a_pointsOut = nullptr);

/**
 * Fits a straight line to FWHM*FWHM (Debertin & Helmer) vs. energy, 
 * using a weighted least-squares fit. 
 * It takes the per-line results (one `KLineFitResult` per line group) and 
 * returns a `KWidthModel` holding the line's intercept and slope.
 **/
  static KWidthModel fit_FWHM_model_debertin(const std::vector<KLineFitResult>& a_points);


private:
  //int m_message;


};

#endif 
