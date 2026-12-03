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

#ifndef CALIBRATEXRFRESULTSDIALOG_H
#define CALIBRATEXRFRESULTSDIALOG_H

//Qt includes
#include <QDialog>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFontMetrics>
#include <QTabWidget>
//External includes
#include "qcustomplot.h"
//Project Qt includes
#include "okbutton.h"
#include "cancelbutton.h"
#include "questionbutton.h"
#include "updatablelabel.h"
#include "nonupdatablelabel.h"
#include "custommsgbox.h"
#include "ceresdiagnosticswidget.h"
//Project includes
#include "kfilemanager.h"
#include "kresultsmanager.h"
//C++ includes
#include <string>

/**
 * Class for building the XRF 'Calibrate' dialog box
 **/
class CalibrateXRFResultsDialog : public QDialog
{
  Q_OBJECT

public:
  explicit CalibrateXRFResultsDialog(QWidget* parent = nullptr);
 
  ~CalibrateXRFResultsDialog();
  
  /**
   * Plots the curve fit
   **/
  void plot_fit();

  /**
   * Displays the Ceres Solver solution
   **/
  void display_solver_results();

private:
  QWidget* layout_plot_tab();
  QWidget* layout_results_tab();

  /**
   * Save the calibration fit results to the laoded parameter set
   **/
  void save_cal_values();
  
  //Various widgets.
  //These are only the ones that need to be accessed at some point after creation.
  QTabWidget* m_mainTabWidget;

  QCustomPlot* m_XRFPlot;
  QCustomPlot* m_residualsPlot;

  CeresDiagnosticsWidget* m_ceresDiagnostics;
  
  NonUpdatableLabel* m_CField;
  NonUpdatableLabel* m_B3Field;
  NonUpdatableLabel* m_B4Field;
  NonUpdatableLabel* m_B5Field;
  NonUpdatableLabel* m_B6Field;
  NonUpdatableLabel* m_B7Field;
  NonUpdatableLabel* m_B8Field;
  NonUpdatableLabel* m_B9Field;
  NonUpdatableLabel* m_B10Field;
  NonUpdatableLabel* m_B11Field;
  NonUpdatableLabel* m_B12Field;
  NonUpdatableLabel* m_B13Field;
  NonUpdatableLabel* m_B14Field;

  OkButton* m_acceptButton;

  unsigned int m_fieldHeight = 25;
  unsigned int m_minFieldWidth = 200;

signals:


private slots:

  void on_accept_button_clicked();
};

#endif