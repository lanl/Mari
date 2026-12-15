#include "kanalysisoptions.h"

KAnalysisOptions::KAnalysisOptions()
{
  KDevLogger::getInstance().logEvent("KAnalysisOptions object constructed");
}

KAnalysisOptions::~KAnalysisOptions()
{
  KDevLogger::getInstance().logEvent("KAnalysisOptions object destructed");
}

void KAnalysisOptions::reset_options() 
{
  m_doKED = false;
  m_doXRF = false;
  m_doLowCXRF = false;
  m_doFittingAna = false;
  m_doROIAna = false;
  m_sampTemp;
  m_doFWHMCal = true;
  m_doTailingCal = true;
  m_algoType = 0;
  m_maxIterations = 50;
}