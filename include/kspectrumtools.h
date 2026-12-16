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
//C++ includes
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>


//External includes

struct Peak {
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

};



#endif