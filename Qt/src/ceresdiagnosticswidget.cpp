#include "ceresdiagnosticswidget.h"

CeresDiagnosticsWidget::CeresDiagnosticsWidget(QWidget* parent)
    : QWidget(parent)
{
  //Create the main vertical layout
  QVBoxLayout* ceresDiagnosticsVLayout = new QVBoxLayout(this);

  //Horizontal layout for Algorithm & Convergence title.
  QHBoxLayout* algoAndConvTitleHLayout = new QHBoxLayout();
  QLabel* algoAndConvTitleLabel = new QLabel;
  algoAndConvTitleLabel->setText("Solver Convergence and Fit Quality");
  algoAndConvTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  m_algoAndConvButton = new QuestionButton;
  algoAndConvTitleHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoAndConvTitleHLayout->addWidget(algoAndConvTitleLabel);
  algoAndConvTitleHLayout->addWidget(m_algoAndConvButton);
  algoAndConvTitleHLayout->addItem(new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  algoAndConvTitleHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for termination line.
  QHBoxLayout* terminationHLayout = new QHBoxLayout();
  QLabel* algoLabel = new QLabel;
  algoLabel->setText("Algorithm Type :");
  m_algoField = new NonUpdatableLabel;
  m_algoField->setFixedWidth(175); 
  QLabel* terminationLabel = new QLabel;
  terminationLabel->setText("Termination Type :");
  m_terminationField = new NonUpdatableLabel;
  m_terminationField->setFixedWidth(175); 
  QLabel* chiSqLabel = new QLabel;
  chiSqLabel->setText("&chi;<sup>2</sup> :");
  m_chiSqField = new NonUpdatableLabel;
  m_chiSqField->setFixedWidth(100); 
  m_chiSqButton = new QuestionButton;
  terminationHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  terminationHLayout->addWidget(algoLabel);
  terminationHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  terminationHLayout->addWidget(m_algoField);
  terminationHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  terminationHLayout->addWidget(terminationLabel);
  terminationHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  terminationHLayout->addWidget(m_terminationField);
  terminationHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  terminationHLayout->addWidget(chiSqLabel);
  terminationHLayout->addWidget(m_chiSqButton);
  terminationHLayout->addWidget(m_chiSqField);
  terminationHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for message line.
  QHBoxLayout* messageHLayout = new QHBoxLayout();
  QLabel* msgLabel = new QLabel;
  msgLabel->setText("Message :");
  m_msgField = new NonUpdatableLabel;
  //m_msgField->setFixedWidth(732); 
  messageHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  messageHLayout->addWidget(msgLabel);
  messageHLayout->addItem(new QSpacerItem(39 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  messageHLayout->addWidget(m_msgField);
  messageHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for cost line.
  QHBoxLayout* costHLayout = new QHBoxLayout();
  QLabel* initCostLabel = new QLabel;
  initCostLabel->setText("Initial Cost :");
  m_initCostField = new NonUpdatableLabel;
  m_initCostField->setFixedWidth(130); 
  m_initCostButton = new QuestionButton;
  QLabel* finalCostLabel = new QLabel;
  finalCostLabel->setText("Final Cost :");
  m_finalCostField = new NonUpdatableLabel;
  m_finalCostField->setFixedWidth(130); 
  m_finalCostButton = new QuestionButton;
  QLabel* stepSuccessLabel = new QLabel;
  stepSuccessLabel->setText("Step Success :");
  m_stepSuccessField = new NonUpdatableLabel;
  m_stepSuccessField->setFixedWidth(130); 
  m_stepSuccessButton = new QuestionButton;
  costHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  costHLayout->addWidget(initCostLabel);
  costHLayout->addWidget(m_initCostButton);
  costHLayout->addItem(new QSpacerItem(51, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  costHLayout->addWidget(m_initCostField);
  costHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  costHLayout->addWidget(finalCostLabel);
  costHLayout->addWidget(m_finalCostButton);
  costHLayout->addItem(new QSpacerItem(42, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  costHLayout->addWidget(m_finalCostField);
  costHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  costHLayout->addWidget(stepSuccessLabel);
  costHLayout->addWidget(m_stepSuccessButton);
  costHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  costHLayout->addWidget(m_stepSuccessField);
  costHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for gradient line.
  QHBoxLayout* gradientHLayout = new QHBoxLayout();
  QLabel* gradMaxlLabel = new QLabel;
  gradMaxlLabel->setText("Gradient Max Norm :");
  m_gradMaxField = new NonUpdatableLabel;
  m_gradMaxField->setFixedWidth(130); 
  m_gradMaxButton = new QuestionButton;
  QLabel* relDecreaseLabel = new QLabel;
  relDecreaseLabel->setText("Relative Decrease :");
  m_relDecreaseField = new NonUpdatableLabel;
  m_relDecreaseField->setFixedWidth(130); 
  m_relDecreaseButton = new QuestionButton;
  QLabel* stepNormLabel = new QLabel;
  stepNormLabel->setText("Step Norm :");
  m_stepNormField = new NonUpdatableLabel;
  m_stepNormField->setFixedWidth(130); 
  m_stepNormButton = new QuestionButton;
  gradientHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  gradientHLayout->addWidget(gradMaxlLabel);
  gradientHLayout->addWidget(m_gradMaxButton);
  gradientHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  gradientHLayout->addWidget(m_gradMaxField);
  gradientHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  gradientHLayout->addWidget(relDecreaseLabel);
  gradientHLayout->addWidget(m_relDecreaseButton);
  gradientHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  gradientHLayout->addWidget(m_relDecreaseField);
  gradientHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  gradientHLayout->addWidget(stepNormLabel);
  gradientHLayout->addWidget(m_stepNormButton);
  gradientHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  gradientHLayout->addWidget(m_stepNormField);
  gradientHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  ceresDiagnosticsVLayout->addItem(new QSpacerItem(1, 20, QSizePolicy::Minimum, QSizePolicy::Fixed));
  ceresDiagnosticsVLayout->addLayout(algoAndConvTitleHLayout);
  ceresDiagnosticsVLayout->addLayout(terminationHLayout);
  ceresDiagnosticsVLayout->addLayout(messageHLayout);
  ceresDiagnosticsVLayout->addItem(new QSpacerItem(1, 20, QSizePolicy::Minimum, QSizePolicy::Fixed));
  ceresDiagnosticsVLayout->addLayout(costHLayout);
  ceresDiagnosticsVLayout->addLayout(gradientHLayout);

  //Question button connections
  connect(m_algoAndConvButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_algoAndConv_button_clicked);
  connect(m_initCostButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_initCost_button_clicked);
  connect(m_finalCostButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_finalCost_button_clicked);
  connect(m_stepSuccessButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_stepSuccess_button_clicked);
  connect(m_chiSqButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_chiSq_button_clicked);
  connect(m_gradMaxButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_gradMax_button_clicked);
  connect(m_relDecreaseButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_relDecrease_button_clicked);
  connect(m_stepNormButton,  &QPushButton::clicked, this, &CeresDiagnosticsWidget::on_stepNorm_button_clicked);
}

void CeresDiagnosticsWidget::on_algoAndConv_button_clicked()
{
  const QString message = R"(
  <p><b>Possible Convergence Patterns: </b></p>
  <p></p>
  <table border="1" cellspacing="0" cellpadding="6">
  <tr>
    <th>Gradient Max Norm</th>
    <th>Step Norm</th>
    <th>Relative Decrease</th>
    <th>Likely Interpretation</th>
  </tr>
  <tr>
    <td>Small</td>
    <td>Small</td>
    <td>Any/noisy</td>
    <td>Probably converged</td>
  </tr>
  <tr>
    <td>Large</td>
    <td>Small</td>
    <td>Poor</td>
    <td>Stalled, constrained, or poorly scaled</td>
  </tr>
  <tr>
    <td>Large</td>
    <td>Large</td>
    <td>Positive</td>
    <td>Still making progress</td>
  </tr>
  <tr>
    <td>Small</td>
    <td>Large</td>
    <td>Positive</td>
    <td>Flat or weakly identified direction</td>
  </tr>
  <tr>
    <td>Large</td>
    <td>Large</td>
    <td>Negative</td>
    <td>Poor trial step or inaccurate local model</td>
  </tr>
  <tr>
    <td>Small</td>
    <td>Small</td>
    <td>Near 1</td>
    <td>Strong numerical convergence</td>
  </tr>
  </table>

  <p>See User's Manual for a more detailed description.</p>
  )";

  CustomMsgBox msgBox(message);
  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_initCost_button_clicked()
{
  CustomMsgBox msgBox(tr("<p><b>The value of the objective/cost function before optimization begins.</b></p>"
                         "<p>Initial and final cost values establish the absolute baseline for the optimization, "
                         "showing exactly how much the solver improved the model from its starting assumptions."
                         "Tracking these values helps you immediately understand the optimization trajectory.</p>"
                         "<p><b>Large drop:</b> Confirms the initial guesses were highly inaccurate but the solver successfully "
                         "navigated to a far superior configuration. </p>"
                         "<p><b>Small drop:</b> Signals either an already optimal starting point, a completely frozen/constrained system, "
                         "or a solver stuck instantly in a local trap.</p>"));
  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_finalCost_button_clicked()
{
  CustomMsgBox msgBox(tr("<p><b>The value of the objective/cost function after the final iteration.</b></p>"
                         "<p>Initial and final cost values establish the absolute baseline for the optimization, "
                         "showing exactly how much the solver improved the model from its starting assumptions."
                         "Tracking these values helps you immediately understand the optimization trajectory. </p>"
                         "<p><b>Large drop:</b> Confirms the initial guesses were highly inaccurate but the solver successfully "
                         "navigated to a far superior configuration. </p>"
                         "<p><b>Small drop:</b> Signals either an already optimal starting point, a completely frozen/constrained system, "
                         "or a solver stuck instantly in a local trap.</p>"));


  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_stepSuccess_button_clicked()
{
  CustomMsgBox msgBox(tr("<p><b>Success of the last recorded iteration</b></p>"
                         "<p>May be a failed or rejected trial step, depending on why Ceres terminated</p>"));

  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_chiSq_button_clicked()
{
  const QString message = R"(
  <b>The reduced chi-squared statistic.</b>
  <table align="center" cellspacing="0" cellpadding="2">
    <tr>
      <td rowspan="2" valign="middle" style="font-size:14px;">
        &chi;<sup>2</sup><sub>&nu;</sub>
        =
        &chi;<sup>2</sup> / &nu;
        =
      </td>
  
      <td align="center" style="font-size:14px;">
        2 &times; Final Cost
      </td>
    </tr>
  
    <tr>
      <td align="center"
          style="font-size:14px; border-top:1px solid black;">
        N &minus; M
      </td>
    </tr>
  </table>
  
  <p>Where:</p>
  

    N = Number of residuals (data measurements);
    M = Number of free, optimized parameters;
    &nu; = N &minus; M = Degrees of Freedom (DoF)

  <ul>
  <li> <b>&chi;<sup>2</sup> &asymp; 1.0 Ideal Fit. </b> The residual errors match the expected measurement noise.</li>
  <li> <b>&chi;<sup>2</sup> &#8811; 1.0 Underfitting or Underestimated Noise. </b>The model fails to capture the data variance, 
  or the data is very noisy.</li>
  <li> <b>&chi;<sup>2</sup> &#8810; 1.0 Overfitting or Overestimated Noise. </b> The model is fitting random noise, 
  or the error bars are artificially inflated.</li>
  </ul>

  )";

  CustomMsgBox msgBox(message);
  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_gradMax_button_clicked()
{
  const QString message = R"(

  <p><b>The largest absolute component of the cost gradient.</b></p>

  <ul>
  <li> <b>Large gradient max norm </b> At least one parameter direction can still substantially reduce the cost.</li>
  <li> <b>Small gradient max norm</b> The cost is locally flat with respect to every free parameter. The solver is near a stationary point.</li>
  <li> <b>Near zero </b> Necessary for a well-converged optimum, assuming the derivatives are correct.</li>
  </ul>

  <p>See User's Manual for a more detailed description.</p>
  )";

  CustomMsgBox msgBox(message);
  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_relDecrease_button_clicked()
{
  const QString message = R"(

  <p><b>How closely the actual improvement matched the improvement Ceres predicted for that step.</b></p>

  <ul>
  <li> <b>Near 1 </b> The local model predicted the cost reduction accurately.</li>
  <li> <b>Between 0 and 1</b> Cost decreased, but less than predicted</li>
  <li> <b>Greater than 1 </b> Cost decreased more than predicted</li>
  <li> <b>Near 0 </b> The step produced almost none of the predicted improvement</li>
  <li> <b>Negative </b> The actual cost increased</li>
  </ul>
  )";

  CustomMsgBox msgBox(message);
  int ret = msgBox.exec();
}

void CeresDiagnosticsWidget::on_stepNorm_button_clicked()
{
  const QString message = R"(

  <p><b>How far the fitted parameters moved during the latest iteration.</b></p>

  <ul>
  <li> <b>Large </b> Parameters are still changing significantly.</li>
  <li> <b>Decreasing</b> The solver is settling into a solution.</li>
  <li> <b>Very small </b> Further parameter updates are negligible.</li>
  </ul>
  )";

  CustomMsgBox msgBox(message);
  int ret = msgBox.exec();
}