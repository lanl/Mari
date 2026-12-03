#include "kkedresults.h"

KKEDResults::KKEDResults()
{
  KDevLogger::getInstance().logEvent("KKEDResults object constructed");
}

KKEDResults::~KKEDResults()
{
  KDevLogger::getInstance().logEvent("KKEDResults object destructed");
}

void KKEDResults::clear_data() 
{
  m_initialCost = 0.;
  m_finalCost = 0.;
  m_numResiduals = 0;
  m_numParams = 0;
  m_converged = false;
  m_uConcentration = 0.;
  m_uSigma = 0.;
  m_uRSD = 0.;
  m_npConcentration = 0.;
  m_npSigma = 0.;
  m_npRSD = 0.;
  m_puConcentration = 0.;
  m_puSigma = 0.;
  m_puRSD = 0.;
  m_amConcentration = 0.;
  m_amSigma = 0.;
  m_amRSD = 0.;
  m_cmConcentration = 0.;
  m_cmSigma = 0.;
  m_cmRSD = 0.;
  m_fitROIEnergies.clear();
  m_fitROIDataCounts.clear();
  m_fitROIModelCounts.clear();
  m_continuumCounts.clear();
  m_coincCounts.clear();
  m_residualsX.clear();
  m_residualsY.clear();
  m_ceresResults.clear_data();
}