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

#ifndef KANALYSISOPTIONS_H
#define KANALYSISOPTIONS_H

//Project includes
#include "kdevlogger.h"
//C++ includes
#include <string>

/**
 * POD Class (Struct) to hold analysis options
 **/
struct KAnalysisOptions
{
public:
   KAnalysisOptions();
  ~KAnalysisOptions();

  void reset_options();

  //basic options
  bool m_doKED = true;
  bool m_doXRF = true;
  bool m_doLowCXRF = false;
  bool m_doFittingAna = true;
  bool m_doROIAna = false;
  double m_sampTemp = 60.;

  //advanced options
  bool m_doFWHMCal = true;
  bool m_doTailingCal = true;
  unsigned int m_algoType = 0; //0 = DENSE_QR, 1 = DENSE_NORMAL_CHOLESKY
  unsigned int m_maxIterations = 50;


};

#endif 