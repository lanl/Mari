#include "advancedanadialog.h"

AdvancedAnaDialog::AdvancedAnaDialog(QWidget *parent)
    : QDialog(parent)
{
  KDevLogger::getInstance().logEvent("AdvancedAnaDialog object constructed");
  resize(500, 350);
  this->setWindowTitle("Advanced Analysis Options");
  this->setStyleSheet("background-color: white");

  //Main dialog vertical layout
  QVBoxLayout* advAnaVLayout = new QVBoxLayout(this);

  //Horizontal layout for the calibrations header
  QHBoxLayout* calHeaderHLayout = new QHBoxLayout();
  QLabel* calHeader = new QLabel;
  calHeader->setText("Internal Calibrations:");
  calHeader->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  calHeaderHLayout->addWidget(calHeader);

  //Horizontal layout for FWHM radio buttons
  QHBoxLayout* FWHMButtonHLayout = new QHBoxLayout();
  QLabel* FWHMLabel = new QLabel();
  FWHMLabel->setText("FWHM:");
  FWHMLabel->setStyleSheet("font-weight: bold;");
  //
  m_autoFWHMButton = new QRadioButton();
  QLabel* AutoLabel = new QLabel();
  AutoLabel->setText("Automatic");
  m_FWHMQuestionButton = new QuestionButton;
  //
  m_parameterFWHMButton = new QRadioButton();
  QLabel* patrameterFWHMLabel = new QLabel();
  patrameterFWHMLabel->setText("From Parameter Set");
  //setup radio button group
  QButtonGroup* FWHMGroup = new QButtonGroup(this);
  FWHMGroup->addButton(m_autoFWHMButton);
  FWHMGroup->addButton(m_parameterFWHMButton);
  //set radio button default states
  m_autoFWHMButton->setChecked(true);
  m_parameterFWHMButton->setChecked(false);
  //
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(FWHMLabel);
  FWHMButtonHLayout->addWidget(m_FWHMQuestionButton);
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(m_autoFWHMButton);
  FWHMButtonHLayout->addWidget(AutoLabel);
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(m_parameterFWHMButton);
  FWHMButtonHLayout->addWidget(patrameterFWHMLabel);
  FWHMButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for Tailing radio buttons
  QHBoxLayout* tailingButtonHLayout = new QHBoxLayout();
  QLabel* tailingLabel = new QLabel();
  tailingLabel->setText("Tailing: ");
  tailingLabel->setStyleSheet("font-weight: bold;");
  m_tailingQuestionButton = new QuestionButton;
  //
  m_autoTailingButton = new QRadioButton();
  QLabel* autoTailingLabel = new QLabel();
  autoTailingLabel->setText("Automatic");
  //
  m_parameterTailingButton = new QRadioButton();
  QLabel* parameterTailingLabel = new QLabel();
  parameterTailingLabel->setText("From Parameter Set");
  //setup radio button group
  QButtonGroup* tailingGroup = new QButtonGroup(this);
  tailingGroup->addButton(m_autoTailingButton);
  tailingGroup->addButton(m_parameterTailingButton);
  //set radio button default states
  m_autoTailingButton->setChecked(true);
  m_parameterTailingButton->setChecked(false);
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(tailingLabel);
  tailingButtonHLayout->addWidget(m_tailingQuestionButton);
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(m_autoTailingButton);
  tailingButtonHLayout->addWidget(autoTailingLabel);
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(m_parameterTailingButton);
  tailingButtonHLayout->addWidget(parameterTailingLabel);
  tailingButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for the fitting header
  QHBoxLayout* fittingHeaderHLayout = new QHBoxLayout();
  QLabel* fittingHeader = new QLabel;
  fittingHeader->setText("Fitting Models:");
  fittingHeader->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  fittingHeaderHLayout->addWidget(fittingHeader);

  //Horizontal layout for voigt model radio buttons
  QHBoxLayout* voigtButtonHLayout = new QHBoxLayout();
  QLabel* voigtLabel = new QLabel();
  voigtLabel->setText("Voigt Function Model:");
  voigtLabel->setStyleSheet("font-weight: bold;");
  m_voigtQuestionButton = new QuestionButton;
  //
  m_fadeevaButton = new QRadioButton();
  QLabel* fadeevaLabel = new QLabel();
  fadeevaLabel->setText("Fadeeva");
  //
  m_czosnykaButton = new QRadioButton();
  QLabel* czosnykaLabel = new QLabel();
  czosnykaLabel->setText("Czosnyka");
  //setup radio button group
  QButtonGroup* voigtGroup = new QButtonGroup(this);
  voigtGroup->addButton(m_fadeevaButton);
  voigtGroup->addButton(m_czosnykaButton);
  m_fadeevaButton->setChecked(false);
  m_czosnykaButton->setChecked(true);
  //
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(voigtLabel);
  voigtButtonHLayout->addWidget(m_voigtQuestionButton);
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(m_fadeevaButton);
  voigtButtonHLayout->addWidget(fadeevaLabel);
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(m_czosnykaButton);
  voigtButtonHLayout->addWidget(czosnykaLabel);
  voigtButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for algorithm model radio buttons
  QHBoxLayout* algoButtonHLayout = new QHBoxLayout();
  QLabel* algoLabel = new QLabel();
  algoLabel->setText("Minimizer Model:");
  algoLabel->setStyleSheet("font-weight: bold;");
  m_algoQuestionButton = new QuestionButton;
  //
  m_qrButton = new QRadioButton();
  QLabel* qrLabel = new QLabel();
  qrLabel->setText("DENSE_QR");
  //
  m_choleskyButton = new QRadioButton();
  QLabel* choleskyLabel = new QLabel();
  choleskyLabel->setText("DENSE_NORMAL_CHOLESKY");
  //setup radio button group
  QButtonGroup* algoGroup = new QButtonGroup(this);
  algoGroup->addButton(m_qrButton);
  algoGroup->addButton(m_choleskyButton);
  m_qrButton->setChecked(true);
  m_choleskyButton->setChecked(false);
  //
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(algoLabel);
  algoButtonHLayout->addWidget(m_algoQuestionButton);
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(m_qrButton);
  algoButtonHLayout->addWidget(qrLabel);
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(m_choleskyButton);
  algoButtonHLayout->addWidget(choleskyLabel);
  algoButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for iteratons box
  QHBoxLayout* iterationsBoxHLayout = new QHBoxLayout();
  QLabel* iterationsHeader = new QLabel();
  iterationsHeader->setText("Max Minimizer Iterations:");
  iterationsHeader->setStyleSheet("font-weight: bold;");
  //
  m_iterationsQuestionButton = new QuestionButton;
  m_iterationsField = new UpdatableLabel();
  m_iterationsField->setText("50");
  //
  iterationsBoxHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  iterationsBoxHLayout->addWidget(iterationsHeader);
  iterationsBoxHLayout->addWidget(m_iterationsQuestionButton);
  iterationsBoxHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  iterationsBoxHLayout->addWidget(m_iterationsField);
  iterationsBoxHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for ok and cancel buttons
  QHBoxLayout* okCancelHLayout = new QHBoxLayout();
  m_applyButton = new OkButton();
  m_applyButton->setText("Apply");
  m_applyButton->setFixedWidth(85);
  CancelButton* cancelButton = new CancelButton();

  okCancelHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  okCancelHLayout->addWidget(m_applyButton);
  okCancelHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  okCancelHLayout->addWidget(cancelButton);
  okCancelHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Put the H layouts in main V layout
  advAnaVLayout->addLayout(calHeaderHLayout);
  advAnaVLayout->addLayout(FWHMButtonHLayout);
  advAnaVLayout->addLayout(tailingButtonHLayout);
  advAnaVLayout->addLayout(fittingHeaderHLayout);
  advAnaVLayout->addLayout(voigtButtonHLayout);
  advAnaVLayout->addLayout(algoButtonHLayout);
  advAnaVLayout->addLayout(iterationsBoxHLayout);
  advAnaVLayout->addItem(new QSpacerItem(1, 30, QSizePolicy::Minimum, QSizePolicy::Fixed));
  advAnaVLayout->addLayout(okCancelHLayout);

  //Question button connections
  connect(m_FWHMQuestionButton,       &QPushButton::clicked, this, &AdvancedAnaDialog::on_FWHM_question_button_clicked);
  connect(m_tailingQuestionButton,    &QPushButton::clicked, this, &AdvancedAnaDialog::on_tailing_question_button_clicked);
  connect(m_voigtQuestionButton,      &QPushButton::clicked, this, &AdvancedAnaDialog::on_voigt_question_button_clicked);
  connect(m_algoQuestionButton,       &QPushButton::clicked, this, &AdvancedAnaDialog::on_algo_question_button_clicked);
  connect(m_iterationsQuestionButton, &QPushButton::clicked, this, &AdvancedAnaDialog::on_iterations_question_button_clicked);

  connect(m_applyButton, &QPushButton::clicked, this, &QDialog::accept);
  //connect cancel button to Qt internal close (reject) mechanism
  connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

AdvancedAnaDialog::~AdvancedAnaDialog()
{
  KDevLogger::getInstance().logEvent("AdvancedAnaDialog object destructed");
}

void AdvancedAnaDialog::on_FWHM_question_button_clicked()
{
  QString htmlTable = R"(
      <table border="1" cellspacing="0" cellpadding="6" width="100%">
          <tr bgcolor="#e6e6e6">
              <th align="left">Automatic</th>
              <th align="left">From Parameter Set</th>
          </tr>
          <tr>
              <td>Perform an automatic internal FWHM calibration from the supplied XRF spectrum.</td>
              <td>Do not perform an automatic internal FWHM calibration.</td>
          </tr>
          <tr>
              <td>Use this calibration for the XRF analysis. 
              Following the analysis, you can save the calibration to the parameter set from the <b>Results</b> tab if desired.</td>
              <td>Use the calibration from the loaded paramter set.</td>
          </tr>
      </table>
  )";

  CustomMsgBox msgBox(htmlTable);
  int ret = msgBox.exec();
}

