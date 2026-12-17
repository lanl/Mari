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

#ifndef KSPECTRUMTOOLS_H
#define KSPECTRUMTOOLS_H

//Project includes
#include "kdevlogger.h"
#include "kfilemanager.h"
#include "katomicdata.h"
//C++ includes
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>


//External includes

struct Peak 
{
  size_t index;
  double value;
  double prominence;
};

/**
 * Class to store tools for spectrum analysis
 **/
class KSpectrumTools 
{

public:
  KSpectrumTools();
  ~KSpectrumTools();

  /**
   * Find peaks in a spectrum using prominence based method
   **/
  static std::vector<Peak> find_peaks_prominence(const std::vector<double>& a_data,
                                                 double a_min_prominence = 0.0,
                                                 size_t a_min_distance = 1);

  /**
   * Check to see if Pu x-rays are present in XRF data.
   * Primarily used to decide which peaks to use for the FWHM calibration.
   * Looks for Pu Kalpha1, Kalpha2, and Kbeta1 lines.
   * All three need to be present to return true.
   **/
  static bool is_pu_present(const std::vector<double>& a_data);

  /** 
   * Helper function for is_pu_present()
   **/
  static bool is_peak_present(double a_a, double a_b, double a_epsilon = 0.2);

  /**
   * Noramlize the spectrum data to have largest peak unit height.
   * Used prior top peak searching so that the min prominenece cuttoff
   * is independent of total counts.
   **/
  static std::vector<double> normalize_data(const std::vector<double>& a_data);
};



#endif