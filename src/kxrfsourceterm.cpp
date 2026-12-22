#include "kxrfsourceterm.h"

KXRFSourceTerm::KXRFSourceTerm(double a_energy_keV, 
                               double a_counts,
                               const KFWHMModel& a_FWHMModel)
: x_(a_energy_keV), y_(a_counts), m_FWHMModel(a_FWHMModel)
{
}

KXRFSourceTerm::~KXRFSourceTerm()
{
  //nothing to do;
}