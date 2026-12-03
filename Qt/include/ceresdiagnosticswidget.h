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

#ifndef CERESDIAGNOSTICSWIDGET_H
#define CERESDIAGNOSTICSWIDGET_H

//Qt includes
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFontMetrics>
//External includes
//Project Qt includes
#include "okbutton.h"
#include "cancelbutton.h"
#include "questionbutton.h"
#include "updatablelabel.h"
#include "nonupdatablelabel.h"
#include "custommsgbox.h"
//Project includes
#include "kresultsmanager.h"
//C++ includes
#include <string>

/**
 * Container to hold all the boxes for Ceres fit result diagnostics
 **/
class CeresDiagnosticsWidget : public QWidget
{
  Q_OBJECT

public:
  explicit CeresDiagnosticsWidget(QWidget *parent = nullptr);

  NonUpdatableLabel* m_algoField;
  QuestionButton*    m_algoAndConvButton;
  NonUpdatableLabel* m_terminationField;
  NonUpdatableLabel* m_msgField;
  QuestionButton*    m_chiSqButton;
  NonUpdatableLabel* m_chiSqField;
  QuestionButton*    m_initCostButton;
  NonUpdatableLabel* m_initCostField;
  QuestionButton*    m_finalCostButton;
  NonUpdatableLabel* m_finalCostField;
  QuestionButton*    m_stepSuccessButton;
  NonUpdatableLabel* m_stepSuccessField;
  QuestionButton*    m_gradMaxButton;
  NonUpdatableLabel* m_gradMaxField;
  QuestionButton*    m_relDecreaseButton;
  NonUpdatableLabel* m_relDecreaseField;
  QuestionButton*    m_stepNormButton;
  NonUpdatableLabel* m_stepNormField;

private:

signals:


private slots:
  void on_algoAndConv_button_clicked();
  void on_initCost_button_clicked();
  void on_finalCost_button_clicked();
  void on_stepSuccess_button_clicked();
  void on_chiSq_button_clicked();
  void on_gradMax_button_clicked();
  void on_relDecrease_button_clicked();
  void on_stepNorm_button_clicked();

};


#endif