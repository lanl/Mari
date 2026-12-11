#include "resultsresidualswidget.h"
#include <cmath>
#include <algorithm>

ResultsResidualsWidget::ResultsResidualsWidget(QWidget* parent)
    : QWidget(parent)
{
  QVBoxLayout* layout = new QVBoxLayout(this);

  QFont font;
  font.setPointSize(11);

  m_resultsPlot = new QCustomPlot(this);
  m_resultsPlot->yAxis->setLabelFont(font);
  m_resultsPlot->yAxis->setLabel("Counts");
  m_resultsPlot->xAxis->setTickLabels(false);
  m_resultsPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

  m_residualsPlot = new QCustomPlot(this);
  m_residualsPlot->xAxis->setLabelFont(font);
  m_residualsPlot->yAxis->setLabelFont(font);
  m_residualsPlot->xAxis->setLabel("Energy (keV)");
  m_residualsPlot->yAxis->setLabel("Residual");
  m_residualsPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

  layout->addWidget(m_resultsPlot, 3);     // 3:1 height ratio
  layout->addWidget(m_residualsPlot, 1);

  // Make plot areas align
  auto* marginGroup = new QCPMarginGroup(m_resultsPlot);
  m_resultsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);
  m_residualsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);

  // Sync top/bottom secondary axes too
  connect(m_resultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_resultsPlot->xAxis2, SLOT(setRange(QCPRange)));
  connect(m_residualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_residualsPlot->xAxis2, SLOT(setRange(QCPRange)));

  // Sync main and residual x ranges
  connect(m_resultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_residualsPlot->xAxis, SLOT(setRange(QCPRange)));
  connect(m_residualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_resultsPlot->xAxis, SLOT(setRange(QCPRange)));

  // Replot the other widget when one range changes
  connect(m_resultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_residualsPlot, SLOT(replot()));

  connect(m_residualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_resultsPlot, SLOT(replot()));

}

void ResultsResidualsWidget::clear()
{
  m_resultsPlot->clearGraphs();
  m_residualsPlot->clearGraphs();
  m_resultsPlot->replot();
  m_residualsPlot->replot();
}

void ResultsResidualsWidget::fill_graphs(const QVector<double>& a_dataX,
                                         const QVector<double>& a_dataY,
                                         const QVector<double>& a_modelY,
                                         const QVector<double>& a_residualsX,
                                         const QVector<double>& a_residualsY)
{
  clear();
  if (a_dataX.empty() || a_dataY.empty() ) 
  {
    return;
  }

  m_resultsPlot->addGraph();
  m_resultsPlot->graph(0)->setData(a_dataX, a_dataY);
  m_resultsPlot->graph(0)->setLineStyle(QCPGraph::lsStepCenter);
  m_resultsPlot->graph(0)->setPen(QPen(Qt::blue));
  m_resultsPlot->addGraph();
  m_resultsPlot->graph(1)->setData(a_dataX, a_modelY);
  m_resultsPlot->graph(1)->setLineStyle(QCPGraph::lsLine);
  m_resultsPlot->graph(1)->setPen(QPen(Qt::red));


  m_residualsPlot->addGraph();
  m_residualsPlot->graph(0)->setData(a_residualsX, a_residualsY);
  m_residualsPlot->graph(0)->setLineStyle(QCPGraph::lsStepCenter);
  m_residualsPlot->graph(0)->setPen(QPen(Qt::blue));

  m_resultsPlot->rescaleAxes();
  m_residualsPlot->rescaleAxes();
  m_resultsPlot->replot();
  m_residualsPlot->replot();
}