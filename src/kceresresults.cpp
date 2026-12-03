#include "kceresresults.h"

KCeresResults::KCeresResults()
{
  KDevLogger::getInstance().logEvent("KCeresResults object constructed");
}

KCeresResults::~KCeresResults()
{
  KDevLogger::getInstance().logEvent("KCeresResults object destructed");
}

void KCeresResults::clear_data() 
{
  m_linearSolverType.clear();
  m_terminationType.clear();
  m_message.clear();
  m_gradMaxNorm = 0.;
  m_relDecrease = 0.;
  m_stepNorm = 0.;
  m_stepSucess = false;
  m_reducedChiSquared = 0.;
  m_initialCost = 0.;
  m_finalCost = 0.;
  m_costDrop = 0.;
  m_numResidualEvals = 0;
  m_numJacobianEvals = 0;
  m_totalIterations = 0;
  m_numSuccessfulSteps = 0;
  m_numUnsuccessfulSteps = 0;
  m_totalTime = 0.;
  m_jacobianTime = 0.;
  m_linearSolverTime = 0.;
}