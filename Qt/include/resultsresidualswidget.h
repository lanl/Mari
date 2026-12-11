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

#ifndef RESULTSRESIDUALSWIDGET_H
#define RESULTSRESIDUALSWIDGET_H

//Qt includes
#include <QWidget>
#include <QVBoxLayout>
#include <QVector>
//External includes
#include "qcustomplot.h"
//Project includes
#include "kfwhmcalibration.h"

/**
  * Custom widget for a data plot with fit curve and a residuals plot
  * Data+fit plot on top, residuals underneath.
  **/
class ResultsResidualsWidget : public QWidget
{
  Q_OBJECT

public:
  explicit ResultsResidualsWidget(QWidget* parent = nullptr);

  /**
   * Plot the data, fitted curve and residuals for one ROI.
   **/
  void fill_graphs(const QVector<double>& a_dataX,
                   const QVector<double>& a_dataY,
                   const QVector<double>& a_modelY,
                   const QVector<double>& a_residualsX,
                   const QVector<double>& a_residualsY);

  /**
   * Clear both plots (call before a new analysis).
   **/
  void clear();

private:
  QCustomPlot* m_resultsPlot;
  QCustomPlot* m_residualsPlot;
};

#endif