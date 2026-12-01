#include "aboutmarihelpdialog.h"

AboutMariHelpDialog::AboutMariHelpDialog(QWidget* parent)
    : QDialog(parent)
{
  KDevLogger::getInstance().logEvent("AboutMariHelpDialog object constructed");
  //gui stuff
  resize(466, 539);
  this->setStyleSheet("background-color: white");
  QVBoxLayout* newParamVLayout = new QVBoxLayout(this);
  m_mainTabWidget = new QTabWidget();
  m_mainTabWidget->setObjectName("mainTabWidget");
  m_mainTabWidget->setStyleSheet(
  "QTabWidget::pane\
  {\
    background-color: white; \
    border: 1px solid #006b75;\
    top: -1px; /* Corrects the double border issue */\
    border-top-right-radius: 8px;\
    border-bottom-left-radius: 8px;\
    border-bottom-right-radius: 8px;\
  }\
  QTabBar::tab \
  {\
    background: #006b75;\
    color: white;\
    font-weight: bold;\
    font-size: 12px;\
    border: 1px solid #005975;\
    /*border-left: 1px solid #005975;*/\
    border-bottom-color: #005975;\
    border-top-left-radius: 8px;\
    border-top-right-radius: 8px;\
    min-width: 8ex;\
    padding: 5px;\
  }\
  QTabBar::tab:selected \
  { \
    background-color: white; \
    color: #005975; \
    border-left: 1px solid #006b75;\
    border-bottom: -1px;\
  }");
  // Add tabs to the QTabWidget
  m_mainTabWidget->addTab(layout_disclaimer_tab(), "Disclaimer");
  m_mainTabWidget->addTab(layout_license_tab(),    "License");
  m_mainTabWidget->addTab(layout_credits_tab(),    "Credits");
  m_mainTabWidget->addTab(layout_contact_tab(),    "Contact");


  //Horizontal layout for ok and cancel buttons
  QHBoxLayout* okButtonHLayout = new QHBoxLayout();
  m_okButton = new OkButton();
  m_okButton->setFixedWidth(65);
  okButtonHLayout->addItem(new QSpacerItem(10, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  okButtonHLayout->addWidget(m_okButton);
  okButtonHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));


  //Put the H layouts in main V layout
  newParamVLayout->addWidget(m_mainTabWidget);
  newParamVLayout->addLayout(okButtonHLayout);
  //connect ok button to internal slot
  connect(m_okButton, &QPushButton::clicked, this, &AboutMariHelpDialog::on_ok_button_clicked);
}

AboutMariHelpDialog::~AboutMariHelpDialog()
{
  KDevLogger::getInstance().logEvent("AboutMariHelpDialog object destructed");
}

QWidget* AboutMariHelpDialog::layout_disclaimer_tab()
{
  QWidget* disclaimerPage = new QWidget(m_mainTabWidget);
  disclaimerPage->setObjectName("disclaimerPage");
  //Create the main vertical layout
  QVBoxLayout* disclaimerPgVLayout = new QVBoxLayout(disclaimerPage);
  disclaimerPgVLayout->setObjectName("disclaimerPgVLayout");

  return disclaimerPage;
}


QWidget* AboutMariHelpDialog::layout_license_tab()
{
  QWidget* licensePage = new QWidget(m_mainTabWidget);
  licensePage->setObjectName("licensePage");
  //Create the main vertical layout
  QVBoxLayout* licensePgVLayout = new QVBoxLayout(licensePage);
  licensePgVLayout->setObjectName("licensePgVLayout");

  return licensePage;
}

QWidget* AboutMariHelpDialog::layout_credits_tab()
{
  QWidget* creditsPage = new QWidget(m_mainTabWidget);
  creditsPage->setObjectName("creditsPage");
  //Create the main vertical layout
  QVBoxLayout* creditsPgVLayout = new QVBoxLayout(creditsPage);
  creditsPgVLayout->setObjectName("creditsPgVLayout");

  return creditsPage;
}

QWidget* AboutMariHelpDialog::layout_contact_tab()
{
  QWidget* contactPage = new QWidget(m_mainTabWidget);
  contactPage->setObjectName("contactPage");
  //Create the main vertical layout
  QVBoxLayout* contactPgVLayout = new QVBoxLayout(contactPage);
  contactPgVLayout->setObjectName("contactPgVLayout");

  return contactPage;
}

void AboutMariHelpDialog::on_ok_button_clicked()
{
  accept();
}


