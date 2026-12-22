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

#ifndef KFWHMMODEL_H
#define KFWHMMODEL_H

//Project includes
//C++ inclides
#include <algorithm>


struct KFWHMModel
{
  // Calibrated line: FWHM^2 = m_a + m_b*E
  bool   m_valid = false;
  double m_a = 0.0;
  double m_b = 0.0;
  int    m_numPoints = 0;

  // Fallback line from the parameter set (same form). Set by the engine.
  double m_paramA = 0.0;
  double m_paramB = 0.0;

  // per-line calibration points, for plotting (all groups, valid or not)
  std::vector<double> m_pointEnergies;   // keV
  std::vector<double> m_pointFWHM;       // keV
  std::vector<double> m_pointFWHMErr;    // keV
  std::vector<bool>   m_pointUsed;       // true if used in the line fit
  std::vector<std::string> m_pointNames;

  static constexpr double k = 2.354820045;

  double sigma_at(double a_energy_keV) const
  {
    if (m_valid)
    {
      const double f2 = m_a + m_b * a_energy_keV;
      if (f2 > 0.0)
      {
        return std::sqrt(f2) / k;
      }
    }
    //Calibration failed or gave a non-physical width here
    //The 1e-6 floor stops a bad parameter set from giving a sqrt of a negative number.
    return std::sqrt(std::max(m_paramA + m_paramB * a_energy_keV, 1.0e-6)) / k;
  }

  double fwhm_at(double a_energy_keV) const
  {
    return k*sigma_at(a_energy_keV);
  }
};


#endif 
