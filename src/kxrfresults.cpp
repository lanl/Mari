#include "kxrfresults.h"

KXRFResults::KXRFResults()
{
  KDevLogger::getInstance().logEvent("KXRFResults object constructed");
}

KXRFResults::~KXRFResults()
{
  KDevLogger::getInstance().logEvent("KXRFResults object destructed");
}

void KXRFResults::clear_data() 
{
  m_residualsY.clear();
  m_ceresResults.clear_data();
  m_fitROIEnergies.clear();
  m_fitROIDataCounts.clear();
  m_fitROIModelCounts.clear();
  m_continuumCounts.clear();
  m_coincCounts.clear();
  m_residualsX.clear();

}