#include "kxrfresults.h"

KXRFResults::KXRFResults() : 
  m_degreesOfFreedom(0),
  m_chiSquared(0.0),
  m_reducedChiSquared(0.0)
{
  KDevLogger::getInstance().logEvent("KXRFResults object constructed");
}

KXRFResults::~KXRFResults()
{
  KDevLogger::getInstance().logEvent("KXRFResults object destructed");
}

void KXRFResults::clear_data() 
{
  m_initialCost = 0.;
  m_finalCost = 0.;
  m_numResiduals = 0;
  m_numParams = 0;
  m_converged = false;
  m_degreesOfFreedom = 0;
  m_chiSquared = 0.;
  m_reducedChiSquared = 0.;
  m_finalParams.clear();
  m_paramUncertainties.clear();
  m_elementTotals.clear();
  m_fitROIEnergies.clear();
  m_fitROIDataCounts.clear();
  m_fitROIModelCounts.clear();
  m_continuumCounts.clear();
  m_coincCounts.clear();
  m_residualsX.clear();
  m_residualsY.clear();
  m_ceresResults.clear_data();
}