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
  m_autoFWHMQuestionButton = new QuestionButton;
  //
  m_parameterFWHMButton = new QRadioButton();
  QLabel* patrameterFWHMLabel = new QLabel();
  patrameterFWHMLabel->setText("From Parameter Set");
  m_parameterFWHMQuestionButton = new QuestionButton;
  //
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(FWHMLabel);
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(m_autoFWHMButton);
  FWHMButtonHLayout->addWidget(AutoLabel);
  FWHMButtonHLayout->addWidget(m_autoFWHMQuestionButton);
  FWHMButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMButtonHLayout->addWidget(m_parameterFWHMButton);
  FWHMButtonHLayout->addWidget(patrameterFWHMLabel);
  FWHMButtonHLayout->addWidget(m_parameterFWHMQuestionButton);
  FWHMButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for Tailing radio buttons
  QHBoxLayout* tailingButtonHLayout = new QHBoxLayout();
  QLabel* tailingLabel = new QLabel();
  tailingLabel->setText("Tailing:");
  tailingLabel->setStyleSheet("font-weight: bold;");
  //
  m_autoTailingButton = new QRadioButton();
  QLabel* autoTailingLabel = new QLabel();
  autoTailingLabel->setText("Automatic");
  m_autoTailingQuestionButton = new QuestionButton;
  //
  m_parameterTailingButton = new QRadioButton();
  QLabel* parameterTailingLabel = new QLabel();
  parameterTailingLabel->setText("From Parameter Set");
  m_parameterTailingQuestionButton = new QuestionButton;
  //
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(tailingLabel);
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(m_autoTailingButton);
  tailingButtonHLayout->addWidget(autoTailingLabel);
  tailingButtonHLayout->addWidget(m_autoTailingQuestionButton);
  tailingButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  tailingButtonHLayout->addWidget(m_parameterTailingButton);
  tailingButtonHLayout->addWidget(parameterTailingLabel);
  tailingButtonHLayout->addWidget(m_parameterTailingQuestionButton);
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
  //
  m_czosnykaButton = new QRadioButton();
  QLabel* czosnykaLabel = new QLabel();
  czosnykaLabel->setText("Czosnyka Approx.");
  m_czosnykaQuestionButton = new QuestionButton;
  //
  m_fadeevaButton = new QRadioButton();
  QLabel* fadeevaLabel = new QLabel();
  fadeevaLabel->setText("True Fadeeva");
  m_fadeevaQuestionButton = new QuestionButton;
  //
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(voigtLabel);
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(m_czosnykaButton);
  voigtButtonHLayout->addWidget(czosnykaLabel);
  voigtButtonHLayout->addWidget(m_czosnykaQuestionButton);
  voigtButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  voigtButtonHLayout->addWidget(m_fadeevaButton);
  voigtButtonHLayout->addWidget(fadeevaLabel);
  voigtButtonHLayout->addWidget(m_fadeevaQuestionButton);
  voigtButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for algorithm model radio buttons
  QHBoxLayout* algoButtonHLayout = new QHBoxLayout();
  QLabel* algoLabel = new QLabel();
  algoLabel->setText("Minimizer Model:");
  algoLabel->setStyleSheet("font-weight: bold;");
  //
  m_qrButton = new QRadioButton();
  QLabel* qrLabel = new QLabel();
  qrLabel->setText("DENSE_QR");
  m_qrQuestionButton = new QuestionButton;
  //
  m_choleskyButton = new QRadioButton();
  QLabel* choleskyLabel = new QLabel();
  choleskyLabel->setText("DENSE_NORMAL_CHOLESKY");
  m_choleskyQuestionButton = new QuestionButton;
  //
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(algoLabel);
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(m_qrButton);
  algoButtonHLayout->addWidget(qrLabel);
  algoButtonHLayout->addWidget(m_qrQuestionButton);
  algoButtonHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  algoButtonHLayout->addWidget(m_choleskyButton);
  algoButtonHLayout->addWidget(choleskyLabel);
  algoButtonHLayout->addWidget(m_choleskyQuestionButton);
  algoButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for iteratons box
  QHBoxLayout* iterationsBoxHLayout = new QHBoxLayout();
  QLabel* iterationsHeader = new QLabel();
  iterationsHeader->setText("Max Minimizer Iterations:");
  iterationsHeader->setStyleSheet("font-weight: bold;");
  //
  m_iterationsQuestionButton = new QuestionButton;
  m_iterationsField = new UpdatableLabel();;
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
  connect(m_autoFWHMQuestionButton,         &QPushButton::clicked, this, &AdvancedAnaDialog::on_auto_FWHM_question_button_clicked);
  connect(m_parameterFWHMQuestionButton,    &QPushButton::clicked, this, &AdvancedAnaDialog::on_parameter_FWHM_question_button_clicked);
  connect(m_autoTailingQuestionButton,      &QPushButton::clicked, this, &AdvancedAnaDialog::on_auto_tailing_question_button_clicked);
  connect(m_parameterTailingQuestionButton, &QPushButton::clicked, this, &AdvancedAnaDialog::on_parameter_tailing_question_button_clicked);
  connect(m_czosnykaQuestionButton,         &QPushButton::clicked, this, &AdvancedAnaDialog::on_czosnyka_question_button_clicked);
  connect(m_fadeevaQuestionButton,          &QPushButton::clicked, this, &AdvancedAnaDialog::on_fadeeva_question_button_clicked);
  connect(m_qrQuestionButton,               &QPushButton::clicked, this, &AdvancedAnaDialog::on_qr_question_button_clicked);
  connect(m_choleskyQuestionButton,         &QPushButton::clicked, this, &AdvancedAnaDialog::on_cholesky_question_button_clicked);
  connect(m_iterationsQuestionButton,       &QPushButton::clicked, this, &AdvancedAnaDialog::on_iterations_question_button_clicked);

  //connect cancel button to Qt internal close (reject) mechanism
  connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

AdvancedAnaDialog::~AdvancedAnaDialog()
{
  KDevLogger::getInstance().logEvent("AdvancedAnaDialog object destructed");
}

void AdvancedAnaDialog::on_auto_FWHM_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Perform an automatic internal FWHM calibration from the supplied XRF spectrum.</p>"
                         "<p>Use this calibration for the XRF analysis</p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_parameter_FWHM_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Do not perform an automatic internal FWHM calibration..</p>"
                         "<p>Use the calibration from the supplied paramter set.</p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_auto_tailing_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Perform an automatic internal tailing calibration from the supplied XRF spectrum.</p>"
                         "<p>Use this calibration for the XRF analysis</p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_parameter_tailing_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Do not perform an automatic internal tailing calibration..</p>"
                         "<p>Use the calibration from the supplied paramter set.</p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_czosnyka_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>Czosnyka approximation to the voigt function. </p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_fadeeva_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>True voigt function model using Fadeeva function. </p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_qr_question_button_clicked()
{
  CustomMsgBox msgBox(tr("<p>For most small-to-medium dense problems (up to a few hundred parameters). </p>"
                         "<p>Safest choice because it prevents precision loss and convergence failures on poorly scaled data. </p>"));
  int ret = msgBox.exec();
}

void AdvancedAnaDialog::on_cholesky_question_button_clicked()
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

}