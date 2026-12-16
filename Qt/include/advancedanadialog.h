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

#ifndef ADVANCEDANADIALOG_H
#define ADVANCEDANADIALOG_H

//Qt includes
#include <QDialog>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QDoubleValidator>
//Project Qt includes
#include "okbutton.h"
#include "cancelbutton.h"
#include "updatablelabel.h"
#include "nonupdatablelabel.h"
#include "custommsgbox.h"
#include "questionbutton.h"
//Project includes
#include "krunmanager.h"
#include "kanalysisworker.h"
//C++ includes
#include <string>

/**
 * Class for building the 'Advanced Options' dialog box
 **/
class AdvancedAnaDialog : public QDialog
{
  Q_OBJECT

public:
  explicit AdvancedAnaDialog(QWidget* parent = nullptr);
  ~AdvancedAnaDialog();

  bool get_doFWHMCal();
  bool get_doTailingCal();
  unsigned int get_algoType();
  unsigned int get_maxIterations();
  
private:

  //Various widgets.
  //These are only the ones that need to be accessed at some point after creation.
  QRadioButton*   m_autoFWHMButton;
  QRadioButton*   m_parameterFWHMButton;
  QuestionButton* m_FWHMQuestionButton;

  QRadioButton*   m_autoTailingButton;
  QRadioButton*   m_parameterTailingButton;
  QuestionButton* m_tailingQuestionButton;

  QRadioButton*   m_czosnykaButton;
  QRadioButton*   m_fadeevaButton;
  QuestionButton* m_voigtQuestionButton;

  QRadioButton*   m_qrButton;
  QRadioButton*   m_choleskyButton;
  QuestionButton* m_algoQuestionButton;

  UpdatableLabel* m_iterationsField;
  QuestionButton* m_iterationsQuestionButton;

  OkButton*       m_applyButton;

signals:


private slots:
void on_FWHM_question_button_clicked();
void on_tailing_question_button_clicked();
void on_voigt_question_button_clicked();
void on_algo_question_button_clicked();
void on_iterations_question_button_clicked();

void on_apply_button_clicked();
};

#endif