bool AdvancedAnaDialog::get_doFWHMCal()
{
  return m_autoFWHMButton->isChecked();
}

bool AdvancedAnaDialog::get_doTailingCal()
{
  return m_autoTailingButton->isChecked();
}

unsigned int AdvancedAnaDialog::get_algoType()
{
  if(m_czosnykaButton->isChecked())
  {
    return 0;
  }
  else if(m_fadeevaButton->isChecked())
  {
    return 1;
  }
  return 0;
}

unsigned int AdvancedAnaDialog::get_maxIterations()
{
  return m_iterationsField->text().toUInt();
}

void AdvancedAnaDialog::on_tailing_question_button_clicked()
{
  QString htmlTable = R"(
      <table border="1" cellspacing="0" cellpadding="6" width="100%">
          <tr bgcolor="#e6e6e6">
              <th align="left">Automatic</th>
              <th align="left">From Parameter Set</th>
          </tr>
          <tr>
              <td>Perform an automatic internal tailing calibration from the supplied XRF spectrum.</td>
              <td>Do not perform an automatic internal tailing calibration.</td>
          </tr>
          <tr>
              <td>Use this calibration for the XRF analysis. 
              Following the analysis, you can save the calibration to the parameter set from the <b>Results</b> tab if desired.</td>
              <td>Use the calibration from the loaded paramter set.</td>
          </tr>
      </table>
  )";

  CustomMsgBox msgBox(htmlTable);
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_voigt_question_button_clicked()
{
  QString htmlTable = R"(
      <table border="1" cellspacing="0" cellpadding="6" width="100%">
          <tr bgcolor="#e6e6e6">
              <th align="left">Feature</th>
              <th align="left">Faddeeva</th>
              <th align="left">Czosnyka</th>
          </tr>
          <tr>
              <td><b>Mathematical Form</b></td>
              <td>Piecewise complex-plane series, continued fractions, and Algorithm 916</td>
              <td>Closed-form algebraic/elementary formula (no complex math or special functions)</td>
          </tr>
          <tr>
              <td><b>Accuracy</b></td>
              <td><b>Machine precision</b> (~10<sup>&minus;13</sup> to 10<sup>&minus;15</sup> relative error) across all regimes</td>
              <td><b>Empirical approximation</b> (~0.5% to a few percent relative error, similar to pseudo-Voigt)</td>
          </tr>
          <tr>
              <td><b>Asymptotic Tails (Wings)</b></td>
              <td>Exact 1/x<sup>2</sup> Lorentzian tail behavior at arbitrarily large distances</td>
              <td>Degrades in the far wings depending on the Gaussian-to-Lorentzian width ratio</td>
          </tr>
          <tr>
              <td><b>Limiting Cases</b></td>
              <td>Smoothly handles pure Gaussian (&gamma; &rarr; 0) and pure Lorentzian (&sigma; &rarr; 0)</td>
              <td>Explicitly constructed to reduce smoothly to a pure Gaussian limit</td>
          </tr>
          <tr>
              <td><b>Computational Cost</b></td>
              <td>Moderate (tens of nanoseconds per evaluation in compiled C/C++)</td>
              <td>Very fast (simple elementary operations; trivial to inline in fitting loops)</td>
          </tr>
      </table>
  )";
  CustomMsgBox msgBox(htmlTable);
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_algo_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>If you have thousands of residuals (m) fitting only a handful of parameters (n),"
                            "and your parameters are well-scaled, Cholesky will noticeably reduce solve times </p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_iterations_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Maximum number of iterations perfomed my minimizer. </p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_apply_button_clicked()
{
  KDevLogger::getInstance().logEvent("User selected Advanced Analysis Options Apply");
}