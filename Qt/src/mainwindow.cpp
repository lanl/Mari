#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) 
: QMainWindow(parent),
  m_cd109Line(nullptr),
  m_puKEdgeLine(nullptr),
  m_uKEdgeLine(nullptr),
  m_puKAlpha1Line(nullptr),
  m_puKAlpha2Line(nullptr),
  m_puKAlpha3Line(nullptr),
  m_puKBeta1Line(nullptr),
  m_puKBeta2Line(nullptr),
  m_puKBeta3Line(nullptr),
  m_puKBeta4Line(nullptr),
  m_puKBeta5Line(nullptr),
  m_puKO23Line(nullptr),
  m_puKP23Line(nullptr),
  m_uKAlpha1Line(nullptr),
  m_uKAlpha2Line(nullptr),
  m_uKAlpha3Line(nullptr),
  m_uKBeta1Line(nullptr),
  m_uKBeta3Line(nullptr),
  m_uKBeta2Line(nullptr),
  m_uKBeta4Line(nullptr),
  m_uKBeta5Line(nullptr),
  m_uKO23Line(nullptr),
  m_uKP23Line(nullptr),
  m_amKAlpha1Line(nullptr),
  m_amKAlpha2Line(nullptr),
  m_amKAlpha3Line(nullptr),
  m_amKBeta1Line(nullptr),
  m_amKBeta3Line(nullptr),
  m_amKBeta2Line(nullptr),
  m_amKBeta4Line(nullptr),
  m_amKBeta5Line(nullptr),
  m_amKO23Line(nullptr),
  m_amKP23Line(nullptr),
  m_cmKAlpha1Line(nullptr),
  m_cmKAlpha2Line(nullptr),
  m_cmKAlpha3Line(nullptr),
  m_cmKBeta1Line(nullptr),
  m_cmKBeta3Line(nullptr),
  m_cmKBeta2Line(nullptr),
  m_cmKBeta4Line(nullptr),
  m_cmKBeta5Line(nullptr),
  m_cmKO23Line(nullptr),
  m_cmKP23Line(nullptr),
  m_npKAlpha1Line(nullptr),
  m_npKAlpha2Line(nullptr),
  m_npKAlpha3Line(nullptr),
  m_npKBeta1Line(nullptr),
  m_npKBeta3Line(nullptr),
  m_npKBeta2Line(nullptr),
  m_npKBeta4Line(nullptr),
  m_npKBeta5Line(nullptr),
  m_npKO23Line(nullptr),
  m_npKP23Line(nullptr),
  m_eu154_123Line(nullptr),
  m_eu155_105Line(nullptr)
{
  setWindowTitle("UMAREKAWARI (Mari) v1.0     Hybrid K-Edge Densitometry Software");
  //load settings from previous session
  load_settings();
  //Make the  central widget.
  m_mainTabWidget = new QTabWidget();
  // Add tabs to the QTabWidget
  m_mainTabWidget->addTab(layout_spectrum_tab(), "Spectrum View");
  m_mainTabWidget->addTab(layout_results_tab(), "Results");
  m_mainTabWidget->addTab(layout_compare_tab(), "Compare");
  //#C4C4C3
  QMenuBar* menuBar = this->menuBar(); // Get the QMenuBar instance
  if (menuBar) 
  {
    menuBar->setStyleSheet("QMenuBar {background-color: #f8f9fa; color: black;}"
                           "QMenuBar::item:selected {background-color: #005975; color: white; border-bottom: 2px solid #b84e41;}"
                           "QMenu::item:selected {background-color: #005975; color: white;}");
  }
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
    }"
  );

  //Set the m_mainTabWidget as the central widget of the main window.
  //This automatically sets the QMainWindow as the parent of m_mainTabWidget
  setCentralWidget(m_mainTabWidget);

  create_actions(); // Create actions for menus
  create_menus(); // Create the menu bar and menus

  connect(m_KEDPlot, SIGNAL(mouseMove(QMouseEvent*)), this, SLOT(on_KED_mouse_move(QMouseEvent*)));
  connect(m_XRFPlot, SIGNAL(mouseMove(QMouseEvent*)), this, SLOT(on_XRF_mouse_move(QMouseEvent*)));
  connect(&KFileManager::getInstance(), &KFileManager::errorMessage, this, &MainWindow::print_error_message);
  connect(&KResultsManager::getInstance(), &KResultsManager::send_KED_results, this, &MainWindow::print_KED_results);
  connect(&KResultsManager::getInstance(), &KResultsManager::send_XRF_results, this, &MainWindow::print_XRF_results);
  connect(&KResultsManager::getInstance(), &KResultsManager::send_FWHM_calibration_results, this, &MainWindow::print_FWHM_cal_results);
  connect(&KResultsManager::getInstance(), &KResultsManager::send_FWHM_model, this, &MainWindow::print_FWHM_model);
  connect(&KResultsManager::getInstance(), &KResultsManager::send_results_summary, this, &MainWindow::print_results_summary);
  connect(m_KEDPlot, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(on_ked_mouse_pressed(QMouseEvent*)));
  connect(m_KEDPlot, SIGNAL(mouseRelease(QMouseEvent*)), this, SLOT(on_ked_mouse_released(QMouseEvent*)));
  connect(m_XRFPlot, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(on_xrf_mouse_pressed(QMouseEvent*)));
  connect(m_XRFPlot, SIGNAL(mouseRelease(QMouseEvent*)), this, SLOT(on_xrf_mouse_released(QMouseEvent*)));
  connect(this, &MainWindow::KED_widget_status, &KKEDPlotManager::getInstance(), &KKEDPlotManager::set_widget_status);
  connect(this, &MainWindow::XRF_widget_status, &KXRFPlotManager::getInstance(), &KXRFPlotManager::set_widget_status);
  connect(&KKEDPlotManager::getInstance(), &KKEDPlotManager::plot_fit_too_signal, this, &MainWindow::plot_KED_fit_curve);
  connect(&KRunManager::getInstance(), &KRunManager::send_cal_XRF_success, this, &MainWindow::display_XRF_cal_results);
}


MainWindow::~MainWindow() 
{
  //No explicit Qt widget memory management needed for child widgets 
  //as they are deleted with parent
}

QWidget* MainWindow::findUltimateParent(QWidget* a_widget)
{
  if (!a_widget) 
  {
    return nullptr;
  }
  QWidget* currentParent = a_widget;
  while (currentParent->parentWidget()) 
  {
    currentParent = currentParent->parentWidget();
  }
  return currentParent;
}

QList<QWidget*> MainWindow::getWidgetList() const
{
  // Get all top-level widgets
  return QApplication::topLevelWidgets();
}

QWidget* MainWindow::layout_spectrum_tab()
{
  QWidget* spectrumPage = new QWidget(m_mainTabWidget);
  //Create the main vertical layout
  //Top is KED area
  //Bottom is XRF area
  QVBoxLayout* specPgVLayout = new QVBoxLayout(spectrumPage);
  m_specPgUpperWidget = new QWidget;
  m_specPgLowerWidget = new QWidget;

  //Create the ked horizontal layout
  //Left side is plotting tabs
  //Right side is ked plot
  QHBoxLayout* kedAreaHLayout = new QHBoxLayout(m_specPgUpperWidget);
  //make the tab widget for the ked plotting info, tools, etc.
  QTabWidget* kedTabWidget = new QTabWidget();
  kedTabWidget->setStyleSheet("QTabWidget::pane {background-color: #f8f9fa;}"
                              "QTabBar::tab:selected {background-color: #f8f9fa;}");
  kedTabWidget->setMaximumWidth(500);
  kedTabWidget->setMaximumHeight(400);

  //Create the xrf horizontal layout
  //Left side is plotting tabs
  //Right side is xrf plot
  QHBoxLayout* xrfAreaHLayout = new QHBoxLayout(m_specPgLowerWidget);
  //make the tab widget for the xrf plotting info, tools, etc.
  QTabWidget* xrfTabWidget = new QTabWidget();
  xrfTabWidget->setStyleSheet("QTabWidget::pane {background-color: #f8f9fa;}"
                              "QTabBar::tab:selected {background-color: #f8f9fa;}");
  xrfTabWidget->setMaximumWidth(500);
  xrfTabWidget->setMaximumHeight(400);

  //Create a horizontal line to separate KED and XRF areas
  QFrame* kedXrfLine = new QFrame();
  kedXrfLine->setFrameShape(QFrame::HLine);
  kedXrfLine->setStyleSheet("color: #006b75;");
  kedXrfLine->setLineWidth(2);

  //Add the upper and lower widgets to the main vertical layout
  specPgVLayout->addWidget(m_specPgUpperWidget);
  specPgVLayout->addWidget(kedXrfLine);
  specPgVLayout->addWidget(m_specPgLowerWidget);

  //Add the spec info page object to ked Tab widget
  kedTabWidget->addTab(layout_KED_specInfo_tab(), "Spectrum Info");
  //Add the plot tools page object to ked Tab widget
  kedTabWidget->addTab(layout_KED_plotTools_tab(), "Plot Tools");

  //Add the ked tab widget to the ked area H layout
  kedAreaHLayout->addWidget(kedTabWidget,1); //set a 1:2 column width ratio
  //Add the ked plot widget to the ked area H layout
  kedAreaHLayout->addWidget(layout_KED_plotting_area(),2); //set a 1:2 column width ratio
  //Set the ked tab widget size policy
  kedTabWidget->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

  //Add the spec info page object to xrf Tab widget
  xrfTabWidget->addTab(layout_XRF_specInfo_tab(), "Spectrum Info");
  //Add the plot tools page object to xrf Tab widget
  xrfTabWidget->addTab(layout_XRF_plotTools_tab(), "Plot Tools");

  //Add the xrf tab widget to the xrf area H layout
  xrfAreaHLayout->addWidget(xrfTabWidget,1);
  //Add the xrf plot widget to the xrf area H layout
  xrfAreaHLayout->addWidget(layout_XRF_plotting_area(),2);
  //Set the xrf tab widget size policy
  xrfTabWidget->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

  return spectrumPage;
}

QWidget* MainWindow::layout_KED_specInfo_tab()
{
  //Spec info page object
  QWidget* kedSpecInfoPage = new QWidget();
  //Vertical layout will hold all the spectrum info horizontal layouts
  QVBoxLayout* kedSpecInfoPgVLayout = new QVBoxLayout(kedSpecInfoPage);
  
  //Horizontal layout for ked sample title.
  QHBoxLayout* kedSampTitleHLayout = new QHBoxLayout();
  QLabel* kedSampTitleLabel = new QLabel;
  kedSampTitleLabel->setText("KED Sample");
  kedSampTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  kedSampTitleHLayout->addWidget(kedSampTitleLabel);
  kedSampTitleHLayout->setAlignment(kedSampTitleLabel, Qt::AlignCenter);

  //Horizontal layout for ked sample filename.
  QHBoxLayout* kedSampFileHLayout = new QHBoxLayout();
  QLabel* kedSampFilenameLabel = new QLabel;
  kedSampFilenameLabel->setText("File Name:");
  m_KEDSampFilenameField = new NonUpdatableLabel;
  kedSampFileHLayout->addWidget(kedSampFilenameLabel);
  kedSampFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedSampFileHLayout->addWidget(m_KEDSampFilenameField);
  
  //Horizontal layout for ked sample date and channels.
  QHBoxLayout* kedSampDateHLayout = new QHBoxLayout();
  QLabel* kedSampDateLabel = new QLabel;
  kedSampDateLabel->setText("Acq. Date:");
  m_KEDSampDateField = new NonUpdatableLabel;
  QLabel* kedSampChannelLabel = new QLabel;
  kedSampChannelLabel->setText("Channels:");
  m_KEDSampChannelField = new NonUpdatableLabel;
  kedSampDateHLayout->addWidget(kedSampDateLabel);
  kedSampDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedSampDateHLayout->addWidget(m_KEDSampDateField);
  kedSampDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedSampDateHLayout->addWidget(kedSampChannelLabel);
  kedSampDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedSampDateHLayout->addWidget(m_KEDSampChannelField);
  
  //Horizontal layout for ked sample RT and LT.
  QHBoxLayout* kedSampLTHLayout = new QHBoxLayout();
  QLabel* kedSampLTLabel = new QLabel;
  kedSampLTLabel->setText("Live Time (s):");
  m_KEDSampLTField = new NonUpdatableLabel;
  QLabel* kedSampRTLabel = new QLabel;
  kedSampRTLabel->setText("Real Time (s):");
  m_KEDSampRTField = new NonUpdatableLabel;
  kedSampLTHLayout->addWidget(kedSampLTLabel);
  kedSampLTHLayout->addWidget(m_KEDSampLTField);
  kedSampLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedSampLTHLayout->addWidget(kedSampRTLabel);
  kedSampLTHLayout->addWidget(m_KEDSampRTField);

  //Horizontal layout for ked bkgd title.
  QHBoxLayout* kedBkgdTitleHLayout = new QHBoxLayout();
  QLabel* kedBkgdTitleLabel = new QLabel;
  kedBkgdTitleLabel->setText("KED Background");
  kedBkgdTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  kedBkgdTitleHLayout->addWidget(kedBkgdTitleLabel);
  kedBkgdTitleHLayout->setAlignment(kedBkgdTitleLabel, Qt::AlignCenter);

  //Horizontal layout for ked Bkg filename.
  QHBoxLayout* kedBkgdFileHLayout = new QHBoxLayout();
  QLabel* kedBkgdFilenameLabel = new QLabel;
  kedBkgdFilenameLabel->setText("File Name:");
  m_KEDBkgdFilenameField = new NonUpdatableLabel;
  kedBkgdFileHLayout->addWidget(kedBkgdFilenameLabel);
  kedBkgdFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedBkgdFileHLayout->addWidget(m_KEDBkgdFilenameField);
  
  //Horizontal layout for ked Bkgd date and channels.
  QHBoxLayout* kedBkgdDateHLayout = new QHBoxLayout();
  QLabel* kedBkgdDateLabel = new QLabel;
  kedBkgdDateLabel->setText("Acq. Date:");
  m_KEDBkgdDateField = new NonUpdatableLabel;
  QLabel* kedBkgdChannelLabel = new QLabel;
  kedBkgdChannelLabel->setText("Channels:");
  m_KEDBkgdChannelField = new NonUpdatableLabel;
  kedBkgdDateHLayout->addWidget(kedBkgdDateLabel);
  kedBkgdDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedBkgdDateHLayout->addWidget(m_KEDBkgdDateField);
  kedBkgdDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedBkgdDateHLayout->addWidget(kedBkgdChannelLabel);
  kedBkgdDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedBkgdDateHLayout->addWidget(m_KEDBkgdChannelField);
  
  //Horizontal layout for ked Bkgd RT and LT.
  QHBoxLayout* kedBkgdLTHLayout = new QHBoxLayout();
  QLabel* kedBkgdLTLabel = new QLabel;
  kedBkgdLTLabel->setText("Live Time (s):");
  m_KEDBkgdLTField = new NonUpdatableLabel;
  QLabel* kedBkgdRTLabel = new QLabel;
  kedBkgdRTLabel->setText("Real Time (s):");
  m_KEDBkgdRTField = new NonUpdatableLabel;
  kedBkgdLTHLayout->addWidget(kedBkgdLTLabel);
  kedBkgdLTHLayout->addWidget(m_KEDBkgdLTField);
  kedBkgdLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedBkgdLTHLayout->addWidget(kedBkgdRTLabel);
  kedBkgdLTHLayout->addWidget(m_KEDBkgdRTField);

  //Horizontal layout for ked Ref title.
  QHBoxLayout* kedRefTitleHLayout = new QHBoxLayout();
  QLabel* kedRefTitleLabel = new QLabel;
  kedRefTitleLabel->setText("KED Reference");
  kedRefTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  kedRefTitleHLayout->addWidget(kedRefTitleLabel);
  kedRefTitleHLayout->setAlignment(kedRefTitleLabel, Qt::AlignCenter);

  //Horizontal layout for ked Ref filename.
  QHBoxLayout* kedRefFileHLayout = new QHBoxLayout();
  QLabel* kedRefFilenameLabel = new QLabel;
  kedRefFilenameLabel->setText("File Name:");
  m_KEDRefFilenameField = new NonUpdatableLabel;
  kedRefFileHLayout->addWidget(kedRefFilenameLabel);
  kedRefFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedRefFileHLayout->addWidget(m_KEDRefFilenameField);
  
  //Horizontal layout for ked Ref date and channels.
  QHBoxLayout* kedRefDateHLayout = new QHBoxLayout();
  QLabel* kedRefDateLabel = new QLabel;
  kedRefDateLabel->setText("Acq. Date:");
  m_KEDRefDateField = new NonUpdatableLabel;
  QLabel* kedRefChannelLabel = new QLabel;
  kedRefChannelLabel->setText("Channels:");
  m_KEDRefChannelField = new NonUpdatableLabel;
  kedRefDateHLayout->addWidget(kedRefDateLabel);
  kedRefDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedRefDateHLayout->addWidget(m_KEDRefDateField);
  kedRefDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedRefDateHLayout->addWidget(kedRefChannelLabel);
  kedRefDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedRefDateHLayout->addWidget(m_KEDRefChannelField);
  
  //Horizontal layout for ked Ref RT and LT.
  QHBoxLayout* kedRefLTHLayout = new QHBoxLayout();
  QLabel* kedRefLTLabel = new QLabel;
  kedRefLTLabel->setText("Live Time (s):");
  m_KEDRefLTField = new NonUpdatableLabel;
  QLabel* kedRefRTLabel = new QLabel;
  kedRefRTLabel->setText("Real Time (s):");
  m_KEDRefRTField = new NonUpdatableLabel;
  kedRefLTHLayout->addWidget(kedRefLTLabel);
  kedRefLTHLayout->addWidget(m_KEDRefLTField);
  kedRefLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedRefLTHLayout->addWidget(kedRefRTLabel);
  kedRefLTHLayout->addWidget(m_KEDRefRTField);

  //Add the ked spec info H layouts to the V layout
  kedSpecInfoPgVLayout->addLayout(kedSampTitleHLayout);
  kedSpecInfoPgVLayout->addLayout(kedSampFileHLayout);
  kedSpecInfoPgVLayout->addLayout(kedSampDateHLayout);
  kedSpecInfoPgVLayout->addLayout(kedSampLTHLayout);
  kedSpecInfoPgVLayout->addLayout(kedBkgdTitleHLayout);
  kedSpecInfoPgVLayout->addLayout(kedBkgdFileHLayout);
  kedSpecInfoPgVLayout->addLayout(kedBkgdDateHLayout);
  kedSpecInfoPgVLayout->addLayout(kedBkgdLTHLayout);
  kedSpecInfoPgVLayout->addLayout(kedRefTitleHLayout);
  kedSpecInfoPgVLayout->addLayout(kedRefFileHLayout);
  kedSpecInfoPgVLayout->addLayout(kedRefDateHLayout);
  kedSpecInfoPgVLayout->addLayout(kedRefLTHLayout);

  return kedSpecInfoPage;
}

QWidget* MainWindow::layout_XRF_specInfo_tab()
{
  //Spec info page object
  QWidget* xrfSpecInfoPage = new QWidget();
  //Vertical layout will hold all the spectrum info horizontal layouts
  QVBoxLayout* xrfSpecInfoPgVLayout = new QVBoxLayout(xrfSpecInfoPage);

  //Horizontal layout for xrf sample title.
  QHBoxLayout* xrfSampTitleHLayout = new QHBoxLayout();
  QLabel* xrfSampTitleLabel = new QLabel;
  xrfSampTitleLabel->setText("XRF Sample");
  xrfSampTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  xrfSampTitleHLayout->addWidget(xrfSampTitleLabel);
  xrfSampTitleHLayout->setAlignment(xrfSampTitleLabel, Qt::AlignCenter);

  //Horizontal layout for xrf sample filename.
  QHBoxLayout* xrfSampFileHLayout = new QHBoxLayout();
  QLabel* xrfSampFilenameLabel = new QLabel;
  xrfSampFilenameLabel->setText("File Name:");
  m_XRFSampFilenameField = new NonUpdatableLabel;
  xrfSampFileHLayout->addWidget(xrfSampFilenameLabel);
  xrfSampFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfSampFileHLayout->addWidget(m_XRFSampFilenameField);
  
  //Horizontal layout for xrf sample date and channels.
  QHBoxLayout* xrfSampDateHLayout = new QHBoxLayout();
  QLabel* xrfSampDateLabel = new QLabel;
  xrfSampDateLabel->setText("Acq. Date:");
  m_XRFSampDateField = new NonUpdatableLabel;
  QLabel* xrfSampChannelLabel = new QLabel;
  xrfSampChannelLabel->setText("Channels:");
  m_XRFSampChannelField = new NonUpdatableLabel;
  xrfSampDateHLayout->addWidget(xrfSampDateLabel);
  xrfSampDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfSampDateHLayout->addWidget(m_XRFSampDateField);
  xrfSampDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfSampDateHLayout->addWidget(xrfSampChannelLabel);
  xrfSampDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfSampDateHLayout->addWidget(m_XRFSampChannelField);
  
  //Horizontal layout for xrf sample RT and LT.
  QHBoxLayout* xrfSampLTHLayout = new QHBoxLayout();
  QLabel* xrfSampLTLabel = new QLabel;
  xrfSampLTLabel->setText("Live Time (s):");
  m_XRFSampLTField = new NonUpdatableLabel;
  QLabel* xrfSampRTLabel = new QLabel;
  xrfSampRTLabel->setText("Real Time (s):");
  m_XRFSampRTField = new NonUpdatableLabel;
  xrfSampLTHLayout->addWidget(xrfSampLTLabel);
  xrfSampLTHLayout->addWidget(m_XRFSampLTField);
  xrfSampLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfSampLTHLayout->addWidget(xrfSampRTLabel);
  xrfSampLTHLayout->addWidget(m_XRFSampRTField);

  //Horizontal layout for xrf bkgd title.
  QHBoxLayout* xrfBkgdTitleHLayout = new QHBoxLayout();
  QLabel* xrfBkgdTitleLabel = new QLabel;
  xrfBkgdTitleLabel->setText("XRF Background");
  xrfBkgdTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  xrfBkgdTitleHLayout->addWidget(xrfBkgdTitleLabel);
  xrfBkgdTitleHLayout->setAlignment(xrfBkgdTitleLabel, Qt::AlignCenter);

  //Horizontal layout for xrf Bkg filename.
  QHBoxLayout* xrfBkgdFileHLayout = new QHBoxLayout();
  QLabel* xrfBkgdFilenameLabel = new QLabel;
  xrfBkgdFilenameLabel->setText("File Name:");
  m_XRFBkgdFilenameField = new NonUpdatableLabel;
  xrfBkgdFileHLayout->addWidget(xrfBkgdFilenameLabel);
  xrfBkgdFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfBkgdFileHLayout->addWidget(m_XRFBkgdFilenameField);
  
  //Horizontal layout for xrf Bkgd date and channels.
  QHBoxLayout* xrfBkgdDateHLayout = new QHBoxLayout();
  QLabel* xrfBkgdDateLabel = new QLabel;
  xrfBkgdDateLabel->setText("Acq. Date:");
  m_XRFBkgdDateField = new NonUpdatableLabel;
  QLabel* xrfBkgdChannelLabel = new QLabel;
  xrfBkgdChannelLabel->setText("Channels:");
  m_XRFBkgdChannelField = new NonUpdatableLabel;
  xrfBkgdDateHLayout->addWidget(xrfBkgdDateLabel);
  xrfBkgdDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfBkgdDateHLayout->addWidget(m_XRFBkgdDateField);
  xrfBkgdDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfBkgdDateHLayout->addWidget(xrfBkgdChannelLabel);
  xrfBkgdDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfBkgdDateHLayout->addWidget(m_XRFBkgdChannelField);
  
  //Horizontal layout for xrf Bkgd RT and LT.
  QHBoxLayout* xrfBkgdLTHLayout = new QHBoxLayout();
  QLabel* xrfBkgdLTLabel = new QLabel;
  xrfBkgdLTLabel->setText("Live Time (s):");
  m_XRFBkgdLTField = new NonUpdatableLabel;
  QLabel* xrfBkgdRTLabel = new QLabel;
  xrfBkgdRTLabel->setText("Real Time (s):");
  m_XRFBkgdRTField = new NonUpdatableLabel;
  xrfBkgdLTHLayout->addWidget(xrfBkgdLTLabel);
  xrfBkgdLTHLayout->addWidget(m_XRFBkgdLTField);
  xrfBkgdLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfBkgdLTHLayout->addWidget(xrfBkgdRTLabel);
  xrfBkgdLTHLayout->addWidget(m_XRFBkgdRTField);

  //Horizontal layout for xrf Ref title.
  QHBoxLayout* xrfRefTitleHLayout = new QHBoxLayout();
  QLabel* xrfRefTitleLabel = new QLabel;
  xrfRefTitleLabel->setText("XRF Reference");
  xrfRefTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  xrfRefTitleHLayout->addWidget(xrfRefTitleLabel);
  xrfRefTitleHLayout->setAlignment(xrfRefTitleLabel, Qt::AlignCenter);

  //Horizontal layout for xrf Ref filename.
  QHBoxLayout* xrfRefFileHLayout = new QHBoxLayout();
  QLabel* xrfRefFilenameLabel = new QLabel;
  xrfRefFilenameLabel->setText("File Name:");
  m_XRFRefFilenameField = new NonUpdatableLabel;
  xrfRefFileHLayout->addWidget(xrfRefFilenameLabel);
  xrfRefFileHLayout->addItem(new QSpacerItem(13, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfRefFileHLayout->addWidget(m_XRFRefFilenameField);
  
  //Horizontal layout for xrf Ref date and channels.
  QHBoxLayout* xrfRefDateHLayout = new QHBoxLayout();
  QLabel* xrfRefDateLabel = new QLabel;
  xrfRefDateLabel->setText("Acq. Date:");
  m_XRFRefDateField = new NonUpdatableLabel;
  QLabel* xrfRefChannelLabel = new QLabel;
  xrfRefChannelLabel->setText("Channels:");
  m_XRFRefChannelField = new NonUpdatableLabel;
  xrfRefDateHLayout->addWidget(xrfRefDateLabel);
  xrfRefDateHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfRefDateHLayout->addWidget(m_XRFRefDateField);
  xrfRefDateHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfRefDateHLayout->addWidget(xrfRefChannelLabel);
  xrfRefDateHLayout->addItem(new QSpacerItem(17, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfRefDateHLayout->addWidget(m_XRFRefChannelField);
  
  //Horizontal layout for xrf Ref RT and LT.
  QHBoxLayout* xrfRefLTHLayout = new QHBoxLayout();
  QLabel* xrfRefLTLabel = new QLabel;
  xrfRefLTLabel->setText("Live Time (s):");
  m_XRFRefLTField = new NonUpdatableLabel;
  QLabel* xrfRefRTLabel = new QLabel;
  xrfRefRTLabel->setText("Real Time (s):");
  m_XRFRefRTField = new NonUpdatableLabel;
  xrfRefLTHLayout->addWidget(xrfRefLTLabel);
  xrfRefLTHLayout->addWidget(m_XRFRefLTField);
  xrfRefLTHLayout->addItem(new QSpacerItem(18, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfRefLTHLayout->addWidget(xrfRefRTLabel);
  xrfRefLTHLayout->addWidget(m_XRFRefRTField);

  //Add the xrf spec info H layouts to the V layout
  xrfSpecInfoPgVLayout->addLayout(xrfSampTitleHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfSampFileHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfSampDateHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfSampLTHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfBkgdTitleHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfBkgdFileHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfBkgdDateHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfBkgdLTHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfRefTitleHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfRefFileHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfRefDateHLayout);
  xrfSpecInfoPgVLayout->addLayout(xrfRefLTHLayout);

  return xrfSpecInfoPage;
}

QWidget* MainWindow::layout_KED_plotTools_tab()
{
  //Plot tools page object
  QWidget* kedPlotToolsPage = new QWidget();
  //Vertical layout will hold all the plot tools horizontal layouts
  QVBoxLayout* m_KEDPlotToolsPgVLayout = new QVBoxLayout(kedPlotToolsPage);

  //Horizontal layout for Graphics header.
  QHBoxLayout* kedGraphicsHeaderHLayout = new QHBoxLayout();
  //Graphics header.
  QLabel* kedGraphicsLabel = new QLabel;
  kedGraphicsLabel->setText("Graphics Options");
  kedGraphicsLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  //add label to the H layout
  kedGraphicsHeaderHLayout->addWidget(kedGraphicsLabel);

  //Create a horizontal line to separate header from widgets
  QFrame* kedGraphicsLine = new QFrame();
  kedGraphicsLine->setFrameShape(QFrame::HLine);

  //Horizontal layout for lin/log radio buttons.
  QHBoxLayout* kedLogLinHLayout = new QHBoxLayout();
  //lin/log widgets
  QButtonGroup* kedLinLogGroup = new QButtonGroup(this);
  m_KEDLogButton = new QRadioButton("Log");
  m_KEDLinButton = new QRadioButton("Lin");
  kedLinLogGroup->addButton(m_KEDLogButton);
  kedLinLogGroup->addButton(m_KEDLinButton);
  CancelButton* kedRescaleButton = new CancelButton();//using cancel button color scheme
  kedRescaleButton->setText("Reset Plot");
  kedRescaleButton->setFixedWidth(100);
  //add buttons to their H layout
  kedLogLinHLayout->addWidget(m_KEDLogButton);
  kedLogLinHLayout->addWidget(m_KEDLinButton);
  kedLogLinHLayout->addWidget(kedRescaleButton);
  //set radio button default states
  m_KEDLogButton->setChecked(false);
  m_KEDLinButton->setChecked(true);
  //Connect ked log/lin buttons to slots
  connect(m_KEDLogButton, &QRadioButton::toggled, this, &MainWindow::on_KED_log_button_toggled);
  connect(m_KEDLinButton, &QRadioButton::toggled, this, &MainWindow::on_KED_lin_button_toggled);
  connect(kedRescaleButton, &QPushButton::clicked, this, &MainWindow::on_KED_reset_button_clicked);

  //Horizontal layout for sample/bkgd/ref check boxes.
  QHBoxLayout* kedFileBoxHLayout = new QHBoxLayout();
  //sample/bkgd/ref check boxes.
  m_KEDSampCheckBox = new QCheckBox("Sample");
  m_KEDSampCheckBox->setChecked(true);
  m_KEDSampCheckBox->setDisabled(true);
  m_KEDBkgdCheckBox = new QCheckBox("Background");
  m_KEDBkgdCheckBox->setChecked(true);
  m_KEDBkgdCheckBox->setDisabled(true);
  m_KEDRefCheckBox = new QCheckBox("Reference");
  m_KEDRefCheckBox->setChecked(true);
  m_KEDRefCheckBox->setDisabled(true);
  //add check boxes to their H layout
  kedFileBoxHLayout->addWidget(m_KEDSampCheckBox);
  kedFileBoxHLayout->addWidget(m_KEDBkgdCheckBox);
  kedFileBoxHLayout->addWidget(m_KEDRefCheckBox);
  //Connect ked samp check box to slot
  connect(m_KEDSampCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_samp_checkBox_toggled);
  connect(m_KEDBkgdCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_bkgd_checkBox_toggled);
  connect(m_KEDRefCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_ref_checkBox_toggled);

  //Horizontal layout for sample/bkgd/ref color drop downs.
  QHBoxLayout* kedFileColorHLayout = new QHBoxLayout();
  //sample/bkgd/ref color drop downs
  m_KEDSampComboBox = new QComboBox();
  m_KEDSampComboBox->addItem("Blue");
  m_KEDSampComboBox->addItem("Black");
  m_KEDSampComboBox->addItem("Red");
  m_KEDSampComboBox->addItem("Green");
  m_KEDSampComboBox->addItem("Cyan");
  m_KEDSampComboBox->setCurrentIndex(0);
  m_KEDSampComboBox->setDisabled(true);
  m_KEDBkgdComboBox = new QComboBox();
  m_KEDBkgdComboBox->addItem("Blue");
  m_KEDBkgdComboBox->addItem("Black");
  m_KEDBkgdComboBox->addItem("Red");
  m_KEDBkgdComboBox->addItem("Green");
  m_KEDBkgdComboBox->addItem("Cyan");
  m_KEDBkgdComboBox->setCurrentIndex(1);
  m_KEDBkgdComboBox->setDisabled(true);
  m_KEDRefComboBox = new QComboBox();
  m_KEDRefComboBox->addItem("Blue");
  m_KEDRefComboBox->addItem("Black");
  m_KEDRefComboBox->addItem("Red");
  m_KEDRefComboBox->addItem("Green");
  m_KEDRefComboBox->addItem("Cyan");
  m_KEDRefComboBox->setCurrentIndex(2);
  m_KEDRefComboBox->setDisabled(true);
  //Add combo boxes to their H layout
  kedFileColorHLayout->addWidget(m_KEDSampComboBox);
  kedFileColorHLayout->addWidget(m_KEDBkgdComboBox);
  kedFileColorHLayout->addWidget(m_KEDRefComboBox);
  connect(m_KEDSampComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_KED_samp_comboBox_toggled);
  connect(m_KEDBkgdComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_KED_bkgd_comboBox_toggled);
  connect(m_KEDRefComboBox,  QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_KED_ref_comboBox_toggled);

  //Horizontal layout for gridlines check boxes.
  QHBoxLayout* kedGridlinesHLayout = new QHBoxLayout();
  //x&y gridlines check boxes.
  m_KEDXGridCheckBox = new QCheckBox("X-axis Gridlines");
  m_KEDYGridCheckBox = new QCheckBox("Y-axis Gridlines");
  //add check boxes to their H layout
  kedGridlinesHLayout->addWidget(m_KEDXGridCheckBox);
  kedGridlinesHLayout->addWidget(m_KEDYGridCheckBox);
  //set check box default states
  m_KEDXGridCheckBox->setChecked(true);
  m_KEDYGridCheckBox->setChecked(true);
  //Connect ked log/lin buttons to slots
  connect(m_KEDXGridCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_x_grid_checkBox_toggled);
  connect(m_KEDYGridCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_y_grid_checkBox_toggled);

  //Horizontal layout for k-edge check boxes.
  QHBoxLayout* kedKEdgeLinesHLayout = new QHBoxLayout();
  //U&Pu K-Edge lines check boxes.
  m_KEDCd109CheckBox = new QCheckBox("Cd-109");
  m_KEDPuKEdgeCheckBox = new QCheckBox("Pu K-Edge");
  m_KEDUKEdgeCheckBox = new QCheckBox("U K-Edge");
  //add check boxes to their H layout
  kedKEdgeLinesHLayout->addWidget(m_KEDCd109CheckBox);
  kedKEdgeLinesHLayout->addWidget(m_KEDPuKEdgeCheckBox);
  kedKEdgeLinesHLayout->addWidget(m_KEDUKEdgeCheckBox);
  //set check box default states
  m_KEDCd109CheckBox->setChecked(false);
  m_KEDPuKEdgeCheckBox->setChecked(false);
  m_KEDUKEdgeCheckBox->setChecked(false);
  connect(m_KEDCd109CheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_cd109_checkBox_toggled);
  connect(m_KEDPuKEdgeCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_Pu_KEdge_checkBox_toggled);
  connect(m_KEDUKEdgeCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_U_KEdge_checkBox_toggled);

  //Horizontal layout for hidden fit curve check box
  QHBoxLayout* kedFitCheckBoxHLayout = new QHBoxLayout();
  m_KEDFitCheckBox = new QCheckBox("Fitted Curve");
  m_KEDFitCheckBox->setChecked(false);
  m_KEDFitCheckBox->setVisible(false);
  //add buttons to layout
  kedFitCheckBoxHLayout->addWidget(m_KEDFitCheckBox);
  connect(m_KEDFitCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_fit_curve_button_toggled);

  //Horizontal layout for Energy Cal header.
  QHBoxLayout* kedEnergyCalHeaderHLayout = new QHBoxLayout();
  //Energy Cal header.
  QLabel* kedEnergyCalLabel = new QLabel("Energy Calibration");
  kedEnergyCalLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  //add label to the H layout
  kedEnergyCalHeaderHLayout->addWidget(kedEnergyCalLabel);

  //horizontal layout for E cal radio buttons
  QHBoxLayout* kedEnergyCalButtonsHLayout = new QHBoxLayout();
  m_KEDEnergyCalGroup = new QButtonGroup(this);
  m_KEDSampEcalButton = new QRadioButton("Sample");
  m_KEDSampEcalButton->setDisabled(true);
  m_KEDBkgdEcalButton = new QRadioButton("Background");
  m_KEDBkgdEcalButton->setDisabled(true);
  m_KEDRefEcalButton = new QRadioButton("Reference");
  m_KEDRefEcalButton->setDisabled(true);
  m_KEDEnergyCalGroup->addButton(m_KEDSampEcalButton,0);
  m_KEDEnergyCalGroup->addButton(m_KEDBkgdEcalButton,1);
  m_KEDEnergyCalGroup->addButton(m_KEDRefEcalButton,2);
  //add buttons to layout
  kedEnergyCalButtonsHLayout->addWidget(m_KEDSampEcalButton);
  kedEnergyCalButtonsHLayout->addWidget(m_KEDBkgdEcalButton);
  kedEnergyCalButtonsHLayout->addWidget(m_KEDRefEcalButton);
  //connect(m_KEDSampEcalButton, &QRadioButton::toggled, this, &MainWindow::on_KED_samp_Ecal_button_toggled);
  //connect(m_KEDBkgdEcalButton, &QRadioButton::toggled, this, &MainWindow::on_KED_bkgd_Ecal_button_toggled);
  //connect(m_KEDRefEcalButton, &QRadioButton::toggled, this, &MainWindow::on_KED_ref_Ecal_button_toggled);
  connect(m_KEDEnergyCalGroup, &QButtonGroup::idToggled,
          this, &MainWindow::on_KED_Ecal_group_toggled);

  //Create a horizontal line to separate header from widgets
  QFrame* kedECalLine = new QFrame();
  kedECalLine->setFrameShape(QFrame::HLine);

  //Horizontal layout for ked E energy cal.
  QHBoxLayout* kedECalHLayout = new QHBoxLayout();
  QLabel* kedOffsetLabel = new QLabel;
  kedOffsetLabel->setText("E (keV) = ");
  m_KEDOffsetField = new UpdatableLabel;
  QLabel* kedLinearLabel = new QLabel;
  kedLinearLabel->setText(" + ");
  m_KEDLinearField = new UpdatableLabel;
  QLabel* kedQuadraticLabel = new QLabel;
  kedQuadraticLabel->setText("*ch  + ");
  m_KEDQuadraticField = new UpdatableLabel;
  QLabel* kedLastLabel = new QLabel;
  kedLastLabel->setText("*ch<sup>2</sup>");
  kedECalHLayout->addWidget(kedOffsetLabel);
  kedECalHLayout->addWidget(m_KEDOffsetField);
  kedECalHLayout->addWidget(kedLinearLabel);
  kedECalHLayout->addWidget(m_KEDLinearField);
  kedECalHLayout->addWidget(kedQuadraticLabel);
  kedECalHLayout->addWidget(m_KEDQuadraticField);
  kedECalHLayout->addWidget(kedLastLabel);
  connect(m_KEDOffsetField, &QLineEdit::returnPressed, this, &MainWindow::on_KED_offsetField_return);
  connect(m_KEDLinearField, &QLineEdit::returnPressed, this, &MainWindow::on_KED_linearField_return);
  connect(m_KEDQuadraticField, &QLineEdit::returnPressed, this, &MainWindow::on_KED_quadraticField_return);

  //Add the plot tools H layouts to the V layout
  m_KEDPlotToolsPgVLayout->addLayout(kedGraphicsHeaderHLayout);
  m_KEDPlotToolsPgVLayout->addWidget(kedGraphicsLine);
  m_KEDPlotToolsPgVLayout->addItem(new QSpacerItem(1, 13, QSizePolicy::Minimum, QSizePolicy::Fixed));
  m_KEDPlotToolsPgVLayout->addLayout(kedLogLinHLayout);
  m_KEDPlotToolsPgVLayout->addLayout(kedFileBoxHLayout);
  m_KEDPlotToolsPgVLayout->addLayout(kedFileColorHLayout);
  m_KEDPlotToolsPgVLayout->addLayout(kedGridlinesHLayout);
  m_KEDPlotToolsPgVLayout->addLayout(kedKEdgeLinesHLayout);
  m_KEDPlotToolsPgVLayout->addLayout(kedFitCheckBoxHLayout);
  m_KEDPlotToolsPgVLayout->addItem(new QSpacerItem(1, 18, QSizePolicy::Minimum, QSizePolicy::Fixed));
  m_KEDPlotToolsPgVLayout->addLayout(kedEnergyCalHeaderHLayout);
  m_KEDPlotToolsPgVLayout->addWidget(kedECalLine);
  m_KEDPlotToolsPgVLayout->addLayout(kedEnergyCalButtonsHLayout);
  m_KEDPlotToolsPgVLayout->addItem(new QSpacerItem(1, 13, QSizePolicy::Minimum, QSizePolicy::Fixed));
  m_KEDPlotToolsPgVLayout->addLayout(kedECalHLayout);
  return kedPlotToolsPage;
}

QWidget* MainWindow::layout_XRF_plotTools_tab()
{
  //Plot tools page object
  QWidget* xrfPlotToolsPage = new QWidget();
  //Vertical layout will hold all the plot tools horizontal layouts
  QVBoxLayout* xrfPlotToolsPgVLayout = new QVBoxLayout(xrfPlotToolsPage);

  //Horizontal layout for Graphics header.
  QHBoxLayout* xrfGraphicsHeaderHLayout = new QHBoxLayout();
  //Graphics header.
  QLabel* xrfGraphicsLabel = new QLabel;
  xrfGraphicsLabel->setText("Graphics Options");
  xrfGraphicsLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  //add label to the H layout
  xrfGraphicsHeaderHLayout->addWidget(xrfGraphicsLabel);

  //Create a horizontal line to separate header from widgets
  QFrame* xrfGraphicsLine = new QFrame();
  xrfGraphicsLine->setFrameShape(QFrame::HLine);

  //Horizontal layout for lin/log radio buttons.
  QHBoxLayout* xrfLogLinHLayout = new QHBoxLayout();
  //lin/log widgets
  QButtonGroup* xrfLinLogGroup = new QButtonGroup(this);
  m_XRFLogButton = new QRadioButton("Log");
  m_XRFLinButton = new QRadioButton("Lin");
  xrfLinLogGroup->addButton(m_XRFLogButton);
  xrfLinLogGroup->addButton(m_XRFLinButton);
  CancelButton* xrfRescaleButton = new CancelButton();//using cancel button color scheme
  xrfRescaleButton->setText("Reset Plot");
  xrfRescaleButton->setFixedWidth(100);
  //add radio buttons to their H layout
  xrfLogLinHLayout->addWidget(m_XRFLogButton);
  xrfLogLinHLayout->addWidget(m_XRFLinButton);
  xrfLogLinHLayout->addWidget(xrfRescaleButton);
  //set radio button default states
  m_XRFLogButton->setChecked(false);
  m_XRFLinButton->setChecked(true);
  //Connect xrf log/lin buttons to slots
  connect(m_XRFLogButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_log_button_toggled);
  connect(m_XRFLinButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_lin_button_toggled);
  connect(xrfRescaleButton, &QPushButton::clicked, this, &MainWindow::on_XRF_reset_button_clicked);

  //Horizontal layout for sample/bkgd/ref check boxes.
  QHBoxLayout* xrfFileBoxHLayout = new QHBoxLayout();
  //sample/bkgd/ref check boxes.
  m_XRFSampCheckBox = new QCheckBox("Sample");
  m_XRFSampCheckBox->setChecked(true);
  m_XRFSampCheckBox->setDisabled(true);
  m_XRFBkgdCheckBox = new QCheckBox("Background");
  m_XRFBkgdCheckBox->setChecked(true);
  m_XRFBkgdCheckBox->setDisabled(true);
  m_XRFRefCheckBox = new QCheckBox("Reference");
  m_XRFRefCheckBox->setChecked(true);
  m_XRFRefCheckBox->setDisabled(true);
  //add check boxes to their H layout
  xrfFileBoxHLayout->addWidget(m_XRFSampCheckBox);
  xrfFileBoxHLayout->addWidget(m_XRFBkgdCheckBox);
  xrfFileBoxHLayout->addWidget(m_XRFRefCheckBox);
  //Connect ked samp check box to slot
  connect(m_XRFSampCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_samp_checkBox_toggled);
  connect(m_XRFBkgdCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_bkgd_checkBox_toggled);
  connect(m_XRFRefCheckBox,  &QCheckBox::toggled, this, &MainWindow::on_XRF_ref_checkBox_toggled);

  //Horizontal layout for sample/bkgd/ref color drop downs.
  QHBoxLayout* xrfFileColorHLayout = new QHBoxLayout();
  //sample/bkgd/ref color drop downs
  m_XRFSampComboBox = new QComboBox();
  m_XRFSampComboBox->addItem("Blue");
  m_XRFSampComboBox->addItem("Black");
  m_XRFSampComboBox->addItem("Red");
  m_XRFSampComboBox->addItem("Green");
  m_XRFSampComboBox->addItem("Cyan");
  m_XRFSampComboBox->setCurrentIndex(0);
  m_XRFSampComboBox->setDisabled(true);
  m_XRFBkgdComboBox = new QComboBox();
  m_XRFBkgdComboBox->addItem("Blue");
  m_XRFBkgdComboBox->addItem("Black");
  m_XRFBkgdComboBox->addItem("Red");
  m_XRFBkgdComboBox->addItem("Green");
  m_XRFBkgdComboBox->addItem("Cyan");
  m_XRFBkgdComboBox->setCurrentIndex(1);
  m_XRFBkgdComboBox->setDisabled(true);
  m_XRFRefComboBox = new QComboBox();
  m_XRFRefComboBox->addItem("Blue");
  m_XRFRefComboBox->addItem("Black");
  m_XRFRefComboBox->addItem("Red");
  m_XRFRefComboBox->addItem("Green");
  m_XRFRefComboBox->addItem("Cyan");
  m_XRFRefComboBox->setCurrentIndex(2);
  m_XRFRefComboBox->setDisabled(true);
  //add combo boxes to their H layout
  xrfFileColorHLayout->addWidget(m_XRFSampComboBox);
  xrfFileColorHLayout->addWidget(m_XRFBkgdComboBox);
  xrfFileColorHLayout->addWidget(m_XRFRefComboBox);
  connect(m_XRFSampComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_XRF_samp_comboBox_toggled);
  connect(m_XRFBkgdComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_XRF_bkgd_comboBox_toggled);
  connect(m_XRFRefComboBox,  QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_XRF_ref_comboBox_toggled);

  //Horizontal layout for gridlines check boxes.
  QHBoxLayout* xrfGridlinesHLayout = new QHBoxLayout();
  //x&y gridlines check boxes.
  m_XRFXGridCheckBox = new QCheckBox("X-axis Gridlines");
  m_XRFYGridCheckBox = new QCheckBox("Y-axis Gridlines");
  //add check boxes to their H layout
  xrfGridlinesHLayout->addWidget(m_XRFXGridCheckBox);
  xrfGridlinesHLayout->addWidget(m_XRFYGridCheckBox);
  //set check box default states
  m_XRFXGridCheckBox->setChecked(true);
  m_XRFYGridCheckBox->setChecked(true);
  //Connect ked log/lin buttons to slots
  connect(m_XRFXGridCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_x_grid_checkBox_toggled);
  connect(m_XRFYGridCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_y_grid_checkBox_toggled);

  //Horizontal layout for U, pu, fp x-ray reference lines check boxes.
  QHBoxLayout* xrfCalLinesHLayout = new QHBoxLayout();
  //U&Pu x-ray lines check boxes.
  m_XRFPuXrayCheckBox = new QCheckBox("Pu x-rays");
  m_XRFUXrayCheckBox = new QCheckBox("U x-rays");
  m_XRFFissionCheckBox = new QCheckBox("Fission Products");
  //add check boxes to their H layout
  xrfCalLinesHLayout->addWidget(m_XRFUXrayCheckBox);
  xrfCalLinesHLayout->addWidget(m_XRFPuXrayCheckBox);
  xrfCalLinesHLayout->addWidget(m_XRFFissionCheckBox);
  //set check box default states
  m_XRFPuXrayCheckBox->setChecked(false);
  m_XRFUXrayCheckBox->setChecked(false);
  m_XRFFissionCheckBox->setChecked(false);
  connect(m_XRFPuXrayCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Pu_xray_checkBox_toggled);
  connect(m_XRFUXrayCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_U_xray_checkBox_toggled);
  connect(m_XRFFissionCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_fission_checkBox_toggled);

  //Horizontal layout for np, am, cm x-ray reference lines check boxes.
  QHBoxLayout* xrfCalLines2HLayout = new QHBoxLayout();
  //U&Pu x-ray lines check boxes.
  m_XRFNpXrayCheckBox = new QCheckBox("Np x-rays");
  m_XRFAmXrayCheckBox = new QCheckBox("Am x-rays");
  m_XRFCmXrayCheckBox = new QCheckBox("Cm x-rays");
  //add check boxes to their H layout
  xrfCalLines2HLayout->addWidget(m_XRFAmXrayCheckBox);
  xrfCalLines2HLayout->addWidget(m_XRFNpXrayCheckBox);
  xrfCalLines2HLayout->addWidget(m_XRFCmXrayCheckBox);
  //set check box default states
  m_XRFNpXrayCheckBox->setChecked(false);
  m_XRFAmXrayCheckBox->setChecked(false);
  m_XRFCmXrayCheckBox->setChecked(false);
  connect(m_XRFNpXrayCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Np_xray_checkBox_toggled);
  connect(m_XRFAmXrayCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Am_xray_checkBox_toggled);
  connect(m_XRFCmXrayCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Cm_xray_checkBox_toggled);

  //Horizontal layout for Energy Cal header.
  QHBoxLayout* xrfEnergyCalHeaderHLayout = new QHBoxLayout();
  //Energy Cal header.
  QLabel* xrfEnergyCalLabel = new QLabel("Energy Calibration");
  xrfEnergyCalLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  //add label to the H layout
  xrfEnergyCalHeaderHLayout->addWidget(xrfEnergyCalLabel);

  QHBoxLayout* xrfEnergyCalButtonsHLayout = new QHBoxLayout();
  m_XRFEnergyCalGroup = new QButtonGroup(this);
  m_XRFSampEcalButton = new QRadioButton("Sample");
  m_XRFSampEcalButton->setDisabled(true);
  m_XRFBkgdEcalButton = new QRadioButton("Background");
  m_XRFBkgdEcalButton->setDisabled(true);
  m_XRFRefEcalButton = new QRadioButton("Reference");
  m_XRFRefEcalButton->setDisabled(true);
  m_XRFEnergyCalGroup->addButton(m_XRFSampEcalButton,0);
  m_XRFEnergyCalGroup->addButton(m_XRFBkgdEcalButton,1);
  m_XRFEnergyCalGroup->addButton(m_XRFRefEcalButton,2);
  //add buttons to layout
  xrfEnergyCalButtonsHLayout->addWidget(m_XRFSampEcalButton);
  xrfEnergyCalButtonsHLayout->addWidget(m_XRFBkgdEcalButton);
  xrfEnergyCalButtonsHLayout->addWidget(m_XRFRefEcalButton);
  //connect(m_XRFSampEcalButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_samp_Ecal_button_toggled);
  //connect(m_XRFBkgdEcalButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_bkgd_Ecal_button_toggled);
  //connect(m_XRFRefEcalButton, &QRadioButton::toggled, this,  &MainWindow::on_XRF_ref_Ecal_button_toggled);
  connect(m_XRFEnergyCalGroup, &QButtonGroup::idToggled,
          this, &MainWindow::on_XRF_Ecal_group_toggled);
  //Create a horizontal line to separate header from widgets
  QFrame* xrfECalLine = new QFrame();
  xrfECalLine->setFrameShape(QFrame::HLine);

  //Horizontal layout for xrf E energy cal.
  QHBoxLayout* xrfECalHLayout = new QHBoxLayout();
  QLabel* xrfOffsetLabel = new QLabel;
  xrfOffsetLabel->setText("E (keV): ");
  m_XRFOffsetField = new UpdatableLabel;
  QLabel* xrfLinearLabel = new QLabel;
  xrfLinearLabel->setText(" + ");
  m_XRFLinearField = new UpdatableLabel;
  QLabel* xrfQuadraticLabel = new QLabel;
  xrfQuadraticLabel->setText("*ch + ");
  m_XRFQuadraticField = new UpdatableLabel;
  QLabel* xrfLastLabel = new QLabel;
  xrfLastLabel->setText("*ch<sup>2</sup>");
  xrfECalHLayout->addWidget(xrfOffsetLabel);
  xrfECalHLayout->addWidget(m_XRFOffsetField);
  xrfECalHLayout->addWidget(xrfLinearLabel);
  xrfECalHLayout->addWidget(m_XRFLinearField);
  xrfECalHLayout->addWidget(xrfQuadraticLabel);
  xrfECalHLayout->addWidget(m_XRFQuadraticField);
  xrfECalHLayout->addWidget(xrfLastLabel);
  connect(m_XRFOffsetField, &QLineEdit::returnPressed, this, &MainWindow::on_XRF_offsetField_return);
  connect(m_XRFLinearField, &QLineEdit::returnPressed, this, &MainWindow::on_XRF_linearField_return);
  connect(m_XRFQuadraticField, &QLineEdit::returnPressed, this, &MainWindow::on_XRF_quadraticField_return);

  //Add the plot tools H layouts to the V layout
  xrfPlotToolsPgVLayout->addLayout(xrfGraphicsHeaderHLayout);
  xrfPlotToolsPgVLayout->addWidget(xrfGraphicsLine);
  xrfPlotToolsPgVLayout->addItem(new QSpacerItem(1, 13, QSizePolicy::Minimum, QSizePolicy::Fixed));
  xrfPlotToolsPgVLayout->addLayout(xrfLogLinHLayout);
  xrfPlotToolsPgVLayout->addLayout(xrfFileBoxHLayout);
  xrfPlotToolsPgVLayout->addLayout(xrfFileColorHLayout);
  xrfPlotToolsPgVLayout->addLayout(xrfGridlinesHLayout);
  xrfPlotToolsPgVLayout->addLayout(xrfCalLinesHLayout);
  xrfPlotToolsPgVLayout->addLayout(xrfCalLines2HLayout);
  xrfPlotToolsPgVLayout->addItem(new QSpacerItem(1, 20, QSizePolicy::Minimum, QSizePolicy::Fixed));
  xrfPlotToolsPgVLayout->addLayout(xrfEnergyCalHeaderHLayout);
  xrfPlotToolsPgVLayout->addWidget(xrfECalLine);
  xrfPlotToolsPgVLayout->addLayout(xrfEnergyCalButtonsHLayout);
  xrfPlotToolsPgVLayout->addItem(new QSpacerItem(1, 13, QSizePolicy::Minimum, QSizePolicy::Fixed));
  xrfPlotToolsPgVLayout->addLayout(xrfECalHLayout);
  
  return xrfPlotToolsPage;
}

QWidget* MainWindow::layout_KED_plotting_area()
{
  //Plotting area object
  QWidget* kedPlottingArea = new QWidget();
  kedPlottingArea->setStyleSheet("border: 1px solid #006b75; border-radius: 8px;");
  //main vertical layout
  QVBoxLayout* kedPlottingAreaVLayout = new QVBoxLayout(kedPlottingArea);

  //horizontal layout for the plot and slider
  QHBoxLayout* kedPlottingAreaHLayout = new QHBoxLayout();
  QVBoxLayout* kedPlotVLayout = new QVBoxLayout(); //for plot itself
  QVBoxLayout* kedSliderVLayout = new QVBoxLayout();//for slider and scale box
  m_KEDPlot = new QCustomPlot(this);
  QFont labelFontX = m_KEDPlot->xAxis->labelFont();
  labelFontX.setPointSize(11);
  QFont labelFontY = m_KEDPlot->yAxis->labelFont();
  labelFontY.setPointSize(11);
  m_KEDPlot->xAxis->setLabelFont(labelFontX);
  m_KEDPlot->yAxis->setLabelFont(labelFontY);
  m_KEDPlot->xAxis->setLabel("Energy (keV)");
  m_KEDPlot->yAxis->setLabel("Counts");
  m_KEDPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  connect(m_KEDPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), m_KEDPlot->xAxis2, SLOT(setRange(QCPRange)));
  connect(m_KEDPlot->yAxis, SIGNAL(rangeChanged(QCPRange)), m_KEDPlot->yAxis2, SLOT(setRange(QCPRange)));
  connect(m_KEDPlot, SIGNAL(itemClick(QCPAbstractItem*, QMouseEvent*)),
             this, SLOT(on_KED_item_clicked(QCPAbstractItem*, QMouseEvent*)));
  // Create a vertical slider
  m_KEDSlider = new QSlider(Qt::Vertical, this);
  m_KEDSlider->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
  m_KEDSlider->setDisabled(true);
  m_KEDSlider->setRange(0, 1000);
  m_KEDSlider->setValue(500);
  m_KEDSlider->setStyleSheet(
  "QSlider:vertical \
  {\
    border: none;\
  }\
  QSlider::handle:vertical \
  {\
    background: lightgray;\
    border: 1px solid lightgray;\
    width: 18px;\
    height: 9px;\
    margin: -5px 0;\
    border-radius: 9px;\
  }");
  connect(m_KEDSlider, &QSlider::valueChanged, this, &MainWindow::on_KED_slider_changed);
  //create box to hold scale value
  m_KEDScaleField = new UpdatableLabel;
  m_KEDScaleField->setText("1.0");
  m_KEDScaleField->setFixedWidth(35);
  m_KEDScaleField->setFixedHeight(20);
  connect(m_KEDScaleField, &QLineEdit::returnPressed, this, &MainWindow::on_KED_scaler_return);

  //add widgets to V layouts
  kedPlotVLayout->addWidget(m_KEDPlot);
  kedSliderVLayout->addWidget(m_KEDSlider, 0, Qt::AlignHCenter);
  kedSliderVLayout->addWidget(m_KEDScaleField, 0, Qt::AlignHCenter);

  //add V layouts to H layout
  kedPlottingAreaHLayout->addLayout(kedPlotVLayout,1);
  kedPlottingAreaHLayout->addLayout(kedSliderVLayout,0);

  //Add the H layout to main V layout
  kedPlottingAreaVLayout->addLayout(kedPlottingAreaHLayout);
  kedPlottingAreaVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Minimum, QSizePolicy::Fixed));
  
  return kedPlottingArea;
}

QWidget* MainWindow::layout_XRF_plotting_area()
{
  //Plotting area object
  QWidget* xrfPlottingArea = new QWidget();
  xrfPlottingArea->setStyleSheet("border: 1px solid #006b75; border-radius: 8px;");
  //main vertical layout
  QVBoxLayout* xrfPlottingAreaVLayout = new QVBoxLayout(xrfPlottingArea);

  //horizontal layout for the plot and slider
  QHBoxLayout* xrfPlottingAreaHLayout = new QHBoxLayout();
  QVBoxLayout* xrfPlotVLayout = new QVBoxLayout(); //for plot itself
  QVBoxLayout* xrfSliderVLayout = new QVBoxLayout();//for slider and scale box
  m_XRFPlot = new QCustomPlot(this);
  QFont labelFontX = m_XRFPlot->xAxis->labelFont();
  labelFontX.setPointSize(11);
  QFont labelFontY = m_XRFPlot->yAxis->labelFont();
  labelFontY.setPointSize(11);
  m_XRFPlot->xAxis->setLabelFont(labelFontX);
  m_XRFPlot->yAxis->setLabelFont(labelFontY);
  m_XRFPlot->xAxis->setLabel("Energy (keV)");
  m_XRFPlot->yAxis->setLabel("Counts");
  m_XRFPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  connect(m_XRFPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), m_XRFPlot->xAxis2, SLOT(setRange(QCPRange)));
  connect(m_XRFPlot->yAxis, SIGNAL(rangeChanged(QCPRange)), m_XRFPlot->yAxis2, SLOT(setRange(QCPRange)));
  connect(m_XRFPlot, SIGNAL(itemClick(QCPAbstractItem*, QMouseEvent*)),
             this, SLOT(on_XRF_item_clicked(QCPAbstractItem*, QMouseEvent*)));
  // Create a vertical slider
  m_XRFSlider = new QSlider(Qt::Vertical, this);
  m_XRFSlider->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
  m_XRFSlider->setDisabled(true);
  m_XRFSlider->setRange(0, 1000);
  m_XRFSlider->setValue(500);
  m_XRFSlider->setStyleSheet(
  "QSlider:vertical \
  {\
    border: none;\
  }\
  QSlider::handle:vertical \
  {\
    background: lightgray;\
    border: 1px solid lightgray;\
    width: 18px;\
    height: 9px;\
    margin: -5px 0;\
    border-radius: 9px;\
  }");
  connect(m_XRFSlider, &QSlider::valueChanged, this, &MainWindow::on_XRF_slider_changed);
  //create box to hold scale value
  m_XRFScaleField = new UpdatableLabel;
  m_XRFScaleField->setText("1.0");
  m_XRFScaleField->setFixedWidth(35);
  m_XRFScaleField->setFixedHeight(20);
  connect(m_XRFScaleField, &QLineEdit::returnPressed, this, &MainWindow::on_XRF_scaler_return);

  //add widgets to V layouts
  xrfPlotVLayout->addWidget(m_XRFPlot);
  xrfSliderVLayout->addWidget(m_XRFSlider, 0, Qt::AlignHCenter);
  xrfSliderVLayout->addWidget(m_XRFScaleField, 0, Qt::AlignHCenter);

  //add V layouts to H layout
  xrfPlottingAreaHLayout->addLayout(xrfPlotVLayout,1);
  xrfPlottingAreaHLayout->addLayout(xrfSliderVLayout,0);

  //Add the H layout to main V layout
  xrfPlottingAreaVLayout->addLayout(xrfPlottingAreaHLayout);
  xrfPlottingAreaVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Minimum, QSizePolicy::Fixed));
  
  return xrfPlottingArea;
}

QWidget* MainWindow::layout_results_tab()
{
  QWidget* resultsPage = new QWidget();
  QVBoxLayout* resultsPageVLayout = new QVBoxLayout(resultsPage);
  QTabWidget* resultsTabWidget = new QTabWidget();
  resultsTabWidget->addTab(layout_results_summary_tab(), "Results Summary");
  resultsTabWidget->addTab(layout_KED_results_tab(), "KED Analysis");
  resultsTabWidget->addTab(layout_XRF_results_tab(), "XRF Analysis");
  resultsTabWidget->addTab(layout_fwhm_cal_results_tab(), "FWHM Cal.");
  resultsTabWidget->addTab(layout_rel_eff_results_tab(), "Rel. Eff.");
  resultsPageVLayout->addWidget(resultsTabWidget);
  return resultsPage;
}

QWidget* MainWindow::layout_results_summary_tab()
{
  QWidget* resultsSummaryPage = new QWidget(m_mainTabWidget);

  //Vertical layout will hold all the horizontal layouts
  QVBoxLayout* resultsSummaryVLayout = new QVBoxLayout(resultsSummaryPage);

  //Horizontal layout for the title.
  QHBoxLayout* resultsSummaryTitleHLayout = new QHBoxLayout();
  QLabel* resultsSummaryTitleLabel = new QLabel;
  resultsSummaryTitleLabel->setText("UMAREKAWARI (Mari) v1.0");
  resultsSummaryTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 15px;");
  resultsSummaryTitleHLayout->addWidget(resultsSummaryTitleLabel);
  resultsSummaryTitleHLayout->setAlignment(resultsSummaryTitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subtitle.
  QHBoxLayout* resultsSummarySubtitleHLayout = new QHBoxLayout();
  QLabel* resultsSummarySubtitleLabel = new QLabel;
  resultsSummarySubtitleLabel->setText("Hybrid K-Edge Densitometry Software");
  resultsSummarySubtitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummarySubtitleHLayout->addWidget(resultsSummarySubtitleLabel);
  resultsSummarySubtitleHLayout->setAlignment(resultsSummarySubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subsubtitle.
  QHBoxLayout* resultsSummarySubsubtitleHLayout = new QHBoxLayout();
  QLabel* resultsSummarySubsubtitleLabel = new QLabel;
  resultsSummarySubsubtitleLabel->setText("Analysis Results Summary");
  resultsSummarySubsubtitleLabel->setStyleSheet("font-weight: bold; font-size: 13px;");
  resultsSummarySubsubtitleHLayout->addWidget(resultsSummarySubsubtitleLabel);
  resultsSummarySubsubtitleHLayout->setAlignment(resultsSummarySubsubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for Date line.
  QHBoxLayout* resultsSummaryDateHLayout = new QHBoxLayout();
  QLabel* resultsSummaryDateLabel = new QLabel;
  resultsSummaryDateLabel->setText("Analysis Date:");
  m_resultsSummaryDateField = new NonUpdatableLabel;
  QLabel* resultsSummaryFacilityLabel = new QLabel;
  resultsSummaryFacilityLabel->setText("Facility:");
  m_resultsSummaryFacilityField = new NonUpdatableLabel;
  QLabel* resultsSummaryOperatorLabel = new QLabel;
  resultsSummaryOperatorLabel->setText("Operator:");
  m_resultsSummaryOperatorField = new NonUpdatableLabel;
  resultsSummaryDateHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryDateHLayout->addWidget(resultsSummaryDateLabel);
  resultsSummaryDateHLayout->addWidget(m_resultsSummaryDateField);
  resultsSummaryDateHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryDateHLayout->addWidget(resultsSummaryFacilityLabel);
  resultsSummaryDateHLayout->addWidget(m_resultsSummaryFacilityField);
  resultsSummaryDateHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryDateHLayout->addWidget(resultsSummaryOperatorLabel);
  resultsSummaryDateHLayout->addWidget(m_resultsSummaryOperatorField);
  resultsSummaryDateHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  
  //Horizontal layout for Comment line.
  QHBoxLayout* resultsSummaryCommentHLayout = new QHBoxLayout();
  QLabel* resultsSummaryCommentLabel = new QLabel;
  resultsSummaryCommentLabel->setText("Comment:");
  m_resultsSummaryCommentField = new NonUpdatableLabel;
  resultsSummaryCommentHLayout->addItem(new QSpacerItem(200, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryCommentHLayout->addWidget(resultsSummaryCommentLabel);
  resultsSummaryCommentHLayout->addItem(new QSpacerItem(16, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryCommentHLayout->addWidget(m_resultsSummaryCommentField);
  resultsSummaryCommentHLayout->addItem(new QSpacerItem(200, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Create a horizontal line to separate Header and Spectrum parts
  QFrame* commSpecLine = new QFrame();
  commSpecLine->setFrameShape(QFrame::HLine);
  commSpecLine->setStyleSheet("color: #006b75;");

 //Horizontal layout for KED XRF spec labels line.
  QHBoxLayout* kedXrfLabelsHLayout = new QHBoxLayout();
  QLabel* resultsSummaryKEDLabel = new QLabel;
  resultsSummaryKEDLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryKEDLabel->setText("KED Spectra");
  QLabel* resultsSummaryXRFLabel = new QLabel;
  resultsSummaryXRFLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryXRFLabel->setText("XRF Spectra");
  kedXrfLabelsHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedXrfLabelsHLayout->addWidget(resultsSummaryKEDLabel);
  kedXrfLabelsHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedXrfLabelsHLayout->addWidget(resultsSummaryXRFLabel);
  kedXrfLabelsHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Sample Spectrum line.
  QHBoxLayout* resultsSummarySampleHLayout = new QHBoxLayout();
  QLabel* resultsSummaryKEDSampleLabel = new QLabel;
  resultsSummaryKEDSampleLabel->setText("Sample Spectrum:");
  m_resultsSummaryKEDSampleField = new NonUpdatableLabel;
  QLabel* resultsSummaryXRFSampleLabel = new QLabel;
  resultsSummaryXRFSampleLabel->setText("Sample Spectrum:");
  m_resultsSummaryXRFSampleField = new NonUpdatableLabel;
  resultsSummarySampleHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySampleHLayout->addWidget(resultsSummaryKEDSampleLabel);
  resultsSummarySampleHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySampleHLayout->addWidget(m_resultsSummaryKEDSampleField);
  resultsSummarySampleHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySampleHLayout->addWidget(resultsSummaryXRFSampleLabel);
  resultsSummarySampleHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySampleHLayout->addWidget(m_resultsSummaryXRFSampleField);
  resultsSummarySampleHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Background Spectrum line.
  QHBoxLayout* resultsSummaryBkgdHLayout = new QHBoxLayout();
  QLabel* resultsSummaryKEDBkgdLabel = new QLabel;
  resultsSummaryKEDBkgdLabel->setText("Background Spectrum:");
  m_resultsSummaryKEDBkgdField = new NonUpdatableLabel;
  QLabel* resultsSummaryXRFBkgdLabel = new QLabel;
  resultsSummaryXRFBkgdLabel->setText("Background Spectrum:");
  m_resultsSummaryXRFBkgdField = new NonUpdatableLabel;
  resultsSummaryBkgdHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryBkgdHLayout->addWidget(resultsSummaryKEDBkgdLabel);
  resultsSummaryBkgdHLayout->addWidget(m_resultsSummaryKEDBkgdField);
  resultsSummaryBkgdHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryBkgdHLayout->addWidget(resultsSummaryXRFBkgdLabel);
  resultsSummaryBkgdHLayout->addWidget(m_resultsSummaryXRFBkgdField);
  resultsSummaryBkgdHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Reference Spectrum line.
  QHBoxLayout* resultsSummaryRefHLayout = new QHBoxLayout();
  QLabel* resultsSummaryKEDRefLabel = new QLabel;
  resultsSummaryKEDRefLabel->setText("Reference Spectrum:");
  m_resultsSummaryKEDRefField = new NonUpdatableLabel;
  QLabel* resultsSummaryXRFRefLabel = new QLabel;
  resultsSummaryXRFRefLabel->setText("Reference Spectrum:");
  m_resultsSummaryXRFRefField = new NonUpdatableLabel;
  resultsSummaryRefHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRefHLayout->addWidget(resultsSummaryKEDRefLabel);
  resultsSummaryRefHLayout->addItem(new QSpacerItem(12, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRefHLayout->addWidget(m_resultsSummaryKEDRefField);
  resultsSummaryRefHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRefHLayout->addWidget(resultsSummaryXRFRefLabel);
  resultsSummaryRefHLayout->addItem(new QSpacerItem(12, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRefHLayout->addWidget(m_resultsSummaryXRFRefField);
  resultsSummaryRefHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Parameter/Temp line.
  QHBoxLayout* resultsSummaryParamHLayout = new QHBoxLayout();
  QLabel* resultsSummaryParamLabel = new QLabel;
  resultsSummaryParamLabel->setText("Parameter Set:");
  m_resultsSummaryParamField = new NonUpdatableLabel;
  m_resultsSummaryParamField->setMinimumWidth(300);
  QLabel* resultsSummaryTempLabel = new QLabel;
  resultsSummaryTempLabel->setText("Sample Temp. (C):");
  m_resultsSummaryTempField = new NonUpdatableLabel;
  resultsSummaryParamHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryParamHLayout->addWidget(resultsSummaryParamLabel);
  resultsSummaryParamHLayout->addItem(new QSpacerItem(3, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryParamHLayout->addWidget(m_resultsSummaryParamField);
  resultsSummaryParamHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryParamHLayout->addWidget(resultsSummaryTempLabel);
  resultsSummaryParamHLayout->addWidget(m_resultsSummaryTempField);
  resultsSummaryParamHLayout->addItem(new QSpacerItem(400, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Reference line.
  QHBoxLayout* resultsSummaryReferenceHLayout = new QHBoxLayout();
  QLabel* resultsSummaryReferenceLabel = new QLabel;
  resultsSummaryReferenceLabel->setText("Reference Spectrum:");
  m_resultsSummaryReferenceField = new NonUpdatableLabel;
  resultsSummaryReferenceHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryReferenceHLayout->addWidget(resultsSummaryReferenceLabel);
  resultsSummaryReferenceHLayout->addItem(new QSpacerItem(11, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryReferenceHLayout->addWidget(m_resultsSummaryReferenceField);
  resultsSummaryReferenceHLayout->addItem(new QSpacerItem(597, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Create a horizontal line to separate Spectrum and Analysis parts
  QFrame* specAnaLine = new QFrame();
  specAnaLine->setFrameShape(QFrame::HLine);
  specAnaLine->setStyleSheet("color: #006b75;");

  //Horizontal layout for Analysis Type line.
  QHBoxLayout* resultsSummaryAnaTypeHLayout = new QHBoxLayout();
  QLabel* resultsSummaryAnaTypeLabel = new QLabel;
  resultsSummaryAnaTypeLabel->setText("Analysis Mode:");
  m_resultsSummaryAnaTypeField = new NonUpdatableLabel;
  QLabel* resultsSummaryKEDModeLabel = new QLabel;
  resultsSummaryKEDModeLabel->setText("KED Mode:");
  m_resultsSummaryKEDModeField = new NonUpdatableLabel;
  QLabel* resultsSummaryXRFModeLabel = new QLabel;
  resultsSummaryXRFModeLabel->setText("XRF Mode:");
  m_resultsSummaryXRFModeField = new NonUpdatableLabel;
  resultsSummaryAnaTypeHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryAnaTypeHLayout->addWidget(resultsSummaryAnaTypeLabel);
  resultsSummaryAnaTypeHLayout->addWidget(m_resultsSummaryAnaTypeField);
  resultsSummaryAnaTypeHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryAnaTypeHLayout->addWidget(resultsSummaryKEDModeLabel);
  resultsSummaryAnaTypeHLayout->addWidget(m_resultsSummaryKEDModeField);
  resultsSummaryAnaTypeHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryAnaTypeHLayout->addWidget(resultsSummaryXRFModeLabel);
  resultsSummaryAnaTypeHLayout->addWidget(m_resultsSummaryXRFModeField);
  resultsSummaryAnaTypeHLayout->addItem(new QSpacerItem(100, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Element Name line.
  QHBoxLayout* resultsSummaryElementHLayout = new QHBoxLayout();
  QLabel* resultsSummaryULabel = new QLabel;
  resultsSummaryULabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryULabel->setText("U");
  QLabel* resultsSummaryNpLabel = new QLabel;
  resultsSummaryNpLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryNpLabel->setText("Np");
  QLabel* resultsSummaryPuLabel = new QLabel;
  resultsSummaryPuLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryPuLabel->setText("Pu");
  QLabel* resultsSummaryAmLabel = new QLabel;
  resultsSummaryAmLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryAmLabel->setText("Am");
  QLabel* resultsSummaryCmLabel = new QLabel;
  resultsSummaryCmLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryCmLabel->setText("Cm");
  resultsSummaryElementHLayout->addItem(new QSpacerItem(425, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryElementHLayout->addWidget(resultsSummaryULabel);
  resultsSummaryElementHLayout->addItem(new QSpacerItem(35, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryElementHLayout->addWidget(resultsSummaryNpLabel);
  resultsSummaryElementHLayout->addItem(new QSpacerItem(35, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryElementHLayout->addWidget(resultsSummaryPuLabel);
  resultsSummaryElementHLayout->addItem(new QSpacerItem(35, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryElementHLayout->addWidget(resultsSummaryAmLabel);
  resultsSummaryElementHLayout->addItem(new QSpacerItem(35, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryElementHLayout->addWidget(resultsSummaryCmLabel);
  resultsSummaryElementHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Concentration line.
  QHBoxLayout* resultsSummaryConcenHLayout = new QHBoxLayout();
  QLabel* resultsSummaryConcenLabel = new QLabel;
  resultsSummaryConcenLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryConcenLabel->setText("Concentration (g/L):");
  m_resultsSummaryUConcenField  = new NonUpdatableLabel;
  m_resultsSummaryNpConcenField = new NonUpdatableLabel;
  m_resultsSummaryPuConcenField = new NonUpdatableLabel;
  m_resultsSummaryAmConcenField = new NonUpdatableLabel;
  m_resultsSummaryCmConcenField = new NonUpdatableLabel;
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryConcenHLayout->addWidget(resultsSummaryConcenLabel);
  resultsSummaryConcenHLayout->addWidget(m_resultsSummaryUConcenField);
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryConcenHLayout->addWidget(m_resultsSummaryNpConcenField);
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryConcenHLayout->addWidget(m_resultsSummaryPuConcenField);
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryConcenHLayout->addWidget(m_resultsSummaryAmConcenField);
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryConcenHLayout->addWidget(m_resultsSummaryCmConcenField);
  resultsSummaryConcenHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for Sigma line.
  QHBoxLayout* resultsSummarySigmaHLayout = new QHBoxLayout();
  QLabel* resultsSummarySigmaLabel = new QLabel;
  resultsSummarySigmaLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummarySigmaLabel->setText("Sigma (g/L):");
  m_resultsSummaryUSigmaField  = new NonUpdatableLabel;
  m_resultsSummaryNpSigmaField = new NonUpdatableLabel;
  m_resultsSummaryPuSigmaField = new NonUpdatableLabel;
  m_resultsSummaryAmSigmaField = new NonUpdatableLabel;
  m_resultsSummaryCmSigmaField = new NonUpdatableLabel;
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(resultsSummarySigmaLabel);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(49, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(m_resultsSummaryUSigmaField);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(m_resultsSummaryNpSigmaField);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(m_resultsSummaryPuSigmaField);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(m_resultsSummaryAmSigmaField);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummarySigmaHLayout->addWidget(m_resultsSummaryCmSigmaField);
  resultsSummarySigmaHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for RSD line.
  QHBoxLayout* resultsSummaryRSDHLayout = new QHBoxLayout();
  QLabel* resultsSummaryRSDLabel = new QLabel;
  resultsSummaryRSDLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  resultsSummaryRSDLabel->setText("RSD (%):");
  m_resultsSummaryURSDField  = new NonUpdatableLabel;
  m_resultsSummaryNpRSDField = new NonUpdatableLabel;
  m_resultsSummaryPuRSDField = new NonUpdatableLabel;
  m_resultsSummaryAmRSDField = new NonUpdatableLabel;
  m_resultsSummaryCmRSDField = new NonUpdatableLabel;
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(resultsSummaryRSDLabel);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(72, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(m_resultsSummaryURSDField);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(m_resultsSummaryNpRSDField);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(m_resultsSummaryPuRSDField);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(m_resultsSummaryAmRSDField);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(15, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryRSDHLayout->addWidget(m_resultsSummaryCmRSDField);
  resultsSummaryRSDHLayout->addItem(new QSpacerItem(250, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Add the H layouts to the V layout
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 15, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryTitleHLayout);
  resultsSummaryVLayout->addLayout(resultsSummarySubtitleHLayout);
  resultsSummaryVLayout->addLayout(resultsSummarySubsubtitleHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 50, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryDateHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryCommentHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 25, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addWidget(commSpecLine);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(kedXrfLabelsHLayout);
  resultsSummaryVLayout->addLayout(resultsSummarySampleHLayout);
  resultsSummaryVLayout->addLayout(resultsSummaryBkgdHLayout);
  resultsSummaryVLayout->addLayout(resultsSummaryRefHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 25, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addWidget(specAnaLine);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 25, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryParamHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 15, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryAnaTypeHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 25, QSizePolicy::Fixed, QSizePolicy::Minimum));
  resultsSummaryVLayout->addLayout(resultsSummaryElementHLayout);
  resultsSummaryVLayout->addLayout(resultsSummaryConcenHLayout);
  resultsSummaryVLayout->addLayout(resultsSummarySigmaHLayout);
  resultsSummaryVLayout->addLayout(resultsSummaryRSDHLayout);
  resultsSummaryVLayout->addItem(new QSpacerItem(1, 100, QSizePolicy::Fixed, QSizePolicy::Minimum));

  return resultsSummaryPage;
}

QWidget* MainWindow::layout_KED_results_tab()
{
  QWidget* kedResultsPage = new QWidget();
  QVBoxLayout* kedResultsPageVLayout = new QVBoxLayout(kedResultsPage);
  QTabWidget* kedResultsTabWidget = new QTabWidget();
  kedResultsTabWidget->addTab(layout_KED_results_plot_tab(), "Plot");
  kedResultsTabWidget->addTab(layout_KED_results_ceres_tab(), "Solver");
  kedResultsPageVLayout->addWidget(kedResultsTabWidget);
  
  return kedResultsPage;
}

QWidget* MainWindow::layout_KED_results_plot_tab()
{
  QWidget* KEDResultsPlotPage = new QWidget(m_mainTabWidget);

  /*
           KEDResultsWidgetsHLayout
           |--kedResultsPlotArea
           |   |--KEDResultsPlotsVLayout
           |       |--KEDResultsPlotHLayout
           |       |   |--m_KEDResultsPlot
           |       |--KEDResidualsPlotHLayout
           |           |--m_KEDResidualsPlot
           |--kedResultsWidgetArea
              |--KEDResultsButtonsVLayout
  */

  //Main vertical layout will hold all the horizontal layouts
  QVBoxLayout* KEDResultsVLayout = new QVBoxLayout(KEDResultsPlotPage);

  //Plot area object
  QWidget* kedResultsPlotArea = new QWidget();
  kedResultsPlotArea->setObjectName("kedResultsPlotArea");
  kedResultsPlotArea->setStyleSheet(
    "#kedResultsPlotArea { border: 1px solid #006b75; border-radius: 8px;}");

  //Widget area object
  QWidget* kedResultsWidgetArea = new QWidget();
  kedResultsWidgetArea->setObjectName("kedResultsWidgetArea");
  kedResultsWidgetArea->setStyleSheet(
    "#kedResultsWidgetArea { border: 1px solid #006b75; border-radius: 8px; background-color: #f8f9fa}");

  //Vertical layout for the plots and buttons areas
  QVBoxLayout* KEDResultsWidgetsVLayout = new QVBoxLayout();

  // Vertical layout inside the bordered plot area
  QVBoxLayout* KEDResultsPlotsVLayout = new QVBoxLayout(kedResultsPlotArea);

  // Vertical layout inside the bordered widget/button area
  QVBoxLayout* KEDResultsButtonsVLayout = new QVBoxLayout(kedResultsWidgetArea);

  //Horizontal layout for the title.
  QHBoxLayout* KEDResultsTitleHLayout = new QHBoxLayout();
  QLabel* KEDResultsTitleLabel = new QLabel;
  KEDResultsTitleLabel->setText("UMAREKAWARI (Mari) v1.0");
  KEDResultsTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 15px;");
  KEDResultsTitleHLayout->addWidget(KEDResultsTitleLabel);
  KEDResultsTitleHLayout->setAlignment(KEDResultsTitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subtitle.
  QHBoxLayout* KEDResultsSubtitleHLayout = new QHBoxLayout();
  QLabel* KEDResultsSubtitleLabel = new QLabel;
  KEDResultsSubtitleLabel->setText("Hybrid K-Edge Densitometry Software");
  KEDResultsSubtitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  KEDResultsSubtitleHLayout->addWidget(KEDResultsSubtitleLabel);
  KEDResultsSubtitleHLayout->setAlignment(KEDResultsSubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subsubtitle.
  QHBoxLayout* KEDResultsSubsubtitleHLayout = new QHBoxLayout();
  QLabel* KEDResultsSubsubtitleLabel = new QLabel;
  KEDResultsSubsubtitleLabel->setText("KED Analysis Results");
  KEDResultsSubsubtitleLabel->setStyleSheet("font-weight: bold; font-size: 13px;");
  KEDResultsSubsubtitleHLayout->addWidget(KEDResultsSubsubtitleLabel);
  KEDResultsSubsubtitleHLayout->setAlignment(KEDResultsSubsubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for results plot.
  QHBoxLayout* KEDResultsPlotHLayout = new QHBoxLayout();
  m_KEDResultsPlot = new QCustomPlot(this);
  QFont labelFontX = m_KEDResultsPlot->xAxis->labelFont();
  labelFontX.setPointSize(11);
  QFont labelFontY = m_KEDResultsPlot->yAxis->labelFont();
  labelFontY.setPointSize(11);
  m_KEDResultsPlot->yAxis->setLabelFont(labelFontY);
  m_KEDResultsPlot->xAxis->setTickLabels(false);
  m_KEDResultsPlot->xAxis->setLabel("");
  m_KEDResultsPlot->yAxis->setLabel("Counts");
  m_KEDResultsPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  KEDResultsPlotHLayout->addWidget(m_KEDResultsPlot);

  //Horizontal layout for residuals plot.
  QHBoxLayout* KEDResidualsPlotHLayout = new QHBoxLayout();
  m_KEDResidualsPlot = new QCustomPlot(this);
  m_KEDResidualsPlot->xAxis->setLabelFont(labelFontX);
  m_KEDResidualsPlot->yAxis->setLabelFont(labelFontY);
  m_KEDResidualsPlot->xAxis->setLabel("Energy (keV)");
  m_KEDResidualsPlot->yAxis->setLabel("Residual");
  m_KEDResidualsPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  KEDResidualsPlotHLayout->addWidget(m_KEDResidualsPlot);

  //Horizontal layout for Reset/lin/log plot button
  QHBoxLayout* kedResultsRescaleHLayout = new QHBoxLayout();
  CancelButton* kedResultsRescaleButton = new CancelButton();//using cancel button color scheme
  kedResultsRescaleButton->setText("Reset Plot");
  kedResultsRescaleButton->setFixedWidth(100);
  QButtonGroup* kedResultsLinLogGroup = new QButtonGroup(this);
  m_KEDResultsLogButton = new QRadioButton("Log");
  m_KEDResultsLinButton = new QRadioButton("Lin");
  kedResultsLinLogGroup->addButton(m_KEDResultsLogButton);
  kedResultsLinLogGroup->addButton(m_KEDResultsLinButton);
  //add buttons to their H layout
  kedResultsRescaleHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  kedResultsRescaleHLayout->addWidget(kedResultsRescaleButton);
  kedResultsRescaleHLayout->addItem(new QSpacerItem(150, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsRescaleHLayout->addWidget(m_KEDResultsLogButton);
  kedResultsRescaleHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsRescaleHLayout->addWidget(m_KEDResultsLinButton);
  kedResultsRescaleHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  m_KEDResultsLogButton->setChecked(false);
  m_KEDResultsLinButton->setChecked(true);
  //Connect ked log/lin buttons to slots
  connect(kedResultsRescaleButton, &QPushButton::clicked, this, &MainWindow::on_KED_results_reset_button_clicked);
  connect(m_KEDResultsLogButton, &QRadioButton::toggled, this, &MainWindow::on_KED_results_log_button_toggled);
  connect(m_KEDResultsLinButton, &QRadioButton::toggled, this, &MainWindow::on_KED_results_lin_button_toggled);

  //Horizontal layout for check boxes.
  QHBoxLayout* kedResultsFitHLayout = new QHBoxLayout();
  m_KEDResultsFitCheckBox = new QCheckBox("Total Fit");
  m_KEDResultsContCheckBox = new QCheckBox("Step Continuum");
  m_KEDResultsFitCheckBox->setChecked(true);
  m_KEDResultsContCheckBox->setChecked(true);
  connect(m_KEDResultsFitCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_results_fit_checkBox_toggled);
  connect(m_KEDResultsContCheckBox, &QCheckBox::toggled, this, &MainWindow::on_KED_results_continuum_checkBox_toggled);
  m_KEDResultsLASCheckBox = new QCheckBox("Low Angle Scattering");
  m_KEDResultsBSCheckBox = new QCheckBox("Backscattering");
  m_KEDResultsLASCheckBox->setChecked(true);
  m_KEDResultsBSCheckBox->setChecked(true);
  //connect(m_KEDResultsLASCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Pu_xray_checkBox_toggled);
  //connect(m_KEDResultsBSCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_U_xray_checkBox_toggled);
  m_KEDResultsTailCheckBox = new QCheckBox("Tailing");
  m_KEDResultsCoincCheckBox = new QCheckBox("Coincidence Summing");
  m_KEDResultsTailCheckBox->setChecked(true);
  m_KEDResultsCoincCheckBox->setChecked(true);
  //connect(m_KEDResultsTailCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Pu_xray_checkBox_toggled);
  //connect(m_KEDResultsCoincCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_U_xray_checkBox_toggled);
  //add check boxes to their H layout
  kedResultsFitHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsFitCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsContCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsLASCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsBSCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsTailCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  kedResultsFitHLayout->addWidget(m_KEDResultsCoincCheckBox);
  kedResultsFitHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));

  // Make plot areas align
  auto* marginGroup = new QCPMarginGroup(m_KEDResultsPlot);
  m_KEDResultsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);
  m_KEDResidualsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);

  // Sync top/bottom secondary axes too
  connect(m_KEDResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResultsPlot->xAxis2, SLOT(setRange(QCPRange)));
  connect(m_KEDResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResidualsPlot->xAxis2, SLOT(setRange(QCPRange)));

  // Sync main and residual x ranges
  connect(m_KEDResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResidualsPlot->xAxis, SLOT(setRange(QCPRange)));
  connect(m_KEDResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResultsPlot->xAxis, SLOT(setRange(QCPRange)));

  // Replot the other widget when one range changes
  connect(m_KEDResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResidualsPlot, SLOT(replot()));

  connect(m_KEDResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_KEDResultsPlot, SLOT(replot()));

  m_KEDResultsPlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  m_KEDResidualsPlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  //Add the plot layouts inside the bordered plot-area widget
  KEDResultsPlotsVLayout->addLayout(KEDResultsPlotHLayout, 3);
  KEDResultsPlotsVLayout->addLayout(KEDResidualsPlotHLayout, 1);

  //Add the button widgets layouts to button V layout to layout
  KEDResultsButtonsVLayout->addLayout(kedResultsRescaleHLayout);
  KEDResultsButtonsVLayout->addLayout(kedResultsFitHLayout);

  //Add the bordered widgets to the outer horizontal layout
  KEDResultsWidgetsVLayout->addWidget(kedResultsWidgetArea, 1);
  KEDResultsWidgetsVLayout->addWidget(kedResultsPlotArea, 5);
  
  //Add the titles and widget area layouts to the main V layout
  KEDResultsVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));
  KEDResultsVLayout->addLayout(KEDResultsTitleHLayout);
  KEDResultsVLayout->addLayout(KEDResultsSubtitleHLayout);
  KEDResultsVLayout->addLayout(KEDResultsSubsubtitleHLayout);
  KEDResultsVLayout->addItem(new QSpacerItem(1, 30, QSizePolicy::Fixed, QSizePolicy::Minimum));
  KEDResultsVLayout->addLayout(KEDResultsWidgetsVLayout);
  KEDResultsVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));

  return KEDResultsPlotPage;
}

QWidget* MainWindow::layout_KED_results_ceres_tab()
{
  QWidget* KEDResultsCeresPage = new QWidget(m_mainTabWidget);

  //Vertical layout will hold all the horizontal layouts
  QVBoxLayout* KEDFitDetailsVLayout = new QVBoxLayout(KEDResultsCeresPage);

  //Horizontal layout for the title.
  QHBoxLayout* KEDFitDetailsTitleHLayout = new QHBoxLayout();
  QLabel* KEDFitDetailsTitleLabel = new QLabel;
  KEDFitDetailsTitleLabel->setText("UMAREKAWARI (Mari) v1.0");
  KEDFitDetailsTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 15px;");
  KEDFitDetailsTitleHLayout->addWidget(KEDFitDetailsTitleLabel);
  KEDFitDetailsTitleHLayout->setAlignment(KEDFitDetailsTitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subtitle.
  QHBoxLayout* KEDFitDetailsSubtitleHLayout = new QHBoxLayout();
  QLabel* KEDFitDetailsSubtitleLabel = new QLabel;
  KEDFitDetailsSubtitleLabel->setText("Hybrid K-Edge Densitometry Software");
  KEDFitDetailsSubtitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  KEDFitDetailsSubtitleHLayout->addWidget(KEDFitDetailsSubtitleLabel);
  KEDFitDetailsSubtitleHLayout->setAlignment(KEDFitDetailsSubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subsubtitle.
  QHBoxLayout* KEDFitDetailsSubsubtitleHLayout = new QHBoxLayout();
  QLabel* KEDFitDetailsSubsubtitleLabel = new QLabel;
  KEDFitDetailsSubsubtitleLabel->setText("Linear Solver Performance and Fit Details");
  KEDFitDetailsSubsubtitleLabel->setStyleSheet("font-weight: bold; font-size: 13px;");
  KEDFitDetailsSubsubtitleHLayout->addWidget(KEDFitDetailsSubsubtitleLabel);
  KEDFitDetailsSubsubtitleHLayout->setAlignment(KEDFitDetailsSubsubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for Ceres diagnostics group of widgets
  QHBoxLayout* ceresKEDDiagnosticsHLayout = new QHBoxLayout();
  m_ceresKEDDiagnostics = new CeresDiagnosticsWidget;
  ceresKEDDiagnosticsHLayout->addItem(new QSpacerItem(75, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  ceresKEDDiagnosticsHLayout->addWidget(m_ceresKEDDiagnostics);
  ceresKEDDiagnosticsHLayout->addItem(new QSpacerItem(75 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Add the H layouts to the V layout
  KEDFitDetailsVLayout->addLayout(KEDFitDetailsTitleHLayout);
  KEDFitDetailsVLayout->addLayout(KEDFitDetailsSubtitleHLayout);
  KEDFitDetailsVLayout->addLayout(KEDFitDetailsSubsubtitleHLayout);
  KEDFitDetailsVLayout->addItem(new QSpacerItem(1, 30, QSizePolicy::Fixed, QSizePolicy::Minimum));
  KEDFitDetailsVLayout->addLayout(ceresKEDDiagnosticsHLayout);
  KEDFitDetailsVLayout->addStretch(1);

  return KEDResultsCeresPage;
}

QWidget* MainWindow::layout_XRF_results_tab()
{
  QWidget* xrfResultsPage = new QWidget();
  QVBoxLayout* xrfResultsPageVLayout = new QVBoxLayout(xrfResultsPage);
  QTabWidget* xrfResultsTabWidget = new QTabWidget();
  xrfResultsTabWidget->addTab(layout_XRF_results_plot_tab(), "Plot");
  xrfResultsTabWidget->addTab(layout_XRF_results_ceres_tab(), "Solver");
  xrfResultsPageVLayout->addWidget(xrfResultsTabWidget);
  
  return xrfResultsPage;
}

QWidget* MainWindow::layout_XRF_results_plot_tab()
{
  QWidget* XRFResultsPlotPage = new QWidget(m_mainTabWidget);

  /*
           XRFResultsWidgetsHLayout
           |--xrfResultsPlotArea
           |   |--XRFResultsPlotsVLayout
           |       |--XRFResultsPlotHLayout
           |       |   |--m_XRFResultsPlot
           |       |--XRFResidualsPlotHLayout
           |           |--m_XRFResidualsPlot
           |--xrfResultsWidgetArea
              |--XRFResultsButtonsVLayout
  */

  //Main vertical layout will hold all the horizontal layouts
  QVBoxLayout* XRFResultsVLayout = new QVBoxLayout(XRFResultsPlotPage);

  //Plot area object
  QWidget* xrfResultsPlotArea = new QWidget();
  xrfResultsPlotArea->setObjectName("xrfResultsPlotArea");
  xrfResultsPlotArea->setStyleSheet(
    "#xrfResultsPlotArea { border: 1px solid #006b75; border-radius: 8px;}");

  //Widget area object
  QWidget* xrfResultsWidgetArea = new QWidget();
  xrfResultsWidgetArea->setObjectName("xrfResultsWidgetArea");
  xrfResultsWidgetArea->setStyleSheet(
    "#xrfResultsWidgetArea { border: 1px solid #006b75; border-radius: 8px; background-color: #f8f9fa}");

  //Vertical layout for the plots and buttons areas
  QVBoxLayout* XRFResultsWidgetsVLayout = new QVBoxLayout();

  // Vertical layout inside the bordered plot area
  QVBoxLayout* XRFResultsPlotsVLayout = new QVBoxLayout(xrfResultsPlotArea);

  // Vertical layout inside the bordered widget/button area
  QVBoxLayout* XRFResultsButtonsVLayout = new QVBoxLayout(xrfResultsWidgetArea);

  //Horizontal layout for the title.
  QHBoxLayout* XRFResultsTitleHLayout = new QHBoxLayout();
  QLabel* XRFResultsTitleLabel = new QLabel;
  XRFResultsTitleLabel->setText("UMAREKAWARI (Mari) v1.0");
  XRFResultsTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 15px;");
  XRFResultsTitleHLayout->addWidget(XRFResultsTitleLabel);
  XRFResultsTitleHLayout->setAlignment(XRFResultsTitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subtitle.
  QHBoxLayout* XRFResultsSubtitleHLayout = new QHBoxLayout();
  QLabel* XRFResultsSubtitleLabel = new QLabel;
  XRFResultsSubtitleLabel->setText("Hybrid K-Edge Densitometry Software");
  XRFResultsSubtitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  XRFResultsSubtitleHLayout->addWidget(XRFResultsSubtitleLabel);
  XRFResultsSubtitleHLayout->setAlignment(XRFResultsSubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subsubtitle.
  QHBoxLayout* XRFResultsSubsubtitleHLayout = new QHBoxLayout();
  QLabel* XRFResultsSubsubtitleLabel = new QLabel;
  XRFResultsSubsubtitleLabel->setText("XRF Analysis Results");
  XRFResultsSubsubtitleLabel->setStyleSheet("font-weight: bold; font-size: 13px;");
  XRFResultsSubsubtitleHLayout->addWidget(XRFResultsSubsubtitleLabel);
  XRFResultsSubsubtitleHLayout->setAlignment(XRFResultsSubsubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for results plot.
  QHBoxLayout* XRFResultsPlotHLayout = new QHBoxLayout();
  m_XRFResultsPlot = new QCustomPlot(this);
  QFont labelFontX = m_XRFResultsPlot->xAxis->labelFont();
  labelFontX.setPointSize(11);
  QFont labelFontY = m_XRFResultsPlot->yAxis->labelFont();
  labelFontY.setPointSize(11);
  m_XRFResultsPlot->yAxis->setLabelFont(labelFontY);
  m_XRFResultsPlot->xAxis->setTickLabels(false);
  m_XRFResultsPlot->xAxis->setLabel("");
  m_XRFResultsPlot->yAxis->setLabel("Counts");
  m_XRFResultsPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  XRFResultsPlotHLayout->addWidget(m_XRFResultsPlot);

  //Horizontal layout for residuals plot.
  QHBoxLayout* XRFResidualsPlotHLayout = new QHBoxLayout();
  m_XRFResidualsPlot = new QCustomPlot(this);
  m_XRFResidualsPlot->xAxis->setLabelFont(labelFontX);
  m_XRFResidualsPlot->yAxis->setLabelFont(labelFontY);
  m_XRFResidualsPlot->xAxis->setLabel("Energy (keV)");
  m_XRFResidualsPlot->yAxis->setLabel("Residual");
  m_XRFResidualsPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  XRFResidualsPlotHLayout->addWidget(m_XRFResidualsPlot);

  //Horizontal layout for Reset/lin/log plot button
  QHBoxLayout* xrfResultsRescaleHLayout = new QHBoxLayout();
  CancelButton* xrfResultsRescaleButton = new CancelButton();//using cancel button color scheme
  xrfResultsRescaleButton->setText("Reset Plot");
  xrfResultsRescaleButton->setFixedWidth(100);
  QButtonGroup* xrfResultsLinLogGroup = new QButtonGroup(this);
  m_XRFResultsLogButton = new QRadioButton("Log");
  m_XRFResultsLinButton = new QRadioButton("Lin");
  xrfResultsLinLogGroup->addButton(m_XRFResultsLogButton);
  xrfResultsLinLogGroup->addButton(m_XRFResultsLinButton);
  //add buttons to their H layout
  xrfResultsRescaleHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  xrfResultsRescaleHLayout->addWidget(xrfResultsRescaleButton);
  xrfResultsRescaleHLayout->addItem(new QSpacerItem(150, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsRescaleHLayout->addWidget(m_XRFResultsLogButton);
  xrfResultsRescaleHLayout->addItem(new QSpacerItem(50, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsRescaleHLayout->addWidget(m_XRFResultsLinButton);
  xrfResultsRescaleHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  m_XRFResultsLogButton->setChecked(false);
  m_XRFResultsLinButton->setChecked(true);
  //Connect xrf log/lin buttons to slots
  connect(xrfResultsRescaleButton, &QPushButton::clicked, this, &MainWindow::on_XRF_results_reset_button_clicked);
  connect(m_XRFResultsLogButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_results_log_button_toggled);
  connect(m_XRFResultsLinButton, &QRadioButton::toggled, this, &MainWindow::on_XRF_results_lin_button_toggled);

  //Horizontal layout for check boxes.
  QHBoxLayout* xrfResultsFitHLayout = new QHBoxLayout();
  m_XRFResultsFitCheckBox = new QCheckBox("Total Fit");
  m_XRFResultsContCheckBox = new QCheckBox("Step Continuum");
  m_XRFResultsFitCheckBox->setChecked(true);
  m_XRFResultsContCheckBox->setChecked(true);
  connect(m_XRFResultsFitCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_results_fit_checkBox_toggled);
  connect(m_XRFResultsContCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_results_continuum_checkBox_toggled);
  m_XRFResultsLASCheckBox = new QCheckBox("Low Angle Scattering");
  m_XRFResultsBSCheckBox = new QCheckBox("Backscattering");
  m_XRFResultsLASCheckBox->setChecked(true);
  m_XRFResultsBSCheckBox->setChecked(true);
  //connect(m_XRFResultsLASCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Pu_xray_checkBox_toggled);
  //connect(m_XRFResultsBSCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_U_xray_checkBox_toggled);
  m_XRFResultsTailCheckBox = new QCheckBox("Tailing");
  m_XRFResultsCoincCheckBox = new QCheckBox("Coincidence Summing");
  m_XRFResultsTailCheckBox->setChecked(true);
  m_XRFResultsCoincCheckBox->setChecked(true);
  //connect(m_XRFResultsTailCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_Pu_xray_checkBox_toggled);
  //connect(m_XRFResultsCoincCheckBox, &QCheckBox::toggled, this, &MainWindow::on_XRF_U_xray_checkBox_toggled);
  //add check boxes to their H layout
  xrfResultsFitHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsFitCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsContCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsLASCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsBSCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsTailCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(30, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  xrfResultsFitHLayout->addWidget(m_XRFResultsCoincCheckBox);
  xrfResultsFitHLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));

  // Make plot areas align
  auto* marginGroup = new QCPMarginGroup(m_XRFResultsPlot);
  m_XRFResultsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);
  m_XRFResidualsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);

  // Sync top/bottom secondary axes too
  connect(m_XRFResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResultsPlot->xAxis2, SLOT(setRange(QCPRange)));
  connect(m_XRFResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResidualsPlot->xAxis2, SLOT(setRange(QCPRange)));

  // Sync main and residual x ranges
  connect(m_XRFResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResidualsPlot->xAxis, SLOT(setRange(QCPRange)));
  connect(m_XRFResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResultsPlot->xAxis, SLOT(setRange(QCPRange)));

  // Replot the other widget when one range changes
  connect(m_XRFResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResidualsPlot, SLOT(replot()));

  connect(m_XRFResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
          m_XRFResultsPlot, SLOT(replot()));

  m_XRFResultsPlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  m_XRFResidualsPlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  //Add the plot layouts inside the bordered plot-area widget
  XRFResultsPlotsVLayout->addLayout(XRFResultsPlotHLayout, 3);
  XRFResultsPlotsVLayout->addLayout(XRFResidualsPlotHLayout, 1);

  //Add the button widgets layouts to button V layout to layout
  XRFResultsButtonsVLayout->addLayout(xrfResultsRescaleHLayout);
  XRFResultsButtonsVLayout->addLayout(xrfResultsFitHLayout);

  //Add the bordered widgets to the outer horizontal layout
  XRFResultsWidgetsVLayout->addWidget(xrfResultsWidgetArea, 1);
  XRFResultsWidgetsVLayout->addWidget(xrfResultsPlotArea, 5);
  
  //Add the titles and widget area layouts to the main V layout
  XRFResultsVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));
  XRFResultsVLayout->addLayout(XRFResultsTitleHLayout);
  XRFResultsVLayout->addLayout(XRFResultsSubtitleHLayout);
  XRFResultsVLayout->addLayout(XRFResultsSubsubtitleHLayout);
  XRFResultsVLayout->addItem(new QSpacerItem(1, 30, QSizePolicy::Fixed, QSizePolicy::Minimum));
  XRFResultsVLayout->addLayout(XRFResultsWidgetsVLayout);
  XRFResultsVLayout->addItem(new QSpacerItem(1, 10, QSizePolicy::Fixed, QSizePolicy::Minimum));

  return XRFResultsPlotPage;
}

QWidget* MainWindow::layout_XRF_results_ceres_tab()
{
  QWidget* XRFResultsCeresPage = new QWidget(m_mainTabWidget);

  //Vertical layout will hold all the horizontal layouts
  QVBoxLayout* XRFFitDetailsVLayout = new QVBoxLayout(XRFResultsCeresPage);

  //Horizontal layout for the title.
  QHBoxLayout* XRFFitDetailsTitleHLayout = new QHBoxLayout();
  QLabel* XRFFitDetailsTitleLabel = new QLabel;
  XRFFitDetailsTitleLabel->setText("UMAREKAWARI (Mari) v1.0");
  XRFFitDetailsTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 15px;");
  XRFFitDetailsTitleHLayout->addWidget(XRFFitDetailsTitleLabel);
  XRFFitDetailsTitleHLayout->setAlignment(XRFFitDetailsTitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subtitle.
  QHBoxLayout* XRFFitDetailsSubtitleHLayout = new QHBoxLayout();
  QLabel* XRFFitDetailsSubtitleLabel = new QLabel;
  XRFFitDetailsSubtitleLabel->setText("Hybrid K-Edge Densitometry Software");
  XRFFitDetailsSubtitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  XRFFitDetailsSubtitleHLayout->addWidget(XRFFitDetailsSubtitleLabel);
  XRFFitDetailsSubtitleHLayout->setAlignment(XRFFitDetailsSubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for the subsubtitle.
  QHBoxLayout* XRFFitDetailsSubsubtitleHLayout = new QHBoxLayout();
  QLabel* XRFFitDetailsSubsubtitleLabel = new QLabel;
  XRFFitDetailsSubsubtitleLabel->setText("Linear Solver Performance and Fit Details");
  XRFFitDetailsSubsubtitleLabel->setStyleSheet("font-weight: bold; font-size: 13px;");
  XRFFitDetailsSubsubtitleHLayout->addWidget(XRFFitDetailsSubsubtitleLabel);
  XRFFitDetailsSubsubtitleHLayout->setAlignment(XRFFitDetailsSubsubtitleLabel, Qt::AlignCenter);

  //Horizontal layout for Ceres diagnostics group of widgets
  QHBoxLayout* ceresXRFDiagnosticsHLayout = new QHBoxLayout();
  m_ceresXRFDiagnostics = new CeresDiagnosticsWidget;
  ceresXRFDiagnosticsHLayout->addItem(new QSpacerItem(75, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  ceresXRFDiagnosticsHLayout->addWidget(m_ceresXRFDiagnostics);
  ceresXRFDiagnosticsHLayout->addItem(new QSpacerItem(75 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Add the H layouts to the V layout
  XRFFitDetailsVLayout->addLayout(XRFFitDetailsTitleHLayout);
  XRFFitDetailsVLayout->addLayout(XRFFitDetailsSubtitleHLayout);
  XRFFitDetailsVLayout->addLayout(XRFFitDetailsSubsubtitleHLayout);
  XRFFitDetailsVLayout->addItem(new QSpacerItem(1, 30, QSizePolicy::Fixed, QSizePolicy::Minimum));
  XRFFitDetailsVLayout->addLayout(ceresXRFDiagnosticsHLayout);
  XRFFitDetailsVLayout->addStretch(1);

  return XRFResultsCeresPage;
}

QWidget* MainWindow::layout_fwhm_cal_results_tab()
{
  QWidget* fwhmCalResultsPage = new QWidget();

  //Vertical layout will hold all the horizontal layouts
  QVBoxLayout* fwhmCalVLayout = new QVBoxLayout(fwhmCalResultsPage);

  //Horizontal layout for ROI plots 1&2
  QHBoxLayout* fwhmROI12PlotHLayout = new QHBoxLayout();
  m_FWHMROI1 = new ResultsResidualsWidget();
  m_FWHMROI2 = new ResultsResidualsWidget();

  fwhmROI12PlotHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  fwhmROI12PlotHLayout->addWidget(m_FWHMROI1);
  fwhmROI12PlotHLayout->addWidget(m_FWHMROI2);
  fwhmROI12PlotHLayout->addItem(new QSpacerItem(25 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Horizontal layout for ROI plots 3&4
  QHBoxLayout* fwhmROI34PlotHLayout = new QHBoxLayout();
  m_FWHMROI3 = new ResultsResidualsWidget();
  m_FWHMROI4 = new ResultsResidualsWidget();
  
  fwhmROI34PlotHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  fwhmROI34PlotHLayout->addWidget(m_FWHMROI3);
  fwhmROI34PlotHLayout->addWidget(m_FWHMROI4);
  fwhmROI34PlotHLayout->addItem(new QSpacerItem(25 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

  //Widget area object
  QWidget* acceptFWHMCalWidgetArea = new QWidget();
  acceptFWHMCalWidgetArea->setObjectName("acceptFWHMCalWidgetArea");
  acceptFWHMCalWidgetArea->setStyleSheet(
    "#acceptFWHMCalWidgetArea { border: 1px solid #006b75; border-radius: 8px; background-color: #f8f9fa}");

  // Vertical layout inside the bordered widget/button area
  QVBoxLayout* acceptFWHMCalVLayout = new QVBoxLayout(acceptFWHMCalWidgetArea);

  //Horizontal layout for FWHM cal eqn title 
  QHBoxLayout* FWHMCalEqnTitleHLayout = new QHBoxLayout();
  QLabel* FWHMEqnTitleLabel = new QLabel;
  FWHMEqnTitleLabel->setText("Save FWHM Calibration");
  FWHMEqnTitleLabel->setStyleSheet("color: #005975; font-weight: bold; font-size: 13px;");
  FWHMCalEqnTitleHLayout->addItem(new QSpacerItem(5, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  FWHMCalEqnTitleHLayout->addWidget(FWHMEqnTitleLabel);
  FWHMCalEqnTitleHLayout->addItem(new QSpacerItem(5, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  
  //Horizontal layout for FWHM cal eqn 
  QHBoxLayout* FWHMCalEqnHLayout = new QHBoxLayout();
  QLabel* FWHMCalEqn = new QLabel;
  FWHMCalEqn->setText("FWHM<sup>2</sup> = a + b*E");
  FWHMCalEqn->setStyleSheet("color: #005975; font-size: 13px;");
  FWHMCalEqnHLayout->addItem(new QSpacerItem(5, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));
  FWHMCalEqnHLayout->addWidget(FWHMCalEqn);
  FWHMCalEqnHLayout->addItem(new QSpacerItem(5, 1, QSizePolicy::Expanding, QSizePolicy::Minimum));

  //Horizontal layout for FWHM cal value boxes 
  QHBoxLayout* FWHMCalBoxesHLayout = new QHBoxLayout();
  QLabel* calALabel = new QLabel;
  calALabel->setText("a:");
  m_calAField = new NonUpdatableLabel;
  QLabel* calBLabel = new QLabel;
  calBLabel->setText("b:");
  m_calBField = new NonUpdatableLabel;
  FWHMCalBoxesHLayout->addWidget(calALabel);
  FWHMCalBoxesHLayout->addWidget(m_calAField);
  FWHMCalBoxesHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMCalBoxesHLayout->addWidget(calBLabel);
  FWHMCalBoxesHLayout->addWidget(m_calBField);

  //Horizontal layout for combo box
  QHBoxLayout* FWHMComboBoxHLayout = new QHBoxLayout();
  m_FWHMComboBox =  new QComboBox();
  m_FWHMComboBox->setStyleSheet("border-top: 2px solid gray;"
                                 "border-left: 2px solid gray;"
                                 "border-bottom: 1px solid lightgray;"
                                 "border-right: 1px solid lightgray;"
                                 "background-color: white;");
  //Fill out the combo box with the parameter set names from the database
  for(int i=0; i<KFileManager::getInstance().m_listofParamSets.size(); i++)
  {
    //don't allow user to edit EXAMPLE parameter set
    if(KFileManager::getInstance().m_listofParamSets.at(i) != "EXAMPLE")
    {
      m_FWHMComboBox->addItem(QString::fromStdString(KFileManager::getInstance().m_listofParamSets.at(i)));
    }
  }
  FWHMComboBoxHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  FWHMComboBoxHLayout->addWidget(m_FWHMComboBox);
  FWHMComboBoxHLayout->addItem(new QSpacerItem(20, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  
  //Horizontal layout for accpet FWHM cal button 
  QHBoxLayout* FWHMCalAcceptHLayout = new QHBoxLayout();
  CancelButton* acceptFWHMCalButton = new CancelButton();//using cancel button color scheme
  acceptFWHMCalButton->setText("Save");
  acceptFWHMCalButton->setFixedWidth(80);
  FWHMCalAcceptHLayout->addWidget(acceptFWHMCalButton);

  //Add accept widget H layouts to V layout
  acceptFWHMCalVLayout->addLayout(FWHMCalEqnTitleHLayout);
  acceptFWHMCalVLayout->addLayout(FWHMCalEqnHLayout);
  acceptFWHMCalVLayout->addItem(new QSpacerItem(1, 5, QSizePolicy::Minimum, QSizePolicy::Expanding));
  acceptFWHMCalVLayout->addLayout(FWHMCalBoxesHLayout);
  acceptFWHMCalVLayout->addItem(new QSpacerItem(1, 5, QSizePolicy::Minimum, QSizePolicy::Expanding));
  acceptFWHMCalVLayout->addLayout(FWHMComboBoxHLayout);
  acceptFWHMCalVLayout->addItem(new QSpacerItem(1, 5, QSizePolicy::Minimum, QSizePolicy::Expanding));
  acceptFWHMCalVLayout->addLayout(FWHMCalAcceptHLayout);

  //Horizontal layout for final FWHM plot & button area
  QHBoxLayout* fwhmCalPlotHLayout = new QHBoxLayout();
  m_FWHMModelPlot = new QCustomPlot(this);
  //m_FWHMModelPlot->yAxis->setLabelFont(labelFontY);
  m_FWHMModelPlot->xAxis->setTickLabels(false);
  m_FWHMModelPlot->xAxis->setLabel("Energy (keV)");
  m_FWHMModelPlot->yAxis->setLabel("FWHM (keV)");
  m_FWHMModelPlot->setInteractions(QCP::iSelectItems | QCP::iRangeDrag | QCP::iRangeZoom);
  //
  fwhmCalPlotHLayout->addItem(new QSpacerItem(25, 1, QSizePolicy::Fixed, QSizePolicy::Minimum));
  fwhmCalPlotHLayout->addWidget(m_FWHMModelPlot, 3);
  fwhmCalPlotHLayout->addWidget(acceptFWHMCalWidgetArea, 1);
  fwhmCalPlotHLayout->addItem(new QSpacerItem(25 , 1, QSizePolicy::Fixed, QSizePolicy::Minimum));

//  // Make plot areas align
//  auto* marginGroup = new QCPMarginGroup(m_fwhmROI1ResultsPlot);
//  m_fwhmROI1ResultsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);
//  m_fwhmROI1ResidualsPlot->axisRect()->setMarginGroup(QCP::msLeft | QCP::msRight, marginGroup);
//
//  // Sync top/bottom secondary axes too
//  connect(m_fwhmROI1ResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResultsPlot->xAxis2, SLOT(setRange(QCPRange)));
//  connect(m_fwhmROI1ResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResidualsPlot->xAxis2, SLOT(setRange(QCPRange)));
//
//  // Sync main and residual x ranges
//  connect(m_fwhmROI1ResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResidualsPlot->xAxis, SLOT(setRange(QCPRange)));
//  connect(m_fwhmROI1ResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResultsPlot->xAxis, SLOT(setRange(QCPRange)));
//
//  // Replot the other widget when one range changes
//  connect(m_fwhmROI1ResultsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResidualsPlot, SLOT(replot()));
//
//  connect(m_fwhmROI1ResidualsPlot->xAxis, SIGNAL(rangeChanged(QCPRange)),
//          m_fwhmROI1ResultsPlot, SLOT(replot()));

  //Add the H layouts to the V layout
  fwhmCalVLayout->addLayout(fwhmROI12PlotHLayout, 1);
  fwhmCalVLayout->addLayout(fwhmROI34PlotHLayout, 1);
  fwhmCalVLayout->addLayout(fwhmCalPlotHLayout, 1);

  return fwhmCalResultsPage;
}

QWidget* MainWindow::layout_rel_eff_results_tab()
{
  QWidget* relEffResultsPage = new QWidget();

  return relEffResultsPage;
}


QWidget* MainWindow::layout_compare_tab()
{
  QWidget* comparePage = new QWidget();
  QVBoxLayout* layout2 = new QVBoxLayout(comparePage);
  QLabel* label2 = new QLabel("Content for comparison tab", comparePage);
  layout2->addWidget(label2);
  return comparePage;
}

void MainWindow::create_actions() 
{
  //---------- File Options --------------------------------------------------//
  openAct = new QAction(tr("&Open Spectrum"), this);
  openAct->setShortcut(QKeySequence::Open);
  openAct->setStatusTip(tr("Open an existing file"));
  connect(openAct, &QAction::triggered, this, &MainWindow::open_file);

  clearSessionAct = new QAction(tr("&Clear Session"), this);
  clearSessionAct->setStatusTip(tr("Clear the Session"));
  connect(clearSessionAct, &QAction::triggered, this, &MainWindow::clear_session);

  quitAct = new QAction(tr("&Quit"), this);
  quitAct->setShortcut(tr("Ctrl+Q"));
  quitAct->setStatusTip(tr("quit the app"));
  connect(quitAct, &QAction::triggered, this, &MainWindow::quit_app);

  //---------- View Options --------------------------------------------------//
  hideKEDAct = new QAction(tr("&Hide/Show KED Window"), this);
  hideKEDAct->setShortcut(tr("Ctrl+K"));
  hideKEDAct->setStatusTip(tr("Hide KED Window"));
  connect(hideKEDAct, &QAction::triggered, this, &MainWindow::hide_KED_window);

  hideXRFAct = new QAction(tr("&Hide/Show XRF Window"), this);
  hideXRFAct->setShortcut(tr("Ctrl+F"));
  hideXRFAct->setStatusTip(tr("Hide XRF Window"));
  connect(hideXRFAct, &QAction::triggered, this, &MainWindow::hide_XRF_window);

  //---------- Analyze Options -----------------------------------------------//
  analyzeAct = new QAction(tr("&HKED Analysis"), this);
  analyzeAct->setStatusTip(tr("Perform HKED Analysis"));
  connect(analyzeAct, &QAction::triggered, this, &MainWindow::analyze_HKED);

  loadAnaAct = new QAction(tr("&Load Prev. HKED Analysis"), this);
  loadAnaAct->setStatusTip(tr("Load Prev. HKED Analysis"));
  connect(loadAnaAct, &QAction::triggered, this, &MainWindow::load_prev_HKED_ana);

  saveAnaAct = new QAction(tr("&Save Current HKED Analysis"), this);
  saveAnaAct->setStatusTip(tr("Save Current HKED Analysis"));
  connect(saveAnaAct, &QAction::triggered, this, &MainWindow::save_current_HKED_ana);

  enrichAct = new QAction(tr("&U Enrichment Analysis"), this);
  enrichAct->setStatusTip(tr("Perform U Enrichment Analysis"));
  connect(enrichAct, &QAction::triggered, this, &MainWindow::analyze_enrich);

  //---------- Parameter Options ---------------------------------------------//
  newParamAct = new QAction(tr("&New"), this);
  newParamAct->setStatusTip(tr("New Parameter Set"));
  connect(newParamAct, &QAction::triggered, this, &MainWindow::new_parameter_set);

  editParamAct = new QAction(tr("&Edit"), this);
  editParamAct->setStatusTip(tr("Edit Parameter Set"));
  connect(editParamAct, &QAction::triggered, this, &MainWindow::edit_parameter_set);

  deleteParamAct = new QAction(tr("&Delete"), this);
  deleteParamAct->setStatusTip(tr("Delete Parameter Set"));
  connect(deleteParamAct, &QAction::triggered, this, &MainWindow::delete_parameter_set);

  //---------- Calibrate Options ---------------------------------------------//
  calSpectrumAct = new QAction(tr("&Calibrate Spectrum"), this);
  calSpectrumAct->setStatusTip(tr("Calibrate a spectrum"));
  connect(calSpectrumAct, &QAction::triggered, this, &MainWindow::calibrate_spectrum);

  calKEDAct = new QAction(tr("&Calibrate KED instrument"), this);
  calKEDAct->setStatusTip(tr("Calibrate the KED instrument"));
  connect(calKEDAct, &QAction::triggered, this, &MainWindow::calibrate_KED);

  calXRFAct = new QAction(tr("&Calibrate XRF instrument"), this);
  calXRFAct->setStatusTip(tr("Calibrate the XRF instrument"));
  connect(calXRFAct, &QAction::triggered, this, &MainWindow::calibrate_XRF);
  
  //---------- Help Options --------------------------------------------------//
  aboutHelpAct = new QAction(tr("&About Mari"), this);
  aboutHelpAct->setStatusTip(tr("About Mari"));
  connect(aboutHelpAct, &QAction::triggered, this, &MainWindow::about_mari_help);

  topicsHelpAct = new QAction(tr("&Topics Mari"), this);
  topicsHelpAct->setStatusTip(tr("Topics Mari"));
  connect(topicsHelpAct, &QAction::triggered, this, &MainWindow::topics_help);
}

void MainWindow::create_menus() 
{
  fileMenu = menuBar()->addMenu(tr("&File"));
  fileMenu->addAction(openAct);
  fileMenu->addAction(clearSessionAct);
  fileMenu->addAction(quitAct);

  viewMenu = menuBar()->addMenu(tr("&View"));
  viewMenu->addAction(hideKEDAct);
  viewMenu->addAction(hideXRFAct);

  analyzeMenu = menuBar()->addMenu(tr("&Analyze"));
  analyzeMenu->addAction(analyzeAct);
  analyzeMenu->addAction(loadAnaAct);
  analyzeMenu->addAction(saveAnaAct);
  analyzeMenu->addAction(enrichAct);

  paramMenu = menuBar()->addMenu(tr("&Parameter"));
  paramMenu->addAction(newParamAct);
  paramMenu->addAction(editParamAct);
  paramMenu->addAction(deleteParamAct);

  calibrateMenu = menuBar()->addMenu(tr("&Calibrate"));
  calibrateMenu->addAction(calSpectrumAct);
  calibrateMenu->addAction(calKEDAct);
  calibrateMenu->addAction(calXRFAct);

  helpMenu = menuBar()->addMenu(tr("&Help"));
  helpMenu->addAction(aboutHelpAct);
  helpMenu->addAction(topicsHelpAct);
}


void MainWindow::open_file() 
{
  KDevLogger::getInstance().logEvent("User selected File | Open Spectrum");
  LoadSpectrumDialog* dialog = new LoadSpectrumDialog(this);
  connect(dialog, &LoadSpectrumDialog::handle_graphing, this, &MainWindow::handle_graphing);
  connect(dialog, &LoadSpectrumDialog::update_state_fields, this, &MainWindow::handle_state_fields_update);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}

void MainWindow::clear_session() 
{
  KDevLogger::getInstance().logEvent("User selected File | Clear Session");
  
  //clear spectra from memory
  KFileManager::getInstance().m_KEDSampData.clear_data();
  KFileManager::getInstance().m_KEDBkgdData.clear_data();
  KFileManager::getInstance().m_KEDRefData.clear_data();
  KFileManager::getInstance().m_XRFSampData.clear_data();
  KFileManager::getInstance().m_XRFBkgdData.clear_data();
  KFileManager::getInstance().m_XRFRefData.clear_data();
  
  //reset main plots
  m_KEDPlot->clearGraphs();
  m_KEDPlot->xAxis->setRange(0.0, 5.0);
  m_KEDPlot->yAxis->setRange(0.0, 5.0);
  m_KEDPlot->replot();
  m_XRFPlot->clearGraphs();
  m_XRFPlot->xAxis->setRange(0.0, 5.0);
  m_XRFPlot->yAxis->setRange(0.0, 5.0);
  m_XRFPlot->replot();
  m_numKEDPlots = 0.;
  m_numXRFPlots = 0.;

  //reset the sliders
  m_KEDSampSliderPosition = 500;
  m_KEDBkgdSliderPosition = 500;
  m_KEDRefSliderPosition  = 500;
  m_XRFSampSliderPosition = 500;
  m_XRFBkgdSliderPosition = 500;
  m_XRFRefSliderPosition  = 500;

  //reset the spectrum info fields
  handle_state_fields_update();

  //reset plot visibility
  bool kedIsVisible = true;
  bool xrfIsVisible = true;

  //clear the results data
  m_KEDResults.clear_data();
  m_XRFResults.clear_data();

  //reset the results plots
  m_KEDResultsPlot->clearGraphs();
  m_KEDResultsPlot->xAxis->setRange(0.0, 5.0);
  m_KEDResultsPlot->yAxis->setRange(0.0, 5.0);
  m_KEDResultsPlot->replot();
  m_KEDResidualsPlot->clearGraphs();
  m_KEDResidualsPlot->xAxis->setRange(0.0, 5.0);
  m_KEDResidualsPlot->yAxis->setRange(0.0, 5.0);
  m_KEDResidualsPlot->replot();
  m_XRFResultsPlot->clearGraphs();
  m_XRFResultsPlot->xAxis->setRange(0.0, 5.0);
  m_XRFResultsPlot->yAxis->setRange(0.0, 5.0);
  m_XRFResultsPlot->replot();
  m_XRFResidualsPlot->clearGraphs();
  m_XRFResidualsPlot->xAxis->setRange(0.0, 5.0);
  m_XRFResidualsPlot->yAxis->setRange(0.0, 5.0);
  m_XRFResidualsPlot->replot();
}

void MainWindow::quit_app() 
{
  KDevLogger::getInstance().logEvent("User selected File | Quit");
  QApplication::quit();
}

void MainWindow::hide_KED_window()
{
  if(kedIsVisible) kedIsVisible = false;
  else kedIsVisible = true;
  if (m_specPgUpperWidget) 
  {
    m_specPgUpperWidget->setVisible(kedIsVisible);
  }
  else
  {
    QMessageBox::information(this,  tr("Information"), tr("OOPS! Something went wrong.")); 
  }
}

void MainWindow::hide_XRF_window()
{
  if(xrfIsVisible) xrfIsVisible = false;
  else xrfIsVisible = true;
  if (m_specPgLowerWidget) 
  {
    m_specPgLowerWidget->setVisible(xrfIsVisible);
  }
  else
  {
    QMessageBox::information(this,  tr("Information"), tr("OOPS! Something went wrong.")); 
  }
}

void MainWindow::analyze_HKED() 
{
  KDevLogger::getInstance().logEvent("User selected Analyze | HKED Analysis");
  AnalyzeDialog* dialog = new AnalyzeDialog(this);
  connect(dialog, &AnalyzeDialog::load_new_spectra, this, &MainWindow::handle_graphing);
  connect(dialog, &AnalyzeDialog::load_new_spectra, this, &MainWindow::handle_state_fields_update);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}


void MainWindow::load_prev_HKED_ana() 
{
  KDevLogger::getInstance().logEvent("User selected Analyze | Load Prev. HKED Analysis");
}

void MainWindow::save_current_HKED_ana() 
{
  KDevLogger::getInstance().logEvent("User selected File | Save Current HKED Analysis");
  //QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), QString(), tr("Text Files (*.txt);;All Files (*)"));
  //QPrinter printer(QPrinter::HighResolution);
  //QPrintDialog dialog(&printer, m_summaryTextEdit);
  //if (dialog.exec() != QDialog::Accepted)
  //    return;
  //m_summaryTextEdit->print(&printer);
}

void MainWindow::analyze_enrich() 
{
  KDevLogger::getInstance().logEvent("User selected Analyze | U Enrichment Analysis");
}

void MainWindow::new_parameter_set() 
{
  KDevLogger::getInstance().logEvent("User selected Parameter | New");
  NewParameterDialog* newDialog = new NewParameterDialog(0, this);
  newDialog->setAttribute(Qt::WA_DeleteOnClose);
  newDialog->exec(); // Show modally
}

void MainWindow::edit_parameter_set() 
{
  KDevLogger::getInstance().logEvent("User selected Parameter | Edit");
  EditParameterDialog* editDialog = new EditParameterDialog(this);
  connect(editDialog, &EditParameterDialog::open_parameter_set_for_editing,
          this, [editDialog, this]()
  {
    editDialog->hide(); // disappear immediately
    NewParameterDialog* newDialog = new NewParameterDialog(1, this);
    newDialog->setAttribute(Qt::WA_DeleteOnClose);
    newDialog->exec();
    editDialog->close();
  });
  editDialog->exec();
}

void MainWindow::delete_parameter_set() 
{
  KDevLogger::getInstance().logEvent("User selected Parameter | Delete");
  DeleteParameterDialog* deleteDialog = new DeleteParameterDialog(this);
  deleteDialog->setAttribute(Qt::WA_DeleteOnClose);
  deleteDialog->exec();
}

void MainWindow::calibrate_spectrum() 
{
  KDevLogger::getInstance().logEvent("User selected File | Calibrate Spectrum");
}

void MainWindow::calibrate_KED() 
{
  KDevLogger::getInstance().logEvent("User selected File | Calibrate KED");
  CalibrateKEDDialog* dialog = new CalibrateKEDDialog(this);
  connect(dialog, &CalibrateKEDDialog::load_new_spectra, this, &MainWindow::handle_graphing);
  connect(dialog, &CalibrateKEDDialog::load_new_spectra, this, &MainWindow::handle_state_fields_update);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}

void MainWindow::calibrate_XRF() 
{
  KDevLogger::getInstance().logEvent("User selected File | Calibrate XRF");
  CalibrateXRFDialog* dialog = new CalibrateXRFDialog(this);
  connect(dialog, &CalibrateXRFDialog::load_new_spectra, this, &MainWindow::handle_graphing);
  connect(dialog, &CalibrateXRFDialog::load_new_spectra, this, &MainWindow::handle_state_fields_update);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}

void MainWindow::about_mari_help() 
{
  KDevLogger::getInstance().logEvent("User selected Help | About Mari");
  AboutMariHelpDialog* dialog = new AboutMariHelpDialog(this);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}

void MainWindow::topics_help() 
{
  KDevLogger::getInstance().logEvent("User selected Help | Topics");
}

void MainWindow::handle_graphing()
{
  int kedStateNumber = KFileManager::getInstance().calc_KED_state_number();
  emit KED_widget_status(m_KEDSampComboBox->currentIndex(),
                         m_KEDBkgdComboBox->currentIndex(),
                         m_KEDRefComboBox->currentIndex(),
                         m_KEDSampCheckBox->isChecked(),
                         m_KEDBkgdCheckBox->isChecked(),
                         m_KEDRefCheckBox->isChecked());
  KKEDPlotManager::getInstance().setState(kedStateNumber);
  KKEDPlotManager::getInstance().applyState(m_KEDPlot, 
                                            m_KEDFitCheckBox->isChecked());

  int xrfStateNumber = KFileManager::getInstance().calc_XRF_state_number();
  emit XRF_widget_status(m_XRFSampComboBox->currentIndex(),
                         m_XRFBkgdComboBox->currentIndex(),
                         m_XRFRefComboBox->currentIndex(),
                         m_XRFSampCheckBox->isChecked(),
                         m_XRFBkgdCheckBox->isChecked(),
                         m_XRFRefCheckBox->isChecked());
  KXRFPlotManager::getInstance().setState(xrfStateNumber);
  KXRFPlotManager::getInstance().applyState(m_XRFPlot);
}

void MainWindow::handle_KED_graphing()
{
  int kedStateNumber = KFileManager::getInstance().calc_KED_state_number();
  emit KED_widget_status(m_KEDSampComboBox->currentIndex(),
                         m_KEDBkgdComboBox->currentIndex(),
                         m_KEDRefComboBox->currentIndex(),
                         m_KEDSampCheckBox->isChecked(),
                         m_KEDBkgdCheckBox->isChecked(),
                         m_KEDRefCheckBox->isChecked());
  KKEDPlotManager::getInstance().setState(kedStateNumber);
  KKEDPlotManager::getInstance().applyState(m_KEDPlot, 
                                            m_KEDFitCheckBox->isChecked());
}

void MainWindow::handle_XRF_graphing()
{
  int xrfStateNumber = KFileManager::getInstance().calc_XRF_state_number();
  emit XRF_widget_status(m_XRFSampComboBox->currentIndex(),
                         m_XRFBkgdComboBox->currentIndex(),
                         m_XRFRefComboBox->currentIndex(),
                         m_XRFSampCheckBox->isChecked(),
                         m_XRFBkgdCheckBox->isChecked(),
                         m_XRFRefCheckBox->isChecked());
  KXRFPlotManager::getInstance().setState(xrfStateNumber);
  KXRFPlotManager::getInstance().applyState(m_XRFPlot);
}

void MainWindow::handle_state_fields_update()
{
  update_state_fields(KFileManager::getInstance().m_KEDSampData,
                      m_KEDSampFilenameField, m_KEDSampChannelField,
                      m_KEDSampDateField, m_KEDSampLTField, m_KEDSampRTField);
  update_state_fields(KFileManager::getInstance().m_KEDBkgdData,
                      m_KEDBkgdFilenameField, m_KEDBkgdChannelField,
                      m_KEDBkgdDateField, m_KEDBkgdLTField, m_KEDBkgdRTField);
  update_state_fields(KFileManager::getInstance().m_KEDRefData,
                      m_KEDRefFilenameField, m_KEDRefChannelField,
                      m_KEDRefDateField, m_KEDRefLTField, m_KEDRefRTField);
  update_state_fields(KFileManager::getInstance().m_XRFSampData,
                      m_XRFSampFilenameField, m_XRFSampChannelField,
                      m_XRFSampDateField, m_XRFSampLTField, m_XRFSampRTField);
  update_state_fields(KFileManager::getInstance().m_XRFBkgdData,
                      m_XRFBkgdFilenameField, m_XRFBkgdChannelField,
                      m_XRFBkgdDateField, m_XRFBkgdLTField, m_XRFBkgdRTField);
  update_state_fields(KFileManager::getInstance().m_XRFRefData,
                      m_XRFRefFilenameField, m_XRFRefChannelField,
                      m_XRFRefDateField, m_XRFRefLTField, m_XRFRefRTField);
  update_widget_disabling();
}

void MainWindow::update_state_fields(const KSpectralData&     a_dataSet,
                                           NonUpdatableLabel* a_filenameField, 
                                           NonUpdatableLabel* a_channelField,
                                           NonUpdatableLabel* a_dateField, 
                                           NonUpdatableLabel* a_LTField, 
                                           NonUpdatableLabel* a_RTField)
{
  //Fill out filename field
  if (a_filenameField) 
  {
    if(a_dataSet.m_isLoaded==true)
    {
      a_filenameField->setText(QString::fromStdString(a_dataSet.m_filename));
    }
    else
    {
      a_filenameField->setText("");
    }
  }
  //Fill out channel number field
  if (a_channelField) 
  {
    if(a_dataSet.m_isLoaded==true)
    {
      a_channelField->setText(QString::number(a_dataSet.m_measurement->num_gamma_channels()));
    }
    else
    {
      a_channelField->setText("");
    }
  }
  //Fill out acqusition date time field
  if (a_dateField) 
  {
    if(a_dataSet.m_isLoaded==true)
    {
      std::chrono::time_point<std::chrono::system_clock,std::chrono::microseconds> chronoTime = 
      a_dataSet.m_measurement->start_time();
      std::string dateTime = std::format("{:%Y-%m-%d %H:%M}", chronoTime, chronoTime.time_since_epoch());
      a_dateField->setText(QString::fromStdString(dateTime));
    }
    else
    {
      a_dateField->setText("");
    }
  }
  //Fill out live time field
  if (a_LTField) 
  {
    if(a_dataSet.m_isLoaded==true)
    {
      a_LTField->setText(QString::number(a_dataSet.m_measurement->live_time()));
    }
    else
    {
      a_LTField->setText("");
    }
  }
  //Fill out real time field
  if (a_RTField) 
  {
    if(a_dataSet.m_isLoaded==true)
    {
      a_RTField->setText(QString::number(a_dataSet.m_measurement->real_time()));
    }
    else
    {
      a_RTField->setText("");
    }
  }
}

void MainWindow::update_widget_disabling()
{
  m_KEDSampComboBox->setDisabled(!KFileManager::getInstance().m_KEDSampData.m_isLoaded);
  m_KEDSampCheckBox->setDisabled(!KFileManager::getInstance().m_KEDSampData.m_isLoaded);
  m_KEDSampEcalButton->setDisabled(!KFileManager::getInstance().m_KEDSampData.m_isLoaded);
  m_KEDSampEcalButton->setChecked(KFileManager::getInstance().m_KEDSampData.m_isLoaded);

  m_KEDBkgdComboBox->setDisabled(!KFileManager::getInstance().m_KEDBkgdData.m_isLoaded);
  m_KEDBkgdCheckBox->setDisabled(!KFileManager::getInstance().m_KEDBkgdData.m_isLoaded);
  m_KEDBkgdEcalButton->setDisabled(!KFileManager::getInstance().m_KEDBkgdData.m_isLoaded);
  m_KEDBkgdEcalButton->setChecked(KFileManager::getInstance().m_KEDBkgdData.m_isLoaded);
  
  m_KEDRefComboBox->setDisabled(!KFileManager::getInstance().m_KEDRefData.m_isLoaded);
  m_KEDRefCheckBox->setDisabled(!KFileManager::getInstance().m_KEDRefData.m_isLoaded);
  m_KEDRefEcalButton->setDisabled(!KFileManager::getInstance().m_KEDRefData.m_isLoaded);
  m_KEDRefEcalButton->setChecked(KFileManager::getInstance().m_KEDRefData.m_isLoaded);
  
  m_XRFSampComboBox->setDisabled(!KFileManager::getInstance().m_XRFSampData.m_isLoaded);
  m_XRFSampCheckBox->setDisabled(!KFileManager::getInstance().m_XRFSampData.m_isLoaded);
  m_XRFSampEcalButton->setDisabled(!KFileManager::getInstance().m_XRFSampData.m_isLoaded);
  m_XRFSampEcalButton->setChecked(KFileManager::getInstance().m_XRFSampData.m_isLoaded);
  
  m_XRFBkgdComboBox->setDisabled(!KFileManager::getInstance().m_XRFBkgdData.m_isLoaded);
  m_XRFBkgdCheckBox->setDisabled(!KFileManager::getInstance().m_XRFBkgdData.m_isLoaded);
  m_XRFBkgdEcalButton->setDisabled(!KFileManager::getInstance().m_XRFBkgdData.m_isLoaded);
  m_XRFBkgdEcalButton->setChecked(KFileManager::getInstance().m_XRFBkgdData.m_isLoaded);
  
  m_XRFRefComboBox->setDisabled(!KFileManager::getInstance().m_XRFRefData.m_isLoaded);
  m_XRFRefCheckBox->setDisabled(!KFileManager::getInstance().m_XRFRefData.m_isLoaded);
  m_XRFRefEcalButton->setDisabled(!KFileManager::getInstance().m_XRFRefData.m_isLoaded);
  m_XRFRefEcalButton->setChecked(KFileManager::getInstance().m_XRFRefData.m_isLoaded);

  if(KFileManager::getInstance().m_KEDSampData.m_isLoaded || 
     KFileManager::getInstance().m_KEDBkgdData.m_isLoaded || 
     KFileManager::getInstance().m_KEDRefData.m_isLoaded)
  {
    m_KEDSlider->setDisabled(false);
    m_KEDSlider->setStyleSheet(
                                "QSlider:vertical \
                                {\
                                  border: none;\
                                }\
                                QSlider::handle:vertical \
                                {\
                                  background: #006b75;\
                                  border: 1px solid #006b75;\
                                  width: 18px;\
                                  height: 9px;\
                                  margin: -5px 0;\
                                  border-radius: 9px;\
                                }\
                                QSlider::handle:vertical:hover \
                                {\
                                  background: #006b75;\
                                  border: 2px solid #b84e41;\
                                }");
  }
  else
  {
    reset_KED_slider();
  }

  if(!KFileManager::getInstance().m_KEDSampData.m_isLoaded)
  {
    m_KEDSampSliderPosition = 500;
  }

  if(!KFileManager::getInstance().m_KEDBkgdData.m_isLoaded)
  {
    m_KEDBkgdSliderPosition = 500;
  }

  if(!KFileManager::getInstance().m_KEDRefData.m_isLoaded)
  {
    m_KEDRefSliderPosition = 500;
  }


  if(KFileManager::getInstance().m_XRFSampData.m_isLoaded || 
     KFileManager::getInstance().m_XRFBkgdData.m_isLoaded || 
     KFileManager::getInstance().m_XRFRefData.m_isLoaded)
  {
    m_XRFSlider->setDisabled(false);
    m_XRFSlider->setStyleSheet(
                                "QSlider:vertical \
                                {\
                                  border: none;\
                                }\
                                QSlider::handle:vertical \
                                {\
                                  background: #006b75;\
                                  border: 1px solid #006b75;\
                                  width: 18px;\
                                  height: 9px;\
                                  margin: -5px 0;\
                                  border-radius: 9px;\
                                }\
                                QSlider::handle:vertical:hover \
                                {\
                                  background: #006b75;\
                                  border: 2px solid #b84e41;\
                                }");
  }
  else
  {
    reset_XRF_slider();
  }

  if(!KFileManager::getInstance().m_XRFSampData.m_isLoaded)
  {
    m_XRFSampSliderPosition = 500;
  }

  if(!KFileManager::getInstance().m_XRFBkgdData.m_isLoaded)
  {
    m_XRFBkgdSliderPosition = 500;
  }

  if(!KFileManager::getInstance().m_XRFRefData.m_isLoaded)
  {
    m_XRFRefSliderPosition = 500;
  }
}

void MainWindow::print_error_message(const QString& a_content)
{
  WarningMsgBox msgBox(a_content);
  int ret = msgBox.exec();
}

void MainWindow::print_KED_results(const KKEDResults& a_kedResults)
{
  m_KEDResults = a_kedResults;
  plot_KED_fit_curve();
  m_KEDFitCheckBox->setVisible(true);
  m_KEDFitCheckBox->setChecked(true);
  update_KED_results_state_fields();
}

void MainWindow::update_KED_results_state_fields()
{
  //print the Ceres results
  m_ceresKEDDiagnostics->m_algoField->setText(QString::fromStdString(m_KEDResults.m_ceresResults.m_linearSolverType));
  m_ceresKEDDiagnostics->m_terminationField->setText(QString::fromStdString(m_KEDResults.m_ceresResults.m_terminationType));
  m_ceresKEDDiagnostics->m_msgField->setText(QString::fromStdString(m_KEDResults.m_ceresResults.m_message));
  m_ceresKEDDiagnostics->m_initCostField->setText(QString::number(m_KEDResults.m_ceresResults.m_initialCost));
  m_ceresKEDDiagnostics->m_finalCostField->setText(QString::number(m_KEDResults.m_ceresResults.m_finalCost));
  m_ceresKEDDiagnostics->m_chiSqField->setText(QString::number(m_KEDResults.m_ceresResults.m_reducedChiSquared));
  m_ceresKEDDiagnostics->m_gradMaxField->setText(QString::number(m_KEDResults.m_ceresResults.m_gradMaxNorm));
  m_ceresKEDDiagnostics->m_relDecreaseField->setText(QString::number(m_KEDResults.m_ceresResults.m_relDecrease));
  m_ceresKEDDiagnostics->m_stepSuccessField->setText(QString::number(m_KEDResults.m_ceresResults.m_stepSucess));
  m_ceresKEDDiagnostics->m_stepNormField->setText(QString::number(m_KEDResults.m_ceresResults.m_stepNorm));
}

void MainWindow::print_XRF_results(const KXRFResults& a_xrfResults)
{
  m_XRFResults = a_xrfResults;
  plot_XRF_fit_curve();
  update_XRF_results_state_fields();
}

void MainWindow::update_XRF_results_state_fields()
{
  //print the Ceres results
  m_ceresXRFDiagnostics->m_algoField->setText(QString::fromStdString(m_XRFResults.m_ceresResults.m_linearSolverType));
  m_ceresXRFDiagnostics->m_terminationField->setText(QString::fromStdString(m_XRFResults.m_ceresResults.m_terminationType));
  m_ceresXRFDiagnostics->m_msgField->setText(QString::fromStdString(m_XRFResults.m_ceresResults.m_message));
  m_ceresXRFDiagnostics->m_initCostField->setText(QString::number(m_XRFResults.m_ceresResults.m_initialCost));
  m_ceresXRFDiagnostics->m_finalCostField->setText(QString::number(m_XRFResults.m_ceresResults.m_finalCost));
  m_ceresXRFDiagnostics->m_chiSqField->setText(QString::number(m_XRFResults.m_ceresResults.m_reducedChiSquared));
  m_ceresXRFDiagnostics->m_gradMaxField->setText(QString::number(m_XRFResults.m_ceresResults.m_gradMaxNorm));
  m_ceresXRFDiagnostics->m_relDecreaseField->setText(QString::number(m_XRFResults.m_ceresResults.m_relDecrease));
  m_ceresXRFDiagnostics->m_stepSuccessField->setText(QString::number(m_XRFResults.m_ceresResults.m_stepSucess));
  m_ceresXRFDiagnostics->m_stepNormField->setText(QString::number(m_XRFResults.m_ceresResults.m_stepNorm));
}

void MainWindow::print_results_summary(const KResultsSummary& a_resultsSummary)
{
  //header info
  m_resultsSummaryDateField->setText(a_resultsSummary.m_date.toString(Qt::TextDate));
  m_resultsSummaryOperatorField->setText(a_resultsSummary.m_operator);
  m_resultsSummaryFacilityField->setText(a_resultsSummary.m_facility);
  m_resultsSummaryCommentField->setText(a_resultsSummary.m_comment);
  m_resultsSummaryKEDSampleField->setText(a_resultsSummary.m_KEDSampleFile);
  m_resultsSummaryKEDBkgdField->setText(a_resultsSummary.m_KEDBkgdFile);
  m_resultsSummaryKEDRefField->setText(a_resultsSummary.m_KEDRefFile);
  m_resultsSummaryXRFSampleField->setText(a_resultsSummary.m_XRFSampleFile);
  m_resultsSummaryXRFBkgdField->setText(a_resultsSummary.m_XRFBkgdFile);
  m_resultsSummaryXRFRefField->setText(a_resultsSummary.m_XRFRefFile);
  m_resultsSummaryParamField->setText(a_resultsSummary.m_paramSet);
  QString anaMode;
  if(a_resultsSummary.m_anaMode == 0) anaMode = "Hybrid K-Edge";
  else if(a_resultsSummary.m_anaMode == 1) anaMode = "KED Only";
  else if(a_resultsSummary.m_anaMode == 2) anaMode = "XRF Only";
  else anaMode = "";
  m_resultsSummaryAnaTypeField->setText(anaMode);

  QString kedMode;
  if(a_resultsSummary.m_KEDMode == 0) kedMode = "Spectral Fitting Analysis";
  else if(a_resultsSummary.m_KEDMode == 1) kedMode = "Two-ROI Analysis";
  else kedMode = "";
  m_resultsSummaryKEDModeField->setText(kedMode);

  //analysis options
  m_resultsSummaryTempField->setText(QString::number(a_resultsSummary.m_sampTemp));

  //Sample results
  m_resultsSummaryUConcenField->setText(QString::number(a_resultsSummary.m_uConcentration));
  m_resultsSummaryNpConcenField->setText(QString::number(a_resultsSummary.m_npConcentration));
  m_resultsSummaryPuConcenField->setText(QString::number(a_resultsSummary.m_puConcentration));
  m_resultsSummaryAmConcenField->setText(QString::number(a_resultsSummary.m_amConcentration));
  m_resultsSummaryCmConcenField->setText(QString::number(a_resultsSummary.m_cmConcentration));
  //Sigma results
  m_resultsSummaryUSigmaField->setText(QString::number(a_resultsSummary.m_uSigma));
  m_resultsSummaryNpSigmaField->setText(QString::number(a_resultsSummary.m_npSigma));
  m_resultsSummaryPuSigmaField->setText(QString::number(a_resultsSummary.m_puSigma));
  m_resultsSummaryAmSigmaField->setText(QString::number(a_resultsSummary.m_amSigma));
  m_resultsSummaryCmSigmaField->setText(QString::number(a_resultsSummary.m_cmSigma));
  //RSD results
  m_resultsSummaryURSDField->setText(QString::number(a_resultsSummary.m_uRSD));
  m_resultsSummaryNpRSDField->setText(QString::number(a_resultsSummary.m_npRSD));
  m_resultsSummaryPuRSDField->setText(QString::number(a_resultsSummary.m_puRSD));
  m_resultsSummaryAmRSDField->setText(QString::number(a_resultsSummary.m_amRSD));
  m_resultsSummaryCmRSDField->setText(QString::number(a_resultsSummary.m_cmRSD));
}

void MainWindow::plot_KED_fit_curve()
{
  QVector<double> dataX(m_KEDResults.m_fitROIEnergies.begin(),     m_KEDResults.m_fitROIEnergies.end());
  QVector<double> dataY(m_KEDResults.m_fitROIDataCounts.begin(),   m_KEDResults.m_fitROIDataCounts.end());
  QVector<double> modelY(m_KEDResults.m_fitROIModelCounts.begin(), m_KEDResults.m_fitROIModelCounts.end());

  QVector<double> residualsX(m_KEDResults.m_residualsX.begin(), m_KEDResults.m_residualsX.end());
  QVector<double> residualsY(m_KEDResults.m_residualsY.begin(), m_KEDResults.m_residualsY.end());

  QVector<double> continuumCounts(m_KEDResults.m_continuumCounts.begin(), m_KEDResults.m_continuumCounts.end());
  QVector<double> coincCounts(m_KEDResults.m_coincCounts.begin(), m_KEDResults.m_coincCounts.end());

  double maxYValue = KMath::maxCounts(KFileManager::getInstance().m_KEDSampData.m_counts);
  double maxXValue = KMath::maxCounts(KFileManager::getInstance().m_KEDSampData.m_energies);

  m_numKEDPlots = KFileManager::getInstance().calc_KED_plot_number();
  if (m_KEDPlot) 
  {
    //not checking to make sure there is data since this already done
    //when the file was loaded.
    m_KEDPlot->addGraph();
    //graph id number is zero-indexed so number of plots is actually
    //the id of the next plot
    m_KEDPlot->graph(m_numKEDPlots)->setData(dataX, modelY);
    m_KEDPlot->graph(m_numKEDPlots)->setLineStyle(QCPGraph::lsLine);
    m_KEDPlot->graph(m_numKEDPlots)->setPen(QPen(Qt::red));
    m_KEDPlot->replot();
  }
  else
  {
    //FRY should change this to send error back to runamangaer?
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  if (m_KEDResultsPlot) 
  {
    //Need max counts to set plot scale.
    //not checking to make sure there is data since this already done
    //when the file was loaded.
    //plot the data
    m_KEDResultsPlot->addGraph();
    m_KEDResultsPlot->graph(0)->setData(dataX, dataY);
    m_KEDResultsPlot->graph(0)->setLineStyle(QCPGraph::lsStepCenter);
    m_KEDResultsPlot->graph(0)->setPen(QPen(Qt::blue));
    //plot the fit curve
    m_KEDResultsPlot->addGraph();
    m_KEDResultsPlot->graph(1)->setData(dataX, modelY);
    m_KEDResultsPlot->graph(1)->setLineStyle(QCPGraph::lsLine);
    m_KEDResultsPlot->graph(1)->setPen(QPen(Qt::red));
    //plot the continuum
    m_KEDResultsPlot->addGraph();
    m_KEDResultsPlot->graph(2)->setData(dataX, continuumCounts);
    m_KEDResultsPlot->graph(2)->setLineStyle(QCPGraph::lsLine);
    m_KEDResultsPlot->graph(2)->setPen(QPen(Qt::green));
    //plot the coinc summing
    m_KEDResultsPlot->addGraph();
    m_KEDResultsPlot->graph(3)->setData(dataX, coincCounts);
    m_KEDResultsPlot->graph(3)->setLineStyle(QCPGraph::lsLine);
    m_KEDResultsPlot->graph(3)->setPen(QPen(Qt::gray));
    //m_KEDResultsPlot->replot();
    
  }
  else
  {
    //FRY: should change this to send error back to runamangaer? FRY//
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  if (m_KEDResidualsPlot) 
  {
    //get the data
    QVector<double> residualsX(m_KEDResults.m_residualsX.begin(), m_KEDResults.m_residualsX.end());
    QVector<double> residualsY(m_KEDResults.m_residualsY.begin(), m_KEDResults.m_residualsY.end());
    double maxYResValue = KMath::maxCounts(m_KEDResults.m_residualsY);
    auto min_iterator = std::min_element(m_KEDResults.m_residualsY.begin(), 
                                         m_KEDResults.m_residualsY.end());
    double minYResValue = *min_iterator;
    //plot the data
    m_KEDResidualsPlot->addGraph();
    m_KEDResidualsPlot->graph(0)->setData(residualsX, residualsY);
    m_KEDResidualsPlot->graph(0)->setLineStyle(QCPGraph::lsLine);
    m_KEDResidualsPlot->graph(0)->setPen(QPen(Qt::red));
    m_KEDResidualsPlot->yAxis->setRange(minYResValue*1.1, maxYResValue*1.1);
    m_KEDResidualsPlot->replot();
  }
  else
  {
    //should change this to send error back to runamangaer?
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  const parameter_data::KParameterData& constants =
  KFileManager::getInstance().m_workingParameterSet;
  m_KEDResultsPlot->xAxis->setRange(constants.m_KEDFitLowerBound, 
                                    constants.m_KEDFitUpperBound);
  m_KEDResultsPlot->yAxis->setRange(0, maxYValue);
}

void MainWindow::plot_XRF_fit_curve()
{
  QVector<double> dataX(m_XRFResults.m_fitROIEnergies.begin(),     m_XRFResults.m_fitROIEnergies.end());
  QVector<double> dataY(m_XRFResults.m_fitROIDataCounts.begin(),   m_XRFResults.m_fitROIDataCounts.end());
  QVector<double> modelY(m_XRFResults.m_fitROIModelCounts.begin(), m_XRFResults.m_fitROIModelCounts.end());

  QVector<double> residualsX(m_XRFResults.m_residualsX.begin(), m_XRFResults.m_residualsX.end());
  QVector<double> residualsY(m_XRFResults.m_residualsY.begin(), m_XRFResults.m_residualsY.end());

  QVector<double> continuumCounts(m_XRFResults.m_continuumCounts.begin(), m_XRFResults.m_continuumCounts.end());
  QVector<double> coincCounts(m_XRFResults.m_coincCounts.begin(), m_XRFResults.m_coincCounts.end());

  double maxYValue = KMath::maxCounts(KFileManager::getInstance().m_XRFSampData.m_counts);
  double maxXValue = KMath::maxCounts(KFileManager::getInstance().m_XRFSampData.m_energies);

  m_numXRFPlots = KFileManager::getInstance().calc_XRF_plot_number();
  if (m_XRFPlot) 
  {
    //not checking to make sure there is data since this already done
    //when the file was loaded.
    m_XRFPlot->addGraph();
    //graph id number is zero-indexed so number of plots is actually
    //the id of the next plot
    m_XRFPlot->graph(m_numXRFPlots)->setData(dataX, modelY);
    m_XRFPlot->graph(m_numXRFPlots)->setLineStyle(QCPGraph::lsLine);
    m_XRFPlot->graph(m_numXRFPlots)->setPen(QPen(Qt::red));
    m_XRFPlot->replot();
  }
  else
  {
    //FRY should change this to send error back to runamangaer?
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  if (m_XRFResultsPlot) 
  {
    //Need max counts to set plot scale.
    //not checking to make sure there is data since this already done
    //when the file was loaded.
    //plot the data
    m_XRFResultsPlot->addGraph();
    m_XRFResultsPlot->graph(0)->setData(dataX, dataY);
    m_XRFResultsPlot->graph(0)->setLineStyle(QCPGraph::lsStepCenter);
    m_XRFResultsPlot->graph(0)->setPen(QPen(Qt::blue));
    //plot the fit curve
    m_XRFResultsPlot->addGraph();
    m_XRFResultsPlot->graph(1)->setData(dataX, modelY);
    m_XRFResultsPlot->graph(1)->setLineStyle(QCPGraph::lsLine);
    m_XRFResultsPlot->graph(1)->setPen(QPen(Qt::red));
    //plot the continuum
    //m_XRFResultsPlot->addGraph();
    //m_XRFResultsPlot->graph(2)->setData(dataX, continuumCounts);
    //m_XRFResultsPlot->graph(2)->setLineStyle(QCPGraph::lsLine);
    //m_XRFResultsPlot->graph(2)->setPen(QPen(Qt::green));
    //plot the coinc summing
    m_XRFResultsPlot->addGraph();
    m_XRFResultsPlot->graph(2)->setData(dataX, coincCounts);
    m_XRFResultsPlot->graph(2)->setLineStyle(QCPGraph::lsLine);
    m_XRFResultsPlot->graph(2)->setPen(QPen(Qt::gray));
    //m_XRFResultsPlot->replot();
    
  }
  else
  {
    //FRY: should change this to send error back to runamangaer? FRY//
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  if (m_XRFResidualsPlot) 
  {
    //get the data
    QVector<double> residualsX(m_XRFResults.m_residualsX.begin(), m_XRFResults.m_residualsX.end());
    QVector<double> residualsY(m_XRFResults.m_residualsY.begin(), m_XRFResults.m_residualsY.end());
    double maxYResValue = KMath::maxCounts(m_XRFResults.m_residualsY);
    auto min_iterator = std::min_element(m_XRFResults.m_residualsY.begin(), 
                                         m_XRFResults.m_residualsY.end());
    double minYResValue = *min_iterator;
    //plot the data
    m_XRFResidualsPlot->addGraph();
    m_XRFResidualsPlot->graph(0)->setData(residualsX, residualsY);
    m_XRFResidualsPlot->graph(0)->setLineStyle(QCPGraph::lsLine);
    m_XRFResidualsPlot->graph(0)->setPen(QPen(Qt::red));
    m_XRFResidualsPlot->yAxis->setRange(minYResValue*1.1, maxYResValue*1.1);
    m_XRFResidualsPlot->replot();
  }
  else
  {
    //should change this to send error back to runmanager?
    std::cout<< "OOPS! Something went wrong." << std::endl; 
  }

  const parameter_data::KParameterData& constants =
  KFileManager::getInstance().m_workingParameterSet;
  m_XRFResultsPlot->xAxis->setRange(constants.m_XRFFitLowerBound, 
                                    constants.m_XRFFitUpperBound);
  m_XRFResultsPlot->yAxis->setRange(0, maxYValue);
}

void MainWindow::display_XRF_cal_results()
{
  CalibrateXRFResultsDialog* dialog = new CalibrateXRFResultsDialog(this);
  dialog->setAttribute(Qt::WA_DeleteOnClose);
  dialog->exec(); // Show modally
}

//void MainWindow::display_KED_calibration()
//{
//  CalibrateKEDResultsDialog* dialog = new CalibrateKEDResultsDialog(this);
//  dialog->setAttribute(Qt::WA_DeleteOnClose);
//  dialog->exec(); // Show modally
//}

void MainWindow::print_FWHM_cal_results(const std::vector<KLineFitResult>& a_fwhmCalResults)
{
  ResultsResidualsWidget* widgets[4] = { m_FWHMROI1, m_FWHMROI2, m_FWHMROI3, m_FWHMROI4 };
  for (ResultsResidualsWidget* w : widgets)
  {
    if (!w) { return; }
  }

  // clear every widget first, so an absent ROI (no Pu) doesn't show stale data
  const QVector<double> empty;
  for (ResultsResidualsWidget* w : widgets)
  {
    w->fill_graphs(empty, empty, empty, empty, empty);
  }

  for (const KLineFitResult& roi : a_fwhmCalResults)
  {
    if (roi.m_roiSlot < 0 || roi.m_roiSlot > 3 || roi.m_fitROIEnergies.empty())
    {
      continue;
    }
    const QVector<double> dataX(roi.m_fitROIEnergies.begin(),   roi.m_fitROIEnergies.end());
    const QVector<double> dataY(roi.m_fitROIDataCounts.begin(), roi.m_fitROIDataCounts.end());
    const QVector<double> modelY(roi.m_fitROIModelCounts.begin(), roi.m_fitROIModelCounts.end());
    const QVector<double> resX(roi.m_residualsX.begin(), roi.m_residualsX.end());
    const QVector<double> resY(roi.m_residualsY.begin(), roi.m_residualsY.end());
    widgets[roi.m_roiSlot]->fill_graphs(dataX, dataY, modelY, resX, resY);
  }
}

void MainWindow::print_FWHM_model(const KFWHMModel& a_FWHMModel)
{
  if (!m_FWHMModelPlot || a_FWHMModel.m_pointEnergies.empty())
  {
    return;
  }

  m_FWHMModelPlot->clearPlottables();   // also removes the error bars
  m_FWHMModelPlot->clearGraphs();

  // split points into used / rejected so they get different colors
  QVector<double> usedX, usedY, usedErr, rejX, rejY, rejErr;
  for (std::size_t i = 0; i < a_FWHMModel.m_pointEnergies.size(); ++i)
  {
    const bool used = a_FWHMModel.m_pointUsed[i];
    (used ? usedX   : rejX).push_back(a_FWHMModel.m_pointEnergies[i]);
    (used ? usedY   : rejY).push_back(a_FWHMModel.m_pointFWHM[i]);
    (used ? usedErr : rejErr).push_back(a_FWHMModel.m_pointFWHMErr[i]);
  }

  auto addPoints = [this](const QVector<double>& x, const QVector<double>& y,
                          const QVector<double>& err, const QColor& color)
  {
    if (x.isEmpty()) { return; }
    QCPGraph* g = m_FWHMModelPlot->addGraph();
    g->setData(x, y);
    g->setLineStyle(QCPGraph::lsNone);
    g->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, color, 7));

    QCPErrorBars* bars = new QCPErrorBars(m_FWHMModelPlot->xAxis, m_FWHMModelPlot->yAxis);
    bars->setAntialiased(false);
    bars->setDataPlottable(g);
    bars->setData(err);
    bars->setPen(QPen(color));
  };
  addPoints(usedX, usedY, usedErr, Qt::blue);
  addPoints(rejX,  rejY,  rejErr,  Qt::gray);

  // model curve, evaluated on a fine grid over the data range plus 5 keV of padding
  const auto mm = std::minmax_element(a_FWHMModel.m_pointEnergies.begin(),
                                      a_FWHMModel.m_pointEnergies.end());
  const double lo = *mm.first - 5.0;
  const double hi = *mm.second + 5.0;
  QVector<double> curveX, curveY;
  for (int i = 0; i <= 200; ++i)
  {
    const double e = lo + (hi - lo) * i / 200.0;
    curveX.push_back(e);
    curveY.push_back(a_FWHMModel.fwhm_at(e));
  }
  QCPGraph* line = m_FWHMModelPlot->addGraph();
  line->setData(curveX, curveY);
  line->setPen(QPen(Qt::red, 2));

  m_FWHMModelPlot->rescaleAxes();
  m_FWHMModelPlot->replot();
}


/* 
    PRIVATE SLOTS
*/
void MainWindow::on_KED_lin_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_KEDPlot->yAxis->setScaleType(QCPAxis::stLinear);
  QSharedPointer<QCPAxisTicker> linearTicker(new QCPAxisTicker);
  linearTicker->setTickCount(6);
  m_KEDPlot->yAxis->setTicker(linearTicker);
  m_KEDPlot->yAxis->setNumberFormat("g");
  m_KEDPlot->yAxis->setNumberPrecision(6);
  m_KEDPlot->replot();

  KDevLogger::getInstance().logEvent("User selected KED Lin radio button");
}

void MainWindow::on_XRF_lin_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_XRFPlot->yAxis->setScaleType(QCPAxis::stLinear);
  QSharedPointer<QCPAxisTicker> linearTicker(new QCPAxisTicker);
  linearTicker->setTickCount(6);
  m_XRFPlot->yAxis->setTicker(linearTicker);
  m_XRFPlot->yAxis->setNumberFormat("g");
  m_XRFPlot->yAxis->setNumberPrecision(6);
  m_XRFPlot->replot();

  KDevLogger::getInstance().logEvent("User selected XRF Lin radio button");
}

void MainWindow::on_KED_log_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_KEDPlot->yAxis->setScaleType(QCPAxis::stLogarithmic);
  QSharedPointer<QCPAxisTickerLog> logTicker(new QCPAxisTickerLog);
  logTicker->setLogBase(10);
  logTicker->setSubTickCount(8);
  m_KEDPlot->yAxis->setTicker(logTicker);
  m_KEDPlot->yAxis->setNumberFormat("eb");
  m_KEDPlot->yAxis->setNumberPrecision(0);
  m_KEDPlot->replot();

  KDevLogger::getInstance().logEvent("User selected KED Log radio button");
}

void MainWindow::on_XRF_log_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_XRFPlot->yAxis->setScaleType(QCPAxis::stLogarithmic);
  QSharedPointer<QCPAxisTickerLog> logTicker(new QCPAxisTickerLog);
  logTicker->setLogBase(10);
  logTicker->setSubTickCount(8);
  m_XRFPlot->yAxis->setTicker(logTicker);
  m_XRFPlot->yAxis->setNumberFormat("eb");
  m_XRFPlot->yAxis->setNumberPrecision(0);
  m_XRFPlot->replot();

  KDevLogger::getInstance().logEvent("User selected XRF Log radio button");
}

void MainWindow::on_KED_results_lin_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_KEDResultsPlot->yAxis->setScaleType(QCPAxis::stLinear);
  QSharedPointer<QCPAxisTicker> linearTicker(new QCPAxisTicker);
  linearTicker->setTickCount(6);
  m_KEDResultsPlot->yAxis->setTicker(linearTicker);
  m_KEDResultsPlot->yAxis->setNumberFormat("g");
  m_KEDResultsPlot->yAxis->setNumberPrecision(6);
  m_KEDResultsPlot->replot();

  KDevLogger::getInstance().logEvent("User selected KED Results Lin radio button");
}

void MainWindow::on_KED_results_log_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_KEDResultsPlot->yAxis->setScaleType(QCPAxis::stLogarithmic);
  QSharedPointer<QCPAxisTickerLog> logTicker(new QCPAxisTickerLog);
  logTicker->setLogBase(10);
  logTicker->setSubTickCount(8);
  m_KEDResultsPlot->yAxis->setTicker(logTicker);
  m_KEDResultsPlot->yAxis->setNumberFormat("eb");
  m_KEDResultsPlot->yAxis->setNumberPrecision(0);
  m_KEDResultsPlot->replot();

  KDevLogger::getInstance().logEvent("User selected KED Results Log radio button");
}

void MainWindow::on_XRF_results_lin_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_XRFResultsPlot->yAxis->setScaleType(QCPAxis::stLinear);
  QSharedPointer<QCPAxisTicker> linearTicker(new QCPAxisTicker);
  linearTicker->setTickCount(6);
  m_XRFResultsPlot->yAxis->setTicker(linearTicker);
  m_XRFResultsPlot->yAxis->setNumberFormat("g");
  m_XRFResultsPlot->yAxis->setNumberPrecision(6);
  m_XRFResultsPlot->replot();

  KDevLogger::getInstance().logEvent("User selected XRF Results Lin radio button");
}

void MainWindow::on_XRF_results_log_button_toggled(bool isChecked)
{
  if (!isChecked) return;

  m_XRFResultsPlot->yAxis->setScaleType(QCPAxis::stLogarithmic);
  QSharedPointer<QCPAxisTickerLog> logTicker(new QCPAxisTickerLog);
  logTicker->setLogBase(10);
  logTicker->setSubTickCount(8);
  m_XRFResultsPlot->yAxis->setTicker(logTicker);
  m_XRFResultsPlot->yAxis->setNumberFormat("eb");
  m_XRFResultsPlot->yAxis->setNumberPrecision(0);
  m_XRFResultsPlot->replot();

  KDevLogger::getInstance().logEvent("User selected KED Results Log radio button");
}

void MainWindow::on_KED_reset_button_clicked()
{
  if(KFileManager::getInstance().m_KEDSampData.m_isLoaded)
  {
    KFileManager::getInstance().scale_KED_y_data(0, 1.0);
  }
  if(KFileManager::getInstance().m_KEDBkgdData.m_isLoaded)
  {
    KFileManager::getInstance().scale_KED_y_data(1, 1.0);
  }
  if(KFileManager::getInstance().m_KEDRefData.m_isLoaded)
  {
    KFileManager::getInstance().scale_KED_y_data(2, 1.0);
  }
  handle_KED_graphing();

  //setValue emits valueChanged. That can call on_KED_slider_changed() 
  //while you are halfway through reset. 
  //Block the signal during reset:
  {
    QSignalBlocker blocker(m_KEDSlider);
    m_KEDSlider->setValue(500);
  }

  m_KEDSampSliderPosition = 500;
  m_KEDBkgdSliderPosition = 500;
  m_KEDRefSliderPosition = 500;
  m_KEDScaleField->setText("1.00");
  m_KEDPlot->rescaleAxes();
  
  if (m_KEDLogButton->isChecked())
  {
    double upper = m_KEDPlot->yAxis->range().upper;
    if (upper <= 1.0)
    {
      upper = 10.0;
    }
    m_KEDPlot->yAxis->setRange(1.0, upper);
  }
  
  m_KEDPlot->replot();
  KDevLogger::getInstance().logEvent("User selected KED Reset Plot button");
}

void MainWindow::on_XRF_reset_button_clicked()
{
  if(KFileManager::getInstance().m_XRFSampData.m_isLoaded)
  {
    KFileManager::getInstance().scale_XRF_y_data(0, 1.0);
  }
  if(KFileManager::getInstance().m_XRFBkgdData.m_isLoaded)
  {
    KFileManager::getInstance().scale_XRF_y_data(1, 1.0);
  }
  if(KFileManager::getInstance().m_XRFRefData.m_isLoaded)
  {
    KFileManager::getInstance().scale_XRF_y_data(2, 1.0);
  }
  handle_XRF_graphing();

  //setValue emits valueChanged. That can call on_XRF_slider_changed() 
  //while you are halfway through reset. 
  //Block the signal during reset:
  {
    QSignalBlocker blocker(m_XRFSlider);
    m_XRFSlider->setValue(500);
  }

  m_XRFSampSliderPosition = 500;
  m_XRFBkgdSliderPosition = 500;
  m_XRFRefSliderPosition = 500;
  m_XRFScaleField->setText("1.00");
  m_XRFPlot->rescaleAxes();
  
  if (m_XRFLogButton->isChecked())
  {
    double upper = m_XRFPlot->yAxis->range().upper;
    if (upper <= 1.0)
    {
      upper = 10.0;
    }
    m_XRFPlot->yAxis->setRange(1.0, upper);
  }

  m_XRFPlot->replot();
  KDevLogger::getInstance().logEvent("User selected XRF Reset Plot button");
}


void MainWindow::on_KED_samp_checkBox_toggled()
{
  handle_KED_graphing();
  bool state = m_KEDSampCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected KED sample check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED sample check box");
  }
}

void MainWindow::on_XRF_samp_checkBox_toggled()
{
  handle_XRF_graphing();
  bool state = m_XRFSampCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected XRF sample check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF sample check box");
  }
}

void MainWindow::on_KED_bkgd_checkBox_toggled()
{
  handle_KED_graphing();
  bool state = m_KEDBkgdCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected KED background check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED background check box");
  }
}

void MainWindow::on_XRF_bkgd_checkBox_toggled()
{
  handle_XRF_graphing();
  bool state = m_XRFBkgdCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected XRF background check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF background check box");
  }
}

void MainWindow::on_KED_ref_checkBox_toggled()
{
  handle_KED_graphing();
  bool state = m_KEDRefCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected KED reference check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED reference check box");
  }
}

void MainWindow::on_XRF_ref_checkBox_toggled()
{
  handle_XRF_graphing();
  bool state = m_XRFRefCheckBox->isChecked();
  if(state)
  {
    KDevLogger::getInstance().logEvent("User selected XRF reference check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF reference check box");
  }
}

void MainWindow::on_KED_samp_comboBox_toggled()
{
  handle_KED_graphing();
  KDevLogger::getInstance().logEvent("User changed KED sample color");
}

void MainWindow::on_XRF_samp_comboBox_toggled()
{
  handle_XRF_graphing();
  KDevLogger::getInstance().logEvent("User changed XRF sample color");
}

void MainWindow::on_KED_bkgd_comboBox_toggled()
{
  handle_KED_graphing();
  KDevLogger::getInstance().logEvent("User changed KED background color");
}

void MainWindow::on_XRF_bkgd_comboBox_toggled()
{
  handle_XRF_graphing();
  KDevLogger::getInstance().logEvent("User changed XRF background color");
}

void MainWindow::on_KED_ref_comboBox_toggled()
{
  handle_KED_graphing();
  KDevLogger::getInstance().logEvent("User changed KED reference color");
}

void MainWindow::on_XRF_ref_comboBox_toggled()
{
  handle_XRF_graphing();
  KDevLogger::getInstance().logEvent("User changed XRF reference color");
}

void MainWindow::on_KED_x_grid_checkBox_toggled()
{
  if(m_KEDXGridCheckBox->isChecked()) 
  {
    m_KEDPlot->xAxis->grid()->setVisible(true);
    KDevLogger::getInstance().logEvent("User selected KED x-gridlines check box");
  } 
  else 
  {
    m_KEDPlot->xAxis->grid()->setVisible(false);
    KDevLogger::getInstance().logEvent("User deselected KED x-gridlines check box");
  }
  m_KEDPlot->replot();
}

void MainWindow::on_XRF_x_grid_checkBox_toggled()
{
  if(m_XRFXGridCheckBox->isChecked()) 
  {
    m_XRFPlot->xAxis->grid()->setVisible(true);
    KDevLogger::getInstance().logEvent("User selected XRF x-gridlines check box");
  } 
  else 
  {
    m_XRFPlot->xAxis->grid()->setVisible(false);
    KDevLogger::getInstance().logEvent("User deselected XRF x-gridlines check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_KED_y_grid_checkBox_toggled()
{
  if(m_KEDYGridCheckBox->isChecked()) 
  {
    m_KEDPlot->yAxis->grid()->setVisible(true);
    KDevLogger::getInstance().logEvent("User selected KED y-gridlines check box");
  } 
  else 
  {
    m_KEDPlot->yAxis->grid()->setVisible(false);
    KDevLogger::getInstance().logEvent("User deselected KED y-gridlines check box");
  }
  m_KEDPlot->replot();
}

void MainWindow::on_XRF_y_grid_checkBox_toggled()
{
  if(m_XRFYGridCheckBox->isChecked()) 
  {
    m_XRFPlot->yAxis->grid()->setVisible(true);
    KDevLogger::getInstance().logEvent("User selected XRF y-gridlines check box");
  } 
  else 
  {
    m_XRFPlot->yAxis->grid()->setVisible(false);
    KDevLogger::getInstance().logEvent("User deselected XRF y-gridlines check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_KED_cd109_checkBox_toggled()
{
  if (m_cd109Line == nullptr) 
  {
    m_cd109Line = new QCPItemStraightLine(m_KEDPlot);
    m_cd109Line->point1->setCoords(88.03, 0);
    m_cd109Line->point2->setCoords(88.03, 1);
    m_cd109Line->setPen(QPen(Qt::black));
  }
  m_cd109Line->setVisible(m_KEDCd109CheckBox->isChecked());
  if(m_KEDCd109CheckBox->isChecked()) 
  {
    KDevLogger::getInstance().logEvent("User selected KED Cd-109 line check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED Cd-109 line check box");
  }
  m_KEDPlot->replot();
}

void MainWindow::on_KED_Pu_KEdge_checkBox_toggled()
{
  if (m_puKEdgeLine == nullptr) 
  {
    m_puKEdgeLine = new QCPItemStraightLine(m_KEDPlot);
    m_puKEdgeLine->point1->setCoords(121.8, 0);
    m_puKEdgeLine->point2->setCoords(121.8, 1);
    m_puKEdgeLine->setPen(QPen(Qt::black));
  }
  m_puKEdgeLine->setVisible(m_KEDPuKEdgeCheckBox->isChecked());
  if(m_KEDPuKEdgeCheckBox->isChecked()) 
  {
    KDevLogger::getInstance().logEvent("User selected KED Pu k-edge line check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED Pu k-edge line check box");
  }
  m_KEDPlot->replot();
}

void MainWindow::on_KED_U_KEdge_checkBox_toggled()
{
  if (m_uKEdgeLine == nullptr) 
  {
    m_uKEdgeLine = new QCPItemStraightLine(m_KEDPlot);
    m_uKEdgeLine->point1->setCoords(115.6, 0);
    m_uKEdgeLine->point2->setCoords(115.6, 1);
    m_uKEdgeLine->setPen(QPen(Qt::red));
  }
  m_uKEdgeLine->setVisible(m_KEDUKEdgeCheckBox->isChecked());
  if(m_KEDUKEdgeCheckBox->isChecked()) 
  {
    KDevLogger::getInstance().logEvent("User selected KED U k-edge line check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected KED U k-edge line check box");
  }
  m_KEDPlot->replot();
}


void MainWindow::on_XRF_Pu_xray_checkBox_toggled()
{
  const double minHeight = 0.95;
  //Pu K-Alpha_1 
  if(m_puKAlpha1Line==nullptr) 
  {
    m_puKAlpha1Line = new QCPItemLine(m_XRFPlot);
    m_puKAlpha1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha1Line->start->setCoords(KAtomicData::m_puKalpha1_energy, 1.0);
    m_puKAlpha1Line->end->setCoords(KAtomicData::m_puKalpha1_energy, 0.0);//max
    m_puKAlpha1Line->setPen(QPen(Qt::black));
  }
  //Pu K-Alpha_2 
  if(m_puKAlpha2Line==nullptr) 
  {
    double height = 1. - KAtomicData::m_puKalpha2_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKAlpha2Line = new QCPItemLine(m_XRFPlot);
    m_puKAlpha2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha2Line->start->setCoords(KAtomicData::m_puKalpha2_energy, 1.0);
    m_puKAlpha2Line->end->setCoords(KAtomicData::m_puKalpha2_energy, height);
    m_puKAlpha2Line->setPen(QPen(Qt::black));
  }
  //Pu K-Alpha_3 
  if(m_puKAlpha3Line==nullptr) 
  {
    double height = 1. - KAtomicData::m_puKalpha3_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKAlpha3Line = new QCPItemLine(m_XRFPlot);
    m_puKAlpha3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKAlpha3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKAlpha3Line->start->setCoords(KAtomicData::m_puKalpha3_energy, 1.0);
    m_puKAlpha3Line->end->setCoords(KAtomicData::m_puKalpha3_energy, height);
    m_puKAlpha3Line->setPen(QPen(Qt::black));
  }
  //Pu K-Beta_1
  if(m_puKBeta1Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKbeta1_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKBeta1Line = new QCPItemLine(m_XRFPlot);
    m_puKBeta1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta1Line->start->setCoords(KAtomicData::m_puKbeta1_energy, 1.0);
    m_puKBeta1Line->end->setCoords(KAtomicData::m_puKbeta1_energy, height);
    m_puKBeta1Line->setPen(QPen(Qt::black));
  }
  //Pu K-Beta_2
  if(m_puKBeta2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKbeta2_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKBeta2Line = new QCPItemLine(m_XRFPlot);
    m_puKBeta2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta2Line->start->setCoords(KAtomicData::m_puKbeta2_energy, 1.0);
    m_puKBeta2Line->end->setCoords(KAtomicData::m_puKbeta2_energy, height);
    m_puKBeta2Line->setPen(QPen(Qt::black));
  }
  //Pu K-Beta_3
  if(m_puKBeta3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKbeta3_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKBeta3Line = new QCPItemLine(m_XRFPlot);
    m_puKBeta3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta3Line->start->setCoords(KAtomicData::m_puKbeta3_energy, 1.0);
    m_puKBeta3Line->end->setCoords(KAtomicData::m_puKbeta3_energy, height);
    m_puKBeta3Line->setPen(QPen(Qt::black));
  }
  //Pu K-Beta_4 
  if(m_puKBeta4Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKbeta4_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKBeta4Line = new QCPItemLine(m_XRFPlot);
    m_puKBeta4Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta4Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta4Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta4Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta4Line->start->setCoords(KAtomicData::m_puKbeta4_energy, 1.0);
    m_puKBeta4Line->end->setCoords(KAtomicData::m_puKbeta4_energy, height);
    m_puKBeta4Line->setPen(QPen(Qt::black));
  }
  //Pu K-Beta_5 
  if(m_puKBeta5Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKbeta5_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKBeta5Line = new QCPItemLine(m_XRFPlot);
    m_puKBeta5Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta5Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta5Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKBeta5Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKBeta5Line->start->setCoords(KAtomicData::m_puKbeta5_energy, 1.0);
    m_puKBeta5Line->end->setCoords(KAtomicData::m_puKbeta5_energy, height);
    m_puKBeta5Line->setPen(QPen(Qt::black));
  }
  //Pu KO23 
  if(m_puKO23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKO23_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKO23Line = new QCPItemLine(m_XRFPlot);
    m_puKO23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKO23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKO23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKO23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKO23Line->start->setCoords(KAtomicData::m_puKO23_energy, 1.0);
    m_puKO23Line->end->setCoords(KAtomicData::m_puKO23_energy, height);
    m_puKO23Line->setPen(QPen(Qt::black));
  }
  //Pu KP23 
  if(m_puKP23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_puKP23_yield/KAtomicData::m_puKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_puKP23Line = new QCPItemLine(m_XRFPlot);
    m_puKP23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKP23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKP23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_puKP23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_puKP23Line->start->setCoords(KAtomicData::m_puKP23_energy, 1.0);
    m_puKP23Line->end->setCoords(KAtomicData::m_puKP23_energy, height);
    m_puKP23Line->setPen(QPen(Qt::black));
  }
  m_puKAlpha1Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKAlpha2Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKAlpha3Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKBeta1Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKBeta2Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKBeta3Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKBeta4Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKBeta5Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKO23Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  m_puKP23Line->setVisible(m_XRFPuXrayCheckBox->isChecked());
  if(m_XRFPuXrayCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF Pu x-rays check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF Pu x-rays check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_XRF_U_xray_checkBox_toggled()
{
  const double minHeight = 0.95;
  //U K-Alpha_1 
  if(m_uKAlpha1Line==nullptr)
  {
    m_uKAlpha1Line = new QCPItemLine(m_XRFPlot);
    m_uKAlpha1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha1Line->start->setCoords(KAtomicData::m_uKalpha1_energy, 1.0);
    m_uKAlpha1Line->end->setCoords(KAtomicData::m_uKalpha1_energy, 0.0);//max
    m_uKAlpha1Line->setPen(QPen(Qt::red));
  }
  //U K-Alpha_2 
  if(m_uKAlpha2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKalpha2_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKAlpha2Line = new QCPItemLine(m_XRFPlot);
    m_uKAlpha2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha2Line->start->setCoords(KAtomicData::m_uKalpha2_energy, 1.0);
    m_uKAlpha2Line->end->setCoords(KAtomicData::m_uKalpha2_energy, height);
    m_uKAlpha2Line->setPen(QPen(Qt::red));
  }
  //U K-Alpha_3 
  if(m_uKAlpha3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKalpha3_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKAlpha3Line = new QCPItemLine(m_XRFPlot);
    m_uKAlpha3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKAlpha3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKAlpha3Line->start->setCoords(KAtomicData::m_uKalpha3_energy, 1.0);
    m_uKAlpha3Line->end->setCoords(KAtomicData::m_uKalpha3_energy, height);
    m_uKAlpha3Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_1 
  if(m_uKBeta1Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKbeta1_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKBeta1Line = new QCPItemLine(m_XRFPlot);
    m_uKBeta1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta1Line->start->setCoords(KAtomicData::m_uKbeta1_energy, 1.0);
    m_uKBeta1Line->end->setCoords(KAtomicData::m_uKbeta1_energy, height);
    m_uKBeta1Line->setPen(QPen(Qt::red));
  }

  //U K-Beta_2 
  if(m_uKBeta2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKbeta2_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKBeta2Line = new QCPItemLine(m_XRFPlot);
    m_uKBeta2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta2Line->start->setCoords(KAtomicData::m_uKbeta2_energy, 1.0);
    m_uKBeta2Line->end->setCoords(KAtomicData::m_uKbeta2_energy, height);
    m_uKBeta2Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_3 
  if(m_uKBeta3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKbeta3_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKBeta3Line = new QCPItemLine(m_XRFPlot);
    m_uKBeta3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta3Line->start->setCoords(KAtomicData::m_uKbeta3_energy, 1.0);
    m_uKBeta3Line->end->setCoords(KAtomicData::m_uKbeta3_energy, height);
    m_uKBeta3Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_4 
  if(m_uKBeta4Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKbeta4_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKBeta4Line = new QCPItemLine(m_XRFPlot);
    m_uKBeta4Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta4Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta4Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta4Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta4Line->start->setCoords(KAtomicData::m_uKbeta4_energy, 1.0);
    m_uKBeta4Line->end->setCoords(KAtomicData::m_uKbeta4_energy, height);
    m_uKBeta4Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_5 
  if(m_uKBeta5Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKbeta5_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKBeta5Line = new QCPItemLine(m_XRFPlot);
    m_uKBeta5Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta5Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta5Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKBeta5Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKBeta5Line->start->setCoords(KAtomicData::m_uKbeta5_energy, 1.0);
    m_uKBeta5Line->end->setCoords(KAtomicData::m_uKbeta5_energy, height);
    m_uKBeta5Line->setPen(QPen(Qt::red));
  }
  //U KO23 
  if(m_uKO23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKO23_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKO23Line = new QCPItemLine(m_XRFPlot);
    m_uKO23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKO23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKO23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKO23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKO23Line->start->setCoords(KAtomicData::m_uKO23_energy, 1.0);
    m_uKO23Line->end->setCoords(KAtomicData::m_uKO23_energy, height);
    m_uKO23Line->setPen(QPen(Qt::red));
  }
  //U KP23 
  if(m_uKP23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_uKP23_yield/KAtomicData::m_uKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_uKP23Line = new QCPItemLine(m_XRFPlot);
    m_uKP23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKP23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKP23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_uKP23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_uKP23Line->start->setCoords(KAtomicData::m_uKP23_energy, 1.0);
    m_uKP23Line->end->setCoords(KAtomicData::m_uKP23_energy, height);
    m_uKP23Line->setPen(QPen(Qt::red));
  }
  m_uKAlpha1Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKAlpha2Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKAlpha3Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKBeta1Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKBeta2Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKBeta3Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKBeta4Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKBeta5Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKO23Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  m_uKP23Line->setVisible(m_XRFUXrayCheckBox->isChecked());
  if(m_XRFUXrayCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF U x-rays check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF U x-rays check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_XRF_Am_xray_checkBox_toggled()
{
  const double minHeight = 0.95;
  //AM K-Alpha_1 
  if(m_amKAlpha1Line==nullptr)
  {
    m_amKAlpha1Line = new QCPItemLine(m_XRFPlot);
    m_amKAlpha1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha1Line->start->setCoords(KAtomicData::m_amKalpha1_energy, 1.0);
    m_amKAlpha1Line->end->setCoords(KAtomicData::m_amKalpha1_energy, 0.0);//max
    m_amKAlpha1Line->setPen(QPen(Qt::red));
  }
  //Am K-Alpha_2 
  if(m_amKAlpha2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKalpha2_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKAlpha2Line = new QCPItemLine(m_XRFPlot);
    m_amKAlpha2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha2Line->start->setCoords(KAtomicData::m_amKalpha2_energy, 1.0);
    m_amKAlpha2Line->end->setCoords(KAtomicData::m_amKalpha2_energy, height);
    m_amKAlpha2Line->setPen(QPen(Qt::red));
  }
  //Am K-Alpha_3 
  if(m_amKAlpha3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKalpha3_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKAlpha3Line = new QCPItemLine(m_XRFPlot);
    m_amKAlpha3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKAlpha3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKAlpha3Line->start->setCoords(KAtomicData::m_amKalpha3_energy, 1.0);
    m_amKAlpha3Line->end->setCoords(KAtomicData::m_amKalpha3_energy, height);
    m_amKAlpha3Line->setPen(QPen(Qt::red));
  }
  //Am K-Beta_1 
  if(m_amKBeta1Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKbeta1_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKBeta1Line = new QCPItemLine(m_XRFPlot);
    m_amKBeta1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta1Line->start->setCoords(KAtomicData::m_amKbeta1_energy, 1.0);
    m_amKBeta1Line->end->setCoords(KAtomicData::m_amKbeta1_energy, height);
    m_amKBeta1Line->setPen(QPen(Qt::red));
  }

  //Am K-Beta_2 
  if(m_amKBeta2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKbeta2_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKBeta2Line = new QCPItemLine(m_XRFPlot);
    m_amKBeta2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta2Line->start->setCoords(KAtomicData::m_amKbeta2_energy, 1.0);
    m_amKBeta2Line->end->setCoords(KAtomicData::m_amKbeta2_energy, height);
    m_amKBeta2Line->setPen(QPen(Qt::red));
  }
  //Am K-Beta_3 
  if(m_amKBeta3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKbeta3_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKBeta3Line = new QCPItemLine(m_XRFPlot);
    m_amKBeta3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta3Line->start->setCoords(KAtomicData::m_amKbeta3_energy, 1.0);
    m_amKBeta3Line->end->setCoords(KAtomicData::m_amKbeta3_energy, height);
    m_amKBeta3Line->setPen(QPen(Qt::red));
  }
  //Am K-Beta_4 
  if(m_amKBeta4Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKbeta4_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKBeta4Line = new QCPItemLine(m_XRFPlot);
    m_amKBeta4Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta4Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta4Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta4Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta4Line->start->setCoords(KAtomicData::m_amKbeta4_energy, 1.0);
    m_amKBeta4Line->end->setCoords(KAtomicData::m_amKbeta4_energy, height);
    m_amKBeta4Line->setPen(QPen(Qt::red));
  }
  //Am K-Beta_5 
  if(m_amKBeta5Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKbeta5_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKBeta5Line = new QCPItemLine(m_XRFPlot);
    m_amKBeta5Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta5Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta5Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKBeta5Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKBeta5Line->start->setCoords(KAtomicData::m_amKbeta5_energy, 1.0);
    m_amKBeta5Line->end->setCoords(KAtomicData::m_amKbeta5_energy, height);
    m_amKBeta5Line->setPen(QPen(Qt::red));
  }
  //Am KO23 
  if(m_amKO23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKO23_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKO23Line = new QCPItemLine(m_XRFPlot);
    m_amKO23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKO23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKO23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKO23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKO23Line->start->setCoords(KAtomicData::m_amKO23_energy, 1.0);
    m_amKO23Line->end->setCoords(KAtomicData::m_amKO23_energy, height);
    m_amKO23Line->setPen(QPen(Qt::red));
  }
  //Am KP23 
  if(m_amKP23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_amKP23_yield/KAtomicData::m_amKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_amKP23Line = new QCPItemLine(m_XRFPlot);
    m_amKP23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKP23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKP23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_amKP23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_amKP23Line->start->setCoords(KAtomicData::m_amKP23_energy, 1.0);
    m_amKP23Line->end->setCoords(KAtomicData::m_amKP23_energy, height);
    m_amKP23Line->setPen(QPen(Qt::red));
  }
  m_amKAlpha1Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKAlpha2Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKAlpha3Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKBeta1Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKBeta2Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKBeta3Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKBeta4Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKBeta5Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKO23Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  m_amKP23Line->setVisible(m_XRFAmXrayCheckBox->isChecked());
  if(m_XRFAmXrayCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF Am x-rays check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF Am x-rays check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_XRF_Cm_xray_checkBox_toggled()
{
  const double minHeight = 0.95;
  //Cm K-Alpha_1 
  if(m_cmKAlpha1Line==nullptr)
  {
    m_cmKAlpha1Line = new QCPItemLine(m_XRFPlot);
    m_cmKAlpha1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha1Line->start->setCoords(KAtomicData::m_cmKalpha1_energy, 1.0);
    m_cmKAlpha1Line->end->setCoords(KAtomicData::m_cmKalpha1_energy, 0.0);//max
    m_cmKAlpha1Line->setPen(QPen(Qt::red));
  }
  //Cm K-Alpha_2 
  if(m_cmKAlpha2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKalpha2_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKAlpha2Line = new QCPItemLine(m_XRFPlot);
    m_cmKAlpha2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha2Line->start->setCoords(KAtomicData::m_cmKalpha2_energy, 1.0);
    m_cmKAlpha2Line->end->setCoords(KAtomicData::m_cmKalpha2_energy, height);
    m_cmKAlpha2Line->setPen(QPen(Qt::red));
  }
  //Cm K-Alpha_3 
  if(m_cmKAlpha3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKalpha3_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKAlpha3Line = new QCPItemLine(m_XRFPlot);
    m_cmKAlpha3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKAlpha3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKAlpha3Line->start->setCoords(KAtomicData::m_cmKalpha3_energy, 1.0);
    m_cmKAlpha3Line->end->setCoords(KAtomicData::m_cmKalpha3_energy, height);
    m_cmKAlpha3Line->setPen(QPen(Qt::red));
  }
  //Cm K-Beta_1 
  if(m_cmKBeta1Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKbeta1_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKBeta1Line = new QCPItemLine(m_XRFPlot);
    m_cmKBeta1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta1Line->start->setCoords(KAtomicData::m_cmKbeta1_energy, 1.0);
    m_cmKBeta1Line->end->setCoords(KAtomicData::m_cmKbeta1_energy, height);
    m_cmKBeta1Line->setPen(QPen(Qt::red));
  }

  //Cm K-Beta_2 
  if(m_cmKBeta2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKbeta2_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKBeta2Line = new QCPItemLine(m_XRFPlot);
    m_cmKBeta2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta2Line->start->setCoords(KAtomicData::m_cmKbeta2_energy, 1.0);
    m_cmKBeta2Line->end->setCoords(KAtomicData::m_cmKbeta2_energy, height);
    m_cmKBeta2Line->setPen(QPen(Qt::red));
  }
  //Cm K-Beta_3 
  if(m_cmKBeta3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKbeta3_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKBeta3Line = new QCPItemLine(m_XRFPlot);
    m_cmKBeta3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta3Line->start->setCoords(KAtomicData::m_cmKbeta3_energy, 1.0);
    m_cmKBeta3Line->end->setCoords(KAtomicData::m_cmKbeta3_energy, height);
    m_cmKBeta3Line->setPen(QPen(Qt::red));
  }
  //Cm K-Beta_4 
  if(m_cmKBeta4Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKbeta4_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKBeta4Line = new QCPItemLine(m_XRFPlot);
    m_cmKBeta4Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta4Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta4Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta4Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta4Line->start->setCoords(KAtomicData::m_cmKbeta4_energy, 1.0);
    m_cmKBeta4Line->end->setCoords(KAtomicData::m_cmKbeta4_energy, height);
    m_cmKBeta4Line->setPen(QPen(Qt::red));
  }
  //Cm K-Beta_5 
  if(m_cmKBeta5Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKbeta5_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKBeta5Line = new QCPItemLine(m_XRFPlot);
    m_cmKBeta5Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta5Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta5Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKBeta5Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKBeta5Line->start->setCoords(KAtomicData::m_cmKbeta5_energy, 1.0);
    m_cmKBeta5Line->end->setCoords(KAtomicData::m_cmKbeta5_energy, height);
    m_cmKBeta5Line->setPen(QPen(Qt::red));
  }
  //Cm KO23 
  if(m_cmKO23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKO23_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKO23Line = new QCPItemLine(m_XRFPlot);
    m_cmKO23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKO23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKO23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKO23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKO23Line->start->setCoords(KAtomicData::m_cmKO23_energy, 1.0);
    m_cmKO23Line->end->setCoords(KAtomicData::m_cmKO23_energy, height);
    m_cmKO23Line->setPen(QPen(Qt::red));
  }
  //Cm KP23 
  if(m_cmKP23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_cmKP23_yield/KAtomicData::m_cmKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_cmKP23Line = new QCPItemLine(m_XRFPlot);
    m_cmKP23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKP23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKP23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_cmKP23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_cmKP23Line->start->setCoords(KAtomicData::m_cmKP23_energy, 1.0);
    m_cmKP23Line->end->setCoords(KAtomicData::m_cmKP23_energy, height);
    m_cmKP23Line->setPen(QPen(Qt::red));
  }
  m_cmKAlpha1Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKAlpha2Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKAlpha3Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKBeta1Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKBeta2Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKBeta3Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKBeta4Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKBeta5Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKO23Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  m_cmKP23Line->setVisible(m_XRFCmXrayCheckBox->isChecked());
  if(m_XRFCmXrayCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF Cm x-rays check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF Cm x-rays check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_XRF_Np_xray_checkBox_toggled()
{
  const double minHeight = 0.95;
  //U K-Alpha_1 
  if(m_npKAlpha1Line==nullptr)
  {
    m_npKAlpha1Line = new QCPItemLine(m_XRFPlot);
    m_npKAlpha1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha1Line->start->setCoords(KAtomicData::m_npKalpha1_energy, 1.0);
    m_npKAlpha1Line->end->setCoords(KAtomicData::m_npKalpha1_energy, 0.0);//max
    m_npKAlpha1Line->setPen(QPen(Qt::red));
  }
  //U K-Alpha_2 
  if(m_npKAlpha2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKalpha2_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKAlpha2Line = new QCPItemLine(m_XRFPlot);
    m_npKAlpha2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha2Line->start->setCoords(KAtomicData::m_npKalpha2_energy, 1.0);
    m_npKAlpha2Line->end->setCoords(KAtomicData::m_npKalpha2_energy, height);
    m_npKAlpha2Line->setPen(QPen(Qt::red));
  }
  //U K-Alpha_3 
  if(m_npKAlpha3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKalpha3_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKAlpha3Line = new QCPItemLine(m_XRFPlot);
    m_npKAlpha3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKAlpha3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKAlpha3Line->start->setCoords(KAtomicData::m_npKalpha3_energy, 1.0);
    m_npKAlpha3Line->end->setCoords(KAtomicData::m_npKalpha3_energy, height);
    m_npKAlpha3Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_1 
  if(m_npKBeta1Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKbeta1_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKBeta1Line = new QCPItemLine(m_XRFPlot);
    m_npKBeta1Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta1Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta1Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta1Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta1Line->start->setCoords(KAtomicData::m_npKbeta1_energy, 1.0);
    m_npKBeta1Line->end->setCoords(KAtomicData::m_npKbeta1_energy, height);
    m_npKBeta1Line->setPen(QPen(Qt::red));
  }

  //U K-Beta_2 
  if(m_npKBeta2Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKbeta2_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKBeta2Line = new QCPItemLine(m_XRFPlot);
    m_npKBeta2Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta2Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta2Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta2Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta2Line->start->setCoords(KAtomicData::m_npKbeta2_energy, 1.0);
    m_npKBeta2Line->end->setCoords(KAtomicData::m_npKbeta2_energy, height);
    m_npKBeta2Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_3 
  if(m_npKBeta3Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKbeta3_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKBeta3Line = new QCPItemLine(m_XRFPlot);
    m_npKBeta3Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta3Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta3Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta3Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta3Line->start->setCoords(KAtomicData::m_npKbeta3_energy, 1.0);
    m_npKBeta3Line->end->setCoords(KAtomicData::m_npKbeta3_energy, height);
    m_npKBeta3Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_4 
  if(m_npKBeta4Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKbeta4_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKBeta4Line = new QCPItemLine(m_XRFPlot);
    m_npKBeta4Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta4Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta4Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta4Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta4Line->start->setCoords(KAtomicData::m_npKbeta4_energy, 1.0);
    m_npKBeta4Line->end->setCoords(KAtomicData::m_npKbeta4_energy, height);
    m_npKBeta4Line->setPen(QPen(Qt::red));
  }
  //U K-Beta_5 
  if(m_npKBeta5Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKbeta5_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKBeta5Line = new QCPItemLine(m_XRFPlot);
    m_npKBeta5Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta5Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta5Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKBeta5Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKBeta5Line->start->setCoords(KAtomicData::m_npKbeta5_energy, 1.0);
    m_npKBeta5Line->end->setCoords(KAtomicData::m_npKbeta5_energy, height);
    m_npKBeta5Line->setPen(QPen(Qt::red));
  }
  //U KO23 
  if(m_npKO23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKO23_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKO23Line = new QCPItemLine(m_XRFPlot);
    m_npKO23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKO23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKO23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKO23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKO23Line->start->setCoords(KAtomicData::m_npKO23_energy, 1.0);
    m_npKO23Line->end->setCoords(KAtomicData::m_npKO23_energy, height);
    m_npKO23Line->setPen(QPen(Qt::red));
  }
  //U KP23 
  if(m_npKP23Line==nullptr)
  {
    double height = 1. - KAtomicData::m_npKP23_yield/KAtomicData::m_npKalpha1_yield;
    if(height > minHeight)
    {
      height = minHeight;
    }
    m_npKP23Line = new QCPItemLine(m_XRFPlot);
    m_npKP23Line->start->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKP23Line->start->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKP23Line->end->setTypeX(QCPItemPosition::ptPlotCoords);
    m_npKP23Line->end->setTypeY(QCPItemPosition::ptAxisRectRatio);
    m_npKP23Line->start->setCoords(KAtomicData::m_npKP23_energy, 1.0);
    m_npKP23Line->end->setCoords(KAtomicData::m_npKP23_energy, height);
    m_npKP23Line->setPen(QPen(Qt::red));
  }
  m_npKAlpha1Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKAlpha2Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKAlpha3Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKBeta1Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKBeta2Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKBeta3Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKBeta4Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKBeta5Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKO23Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  m_npKP23Line->setVisible(m_XRFNpXrayCheckBox->isChecked());
  if(m_XRFNpXrayCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF Np x-rays check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF Np x-rays check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_XRF_fission_checkBox_toggled()
{
  //Eu154 123 keV line
  if(m_eu154_123Line==nullptr)
  {
    m_eu154_123Line = new QCPItemStraightLine(m_XRFPlot);
    m_eu154_123Line->point1->setCoords(123.07, 0); 
    m_eu154_123Line->point2->setCoords(123.07, 1);
    m_eu154_123Line->setPen(QPen(Qt::green));
  }
  //Eu-155 105 keV line
  if(m_eu155_105Line==nullptr)
  {
    m_eu155_105Line = new QCPItemStraightLine(m_XRFPlot);
    m_eu155_105Line->point1->setCoords(105.31, 0); 
    m_eu155_105Line->point2->setCoords(105.31, 1);
    m_eu155_105Line->setPen(QPen(Qt::green));
  }
  m_eu154_123Line->setVisible(m_XRFFissionCheckBox->isChecked());
  m_eu155_105Line->setVisible(m_XRFFissionCheckBox->isChecked());
  if(m_XRFFissionCheckBox->isChecked())
  {
    KDevLogger::getInstance().logEvent("User selected XRF fission products check box");
  }
  else
  {
    KDevLogger::getInstance().logEvent("User deselected XRF fission products check box");
  }
  m_XRFPlot->replot();
}

void MainWindow::on_KED_fit_curve_button_toggled()
{
  //make sure the vectors have been filled before using
  if(!m_KEDResults.m_fitROIEnergies.empty() && !m_KEDResults.m_fitROIModelCounts.empty())
  {
    handle_KED_graphing(); //rerun plotter
  }
}

void MainWindow::on_KED_results_reset_button_clicked()
{
  const parameter_data::KParameterData& constants =
  KFileManager::getInstance().m_workingParameterSet;
  double maxYValue = KMath::maxCounts(KFileManager::getInstance().m_KEDSampData.m_counts);
  m_KEDResultsPlot->xAxis->setRange(constants.m_KEDFitLowerBound, 
                                    constants.m_KEDFitUpperBound);
  m_KEDResultsPlot->yAxis->setRange(0, maxYValue);
  m_KEDResultsPlot->replot();
  KDevLogger::getInstance().logEvent("User selected KED results Reset Plot button");
}

void MainWindow::on_XRF_results_reset_button_clicked()
{
  const parameter_data::KParameterData& constants =
  KFileManager::getInstance().m_workingParameterSet;
  double maxYValue = KMath::maxCounts(KFileManager::getInstance().m_XRFSampData.m_counts);
  m_XRFResultsPlot->xAxis->setRange(constants.m_XRFFitLowerBound, 
                                    constants.m_XRFFitUpperBound);
  m_XRFResultsPlot->yAxis->setRange(0, maxYValue);
  m_XRFResultsPlot->replot();
  KDevLogger::getInstance().logEvent("User selected KED results Reset Plot button");
}

void MainWindow::on_KED_results_fit_checkBox_toggled()
{
  if(m_KEDResultsPlot->graph(1))
  {
    if(m_KEDResultsFitCheckBox->isChecked()) 
    {
      m_KEDResultsPlot->graph(1)->setVisible(true);
      KDevLogger::getInstance().logEvent("User selected KED results fit check box");
    } 
    else 
    {
      m_KEDResultsPlot->graph(1)->setVisible(false);
      KDevLogger::getInstance().logEvent("User deselected KED results fit check box");
    }
    m_KEDResultsPlot->replot();
  }
}

void MainWindow::on_XRF_results_fit_checkBox_toggled()
{
  if(m_XRFResultsPlot->graph(1))
  {
    if(m_XRFResultsFitCheckBox->isChecked()) 
    {
      m_XRFResultsPlot->graph(1)->setVisible(true);
      KDevLogger::getInstance().logEvent("User selected XRF results fit check box");
    } 
    else 
    {
      m_XRFResultsPlot->graph(1)->setVisible(false);
      KDevLogger::getInstance().logEvent("User deselected XRF results fit check box");
    }
    m_XRFResultsPlot->replot();
  }
}

void MainWindow::on_KED_results_continuum_checkBox_toggled()
{
  if(m_KEDResultsPlot->graph(2))
  {
    if(m_KEDResultsContCheckBox->isChecked()) 
    {
      m_KEDResultsPlot->graph(2)->setVisible(true);
      KDevLogger::getInstance().logEvent("User selected KED results continuum check box");
    } 
    else 
    {
      m_KEDResultsPlot->graph(2)->setVisible(false);
      KDevLogger::getInstance().logEvent("User deselected KED results continuum check box");
    }
    m_KEDResultsPlot->replot();
  }
}

void MainWindow::on_XRF_results_continuum_checkBox_toggled()
{
  if(m_XRFResultsPlot->graph(2))
  {
    if(m_XRFResultsContCheckBox->isChecked()) 
    {
      m_XRFResultsPlot->graph(2)->setVisible(true);
      KDevLogger::getInstance().logEvent("User selected XRF results continuum check box");
    } 
    else 
    {
      m_XRFResultsPlot->graph(2)->setVisible(false);
      KDevLogger::getInstance().logEvent("User deselected XRF results continuum check box");
    }
    m_XRFResultsPlot->replot();
  }
}

void MainWindow::update_ked_ecal_boxes(std::array<float,3> a_coeffs)
{
  m_KEDOffsetField->setText(QString::number(a_coeffs.at(0)));
  m_KEDLinearField->setText(QString::number(a_coeffs.at(1)));
  m_KEDQuadraticField->setText(QString::number(a_coeffs.at(2)));
}

void MainWindow::update_xrf_ecal_boxes(std::array<float,3> a_coeffs)
{
  m_XRFOffsetField->setText(QString::number(a_coeffs.at(0)));
  m_XRFLinearField->setText(QString::number(a_coeffs.at(1)));
  m_XRFQuadraticField->setText(QString::number(a_coeffs.at(2)));
}

void MainWindow::on_KED_Ecal_group_toggled(int a_id, bool a_checked)
{
  if (!a_checked) return; //only care about checked=true
  int m_KEDEnergyCalGroupCurrentID = a_id;
  save_KED_slider_positons(m_KEDEnergyCalGroupPrevID);
  m_KEDEnergyCalGroupPrevID = m_KEDEnergyCalGroupCurrentID;

  std::array<float,3> coeffs = {0.,0.,0.};
  switch (m_KEDEnergyCalGroupCurrentID) 
  {
  case 0:
      coeffs.at(0) = KFileManager::getInstance().m_KEDSampData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_KEDSampData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_KEDSampData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_KEDSampData.m_coeffs.at(2);
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_KEDSampData.m_coeffs.push_back(0.0);
      }
      update_ked_ecal_boxes(coeffs);
      //Update the slider info too
      m_KEDSlider->setValue(m_KEDSampSliderPosition);
      m_KEDScaleField->setText(QString::number(map_slider_to_scaler(m_KEDSampSliderPosition), 'f', 2));
      break;
  case 1:
      coeffs.at(0) = KFileManager::getInstance().m_KEDBkgdData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_KEDBkgdData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_KEDBkgdData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_KEDBkgdData.m_coeffs.at(2);
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_KEDBkgdData.m_coeffs.push_back(0.0);
      }
      update_ked_ecal_boxes(coeffs);
      //Update the slider info too
      m_KEDSlider->setValue(m_KEDBkgdSliderPosition);
      m_KEDScaleField->setText(QString::number(map_slider_to_scaler(m_KEDBkgdSliderPosition), 'f', 2));
      break;
  case 2:
      coeffs.at(0) = KFileManager::getInstance().m_KEDRefData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_KEDRefData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_KEDRefData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_KEDRefData.m_coeffs.at(2);
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_KEDRefData.m_coeffs.push_back(0.0);
      }
      update_ked_ecal_boxes(coeffs);
      //Update the slider info too
      m_KEDSlider->setValue(m_KEDRefSliderPosition);
      m_KEDScaleField->setText(QString::number(map_slider_to_scaler(m_KEDRefSliderPosition), 'f', 2));
      break;
  }
}

void MainWindow::on_XRF_Ecal_group_toggled(int a_id, bool a_checked)
{
  if (!a_checked) return; //only care about checked=true
  int m_XRFEnergyCalGroupCurrentID = a_id;
  save_XRF_slider_positons(m_XRFEnergyCalGroupPrevID);
  m_XRFEnergyCalGroupPrevID = m_XRFEnergyCalGroupCurrentID;

  std::array<float,3> coeffs = {0.,0.,0.};
  switch (m_XRFEnergyCalGroupCurrentID) 
  {
  case 0:
      coeffs.at(0) = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_XRFSampData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_XRFSampData.m_coeffs.at(2);;
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_XRFSampData.m_coeffs.push_back(0.0);
      }
      update_xrf_ecal_boxes(coeffs);
      //Update the slider info too
      m_XRFSlider->setValue(m_XRFSampSliderPosition);
      m_XRFScaleField->setText(QString::number(map_slider_to_scaler(m_XRFSampSliderPosition), 'f', 2));
      break;
  case 1:
      coeffs.at(0) = KFileManager::getInstance().m_XRFBkgdData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_XRFBkgdData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_XRFBkgdData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_XRFBkgdData.m_coeffs.at(2);;
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_XRFBkgdData.m_coeffs.push_back(0.0);
      }
      update_xrf_ecal_boxes(coeffs);
      //Update the slider info too
      m_XRFSlider->setValue(m_XRFBkgdSliderPosition);
      m_XRFScaleField->setText(QString::number(map_slider_to_scaler(m_XRFBkgdSliderPosition), 'f', 2));
      break;
  case 2:
      coeffs.at(0) = KFileManager::getInstance().m_XRFRefData.m_coeffs.at(0);
      coeffs.at(1) = KFileManager::getInstance().m_XRFRefData.m_coeffs.at(1);
      if(KFileManager::getInstance().m_XRFRefData.m_coeffs.size()>2)
      {
        coeffs.at(2) = KFileManager::getInstance().m_XRFRefData.m_coeffs.at(2);;
      }
      else
      {
        coeffs.at(2) = 0.;
        KFileManager::getInstance().m_XRFRefData.m_coeffs.push_back(0.0);
      }
      update_xrf_ecal_boxes(coeffs);
      //Update the slider info too
      m_XRFSlider->setValue(m_XRFRefSliderPosition);
      m_XRFScaleField->setText(QString::number(map_slider_to_scaler(m_XRFRefSliderPosition), 'f', 2));
      break;
  }
}

void MainWindow::on_KED_mouse_move(QMouseEvent* a_event) 
{
  // map mouse position to plot coordinates for the default axes
  double xCoord = m_KEDPlot->xAxis->pixelToCoord(a_event->pos().x());
  double yCoord = m_KEDPlot->yAxis->pixelToCoord(a_event->pos().y());
  // Find the nearest data point on a specific graph (e.g., graph(0))
  if (m_KEDPlot->graphCount() > 0) 
  {
    QCPGraph* graph = m_KEDPlot->graph(0); // Assuming you want data from the first graph
    QCPGraphDataContainer::const_iterator it = graph->data()->findBegin(xCoord);
    if (it != graph->data()->constEnd()) 
    {
      QString tooltipText = QString("X: %1, Y: %2").arg(it->key).arg(it->value);
      m_KEDPlot->setToolTip(tooltipText);
    } 
    else 
    {
      m_KEDPlot->setToolTip(""); // Clear tooltip if no point is found
    }
  }
}

void MainWindow::on_XRF_mouse_move(QMouseEvent* a_event) 
{
  // map mouse position to plot coordinates for the default axes
  double xCoord = m_XRFPlot->xAxis->pixelToCoord(a_event->pos().x());
  double yCoord = m_XRFPlot->yAxis->pixelToCoord(a_event->pos().y());
  // Find the nearest data point on a specific graph (e.g., graph(0))
  if (m_XRFPlot->graphCount() > 0) 
  {
    QCPGraph* graph = m_XRFPlot->graph(0); // Assuming you want data from the first graph
    QCPGraphDataContainer::const_iterator it = graph->data()->findBegin(xCoord);
    if (it != graph->data()->constEnd()) 
    {
      QString tooltipText = QString("X: %1, Y: %2").arg(it->key).arg(it->value);
      m_XRFPlot->setToolTip(tooltipText);
    } 
    else 
    {
      m_XRFPlot->setToolTip(""); // Clear tooltip if no point is found
    }
  }
}

void MainWindow::on_KED_item_clicked(QCPAbstractItem *item, QMouseEvent *event)
{
  if(item == m_uKEdgeLine)
  {
    QString tooltipText = "U: 115.6 keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_KEDPlot);
  }
  else if(item == m_puKEdgeLine)
  {
    QString tooltipText = "Pu: 121.8 keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_KEDPlot);
  }
}

void MainWindow::on_XRF_item_clicked(QCPAbstractItem *item, QMouseEvent *event)
{
  if(item == m_puKAlpha1Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Pu K" + alpha + "1: " + QString::number(KAtomicData::m_puKalpha1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKAlpha2Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Pu K" + alpha + "2: " + QString::number(KAtomicData::m_puKalpha2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKAlpha3Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Pu K" + alpha + "3: " + QString::number(KAtomicData::m_puKalpha3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKBeta1Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Pu K" + beta + "1: " + QString::number(KAtomicData::m_puKbeta1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKBeta2Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Pu K" + beta + "2: " + QString::number(KAtomicData::m_puKbeta2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKBeta3Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Pu K" + beta + "3: " + QString::number(KAtomicData::m_puKbeta3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKBeta4Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Pu K" + beta + "4: " + QString::number(KAtomicData::m_puKbeta4_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKBeta5Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Pu K" + beta + "5: " + QString::number(KAtomicData::m_puKbeta5_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKO23Line)
  {
    QString tooltipText = "Pu KO23: " + QString::number(KAtomicData::m_puKO23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_puKP23Line)
  {
    QString tooltipText = "Pu KP23: " + QString::number(KAtomicData::m_puKP23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKAlpha1Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "U K" + alpha + "1: " + QString::number(KAtomicData::m_uKalpha1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKAlpha2Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "U K" + alpha + "2: " + QString::number(KAtomicData::m_uKalpha2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKAlpha3Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "U K" + alpha + "3: " + QString::number(KAtomicData::m_uKalpha3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKBeta1Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "U K" + beta + "1: " + QString::number(KAtomicData::m_uKbeta1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKBeta2Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "U K" + beta + "2: " + QString::number(KAtomicData::m_uKbeta2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKBeta3Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "U K" + beta + "3: " + QString::number(KAtomicData::m_uKbeta3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKBeta4Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "U K" + beta + "4: " + QString::number(KAtomicData::m_uKbeta4_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKBeta5Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "U K" + beta + "5: " + QString::number(KAtomicData::m_uKbeta5_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKO23Line)
  {
    QString tooltipText = "U KO23: " + QString::number(KAtomicData::m_uKO23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_uKP23Line)
  {
    QString tooltipText = "U KP23: " + QString::number(KAtomicData::m_uKP23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKAlpha1Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Np K" + alpha + "1: " + QString::number(KAtomicData::m_npKalpha1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKAlpha2Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Np K" + alpha + "2: " + QString::number(KAtomicData::m_npKalpha2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKAlpha3Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Np K" + alpha + "3: " + QString::number(KAtomicData::m_npKalpha3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKBeta1Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Np K" + beta + "1: " + QString::number(KAtomicData::m_npKbeta1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKBeta2Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Np K" + beta + "2: " + QString::number(KAtomicData::m_npKbeta2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKBeta3Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Np K" + beta + "3: " + QString::number(KAtomicData::m_npKbeta3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKBeta4Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Np K" + beta + "4: " + QString::number(KAtomicData::m_npKbeta4_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKBeta5Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Np K" + beta + "5: " + QString::number(KAtomicData::m_npKbeta5_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKO23Line)
  {
    QString tooltipText = "Np KO23: " + QString::number(KAtomicData::m_npKO23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_npKP23Line)
  {
    QString tooltipText = "Np KP23: " + QString::number(KAtomicData::m_npKP23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKAlpha1Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Am K" + alpha + "1: " + QString::number(KAtomicData::m_amKalpha1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKAlpha2Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Am K" + alpha + "2: " + QString::number(KAtomicData::m_amKalpha2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKAlpha3Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Am K" + alpha + "3: " + QString::number(KAtomicData::m_amKalpha3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKBeta1Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Am K" + beta + "1: " + QString::number(KAtomicData::m_amKbeta1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKBeta2Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Am K" + beta + "2: " + QString::number(KAtomicData::m_amKbeta2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKBeta3Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Am K" + beta + "3: " + QString::number(KAtomicData::m_amKbeta3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKBeta4Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Am K" + beta + "4: " + QString::number(KAtomicData::m_amKbeta4_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKBeta5Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Am K" + beta + "5: " + QString::number(KAtomicData::m_amKbeta5_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKO23Line)
  {
    QString tooltipText = "Am KO23: " + QString::number(KAtomicData::m_amKO23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_amKP23Line)
  {
    QString tooltipText = "Am KP23: " + QString::number(KAtomicData::m_amKP23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKAlpha1Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Cm K" + alpha + "1: " + QString::number(KAtomicData::m_cmKalpha1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKAlpha2Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Cm K" + alpha + "2: " + QString::number(KAtomicData::m_cmKalpha2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKAlpha3Line)
  {
    QString alpha = QChar(0x03B1);
    QString tooltipText = "Cm K" + alpha + "3: " + QString::number(KAtomicData::m_cmKalpha3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKBeta1Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Cm K" + beta + "1: " + QString::number(KAtomicData::m_cmKbeta1_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKBeta2Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Cm K" + beta + "2: " + QString::number(KAtomicData::m_cmKbeta2_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKBeta3Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Cm K" + beta + "3: " + QString::number(KAtomicData::m_cmKbeta3_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKBeta4Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Cm K" + beta + "4: " + QString::number(KAtomicData::m_cmKbeta4_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKBeta5Line)
  {
    QString beta = QChar(0x03B2);
    QString tooltipText = "Cm K" + beta + "5: " + QString::number(KAtomicData::m_cmKbeta5_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKO23Line)
  {
    QString tooltipText = "Cm KO23: " + QString::number(KAtomicData::m_cmKO23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_cmKP23Line)
  {
    QString tooltipText = "Cm KP23: " + QString::number(KAtomicData::m_cmKP23_energy) +" keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_eu154_123Line)
  {
    QString tooltipText = "Eu154: 123.07 keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
  else if(item == m_eu155_105Line)
  {
    QString tooltipText = "Eu155: 105.31 keV";
    QToolTip::showText(event->globalPos(), tooltipText, m_XRFPlot);
  }
}

void MainWindow::on_KED_offsetField_return()
{
  QString newOffsetString = m_KEDOffsetField->text();
  bool ok = false;
  float newOffset = newOffsetString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_KEDEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_KED_energy_calibration(checkedId, 0, newOffset);
  KKEDPlotManager::getInstance().setState(KFileManager::getInstance().calc_KED_state_number());
  KKEDPlotManager::getInstance().applyState(m_KEDPlot);
}

void MainWindow::on_KED_linearField_return()
{
  QString newLinearString = m_KEDLinearField->text();
  bool ok = false;
  float newLinear = newLinearString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_KEDEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_KED_energy_calibration(checkedId, 1, newLinear);
  KKEDPlotManager::getInstance().setState(KFileManager::getInstance().calc_KED_state_number());
  KKEDPlotManager::getInstance().applyState(m_KEDPlot);
}

void MainWindow::on_KED_quadraticField_return()
{
  QString newQuadraticString = m_KEDQuadraticField->text();
  bool ok = false;
  float newQuadratic = newQuadraticString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_KEDEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_KED_energy_calibration(checkedId, 2, newQuadratic);
  KKEDPlotManager::getInstance().setState(KFileManager::getInstance().calc_KED_state_number());
  KKEDPlotManager::getInstance().applyState(m_KEDPlot);
}

void MainWindow::on_XRF_offsetField_return()
{
  QString newOffsetString = m_XRFOffsetField->text();
  bool ok = false;
  float newOffset = newOffsetString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_XRFEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_XRF_energy_calibration(checkedId, 0, newOffset);
  KXRFPlotManager::getInstance().setState(KFileManager::getInstance().calc_XRF_state_number());
  KXRFPlotManager::getInstance().applyState(m_XRFPlot);
}

void MainWindow::on_XRF_linearField_return()
{
  QString newLinearString = m_XRFLinearField->text();
  bool ok = false;
  float newLinear = newLinearString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_XRFEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_XRF_energy_calibration(checkedId, 1, newLinear);
  KXRFPlotManager::getInstance().setState(KFileManager::getInstance().calc_XRF_state_number());
  KXRFPlotManager::getInstance().applyState(m_XRFPlot);
}

void MainWindow::on_XRF_quadraticField_return()
{
  QString newQuadraticString = m_XRFQuadraticField->text();
  bool ok = false;
  float newQuadratic = newQuadraticString.toFloat(&ok);
  if(!ok)
  {
    WarningMsgBox msgBox("Enter a valid energy calibration.");
    int ret = msgBox.exec();
    return;
  }
  int checkedId = m_XRFEnergyCalGroup->checkedId();
  KFileManager::getInstance().update_XRF_energy_calibration(checkedId, 2, newQuadratic);
  KXRFPlotManager::getInstance().setState(KFileManager::getInstance().calc_XRF_state_number());
  KXRFPlotManager::getInstance().applyState(m_XRFPlot);
}

void MainWindow::on_ked_mouse_pressed(QMouseEvent* event)
{
  if(event->button() == Qt::RightButton) 
  {
    // Get pixel coordinates
    int peakPixel = event->pos().x();
    // map pixel coordinates to plot coordinates
    m_peakLocActual = m_KEDPlot->xAxis->pixelToCoord(peakPixel);
  }
  else if(event->button() == Qt::LeftButton) 
  {
    return;
  }
}

void MainWindow::on_ked_mouse_released(QMouseEvent *event)
{
  if(event->button() == Qt::RightButton) 
  {
    // Get pixel coordinates
    int peakPixel = event->pos().x();
    // map pixel coordinates to plot coordinates
    m_peakLocDesired = m_KEDPlot->xAxis->pixelToCoord(peakPixel);
    if(typeid(*KKEDPlotManager::getInstance().get_plot_state()) == typeid(KKEDDefaultPlotState)) 
    {
      return;
    }
    //get the initial cal vlaues
    int checkedId = m_KEDEnergyCalGroup->checkedId();
    std::array<float,3> coeffs = KFileManager::getInstance().update_KED_energy_calibration(checkedId, m_peakLocActual, m_peakLocDesired);
    KKEDPlotManager::getInstance().setState(KFileManager::getInstance().calc_KED_state_number());
    KKEDPlotManager::getInstance().applyState(m_KEDPlot);
    update_ked_ecal_boxes(coeffs);
  }
  else
  {
    return;
  }
}

void MainWindow::on_xrf_mouse_pressed(QMouseEvent* event)
{
  if(event->button() == Qt::RightButton) 
  {
    // Get pixel coordinates
    int peakPixel = event->pos().x();
    // map pixel coordinates to plot coordinates
    m_peakLocActual = m_XRFPlot->xAxis->pixelToCoord(peakPixel);
  }
  else if(event->button() == Qt::LeftButton) 
  {
    return;
  }
}

void MainWindow::on_xrf_mouse_released(QMouseEvent* event)
{
  if(event->button() == Qt::RightButton) 
  {
    // Get pixel coordinates
    int peakPixel = event->pos().x();
    // map pixel coordinates to plot coordinates
    m_peakLocDesired = m_XRFPlot->xAxis->pixelToCoord(peakPixel);
    if(typeid(*KXRFPlotManager::getInstance().get_plot_state()) == typeid(KXRFDefaultPlotState)) 
    {
      return;
    }
    //get the initial cal values
    int checkedId = m_XRFEnergyCalGroup->checkedId();
    std::array<float,3> coeffs = KFileManager::getInstance().update_XRF_energy_calibration(checkedId, m_peakLocActual, m_peakLocDesired);
    KXRFPlotManager::getInstance().setState(KFileManager::getInstance().calc_XRF_state_number());
    KXRFPlotManager::getInstance().applyState(m_XRFPlot);
    update_xrf_ecal_boxes(coeffs);
  }
  else
  {
    return;
  }
}

void MainWindow::on_KED_slider_changed()
{
  //make sure plot exists
  if(m_KEDPlot)
  {
    int sliderValue = m_KEDSlider->value();
    //If the signal comes from the slider then don't remake the plot every time. 
    //Only do it every four steps to reduce computing overherad.
    //If the signal source is the QLineEdit box then do it every time
    if(m_KEDScaleSignalSource)
    {
      if(sliderValue % 4 == 0)
      {
        do_KED_slider_changed(sliderValue);
        std::string comment = "User changed KED slider to " + std::to_string(sliderValue);
        KDevLogger::getInstance().logEvent(comment);
      }
    }
    else
    {
      do_KED_slider_changed(sliderValue);
    }
  }
}

void MainWindow::do_KED_slider_changed(int a_sliderValue)
{
  int checkedId = m_KEDEnergyCalGroup->checkedId();
  double mappedValue = map_slider_to_scaler(a_sliderValue);
  KFileManager::getInstance().scale_KED_y_data(checkedId, mappedValue);
  handle_KED_graphing();
  m_KEDPlot->rescaleAxes();
  m_KEDPlot->replot();
  m_KEDScaleField->setText(QString::number(mappedValue, 'f', 2));
  save_KED_slider_positons(checkedId);
}

void MainWindow::on_XRF_slider_changed()
{
  //make sure plot exists
  if(m_XRFPlot)
  {
    int sliderValue = m_XRFSlider->value();
    //If the signal comes from the slider then don't remake the plot every time. 
    //Only do it every four steps to reduce computing overherad.
    //If the signal source is the QLineEdit box then do it every time
    if(m_XRFScaleSignalSource)
    {
      if(sliderValue % 4 == 0)
      {
        do_XRF_slider_changed(sliderValue);
        std::string comment = "User changed XRF slider to " + std::to_string(sliderValue);
        KDevLogger::getInstance().logEvent(comment);
      }
    }
    else
    {
      do_XRF_slider_changed(sliderValue);
    }
  }
}

void MainWindow::do_XRF_slider_changed(int a_sliderValue)
{
  int checkedId = m_XRFEnergyCalGroup->checkedId();
  double mappedValue = map_slider_to_scaler(a_sliderValue);
  KFileManager::getInstance().scale_XRF_y_data(checkedId, mappedValue);
  handle_XRF_graphing();
  m_XRFPlot->rescaleAxes();
  m_XRFPlot->replot();
  m_XRFScaleField->setText(QString::number(mappedValue, 'f', 2));
}

void MainWindow::save_KED_slider_positons(int a_prevID)
{
  switch(a_prevID)
  {
    case 0:
    {
      m_KEDSampSliderPosition = m_KEDSlider->value();
      break;
    }
    case 1:
    {
      m_KEDBkgdSliderPosition = m_KEDSlider->value();
      break;
    }
    case 2:
    {
      m_KEDRefSliderPosition = m_KEDSlider->value();
      break;
    }
    default: 
    {
      m_KEDSampSliderPosition = m_KEDSlider->value();
      break;
    }
  }
}

void MainWindow::save_XRF_slider_positons(int a_prevID)
{
  switch(a_prevID)
  {
    case 0:
    {
      m_XRFSampSliderPosition = m_XRFSlider->value();
      break;
    }
    case 1:
    {
      m_XRFBkgdSliderPosition = m_XRFSlider->value();
      break;
    }
    case 2:
    {
      m_XRFRefSliderPosition = m_XRFSlider->value();
      break;
    }
    default: 
    {
      m_XRFSampSliderPosition = m_XRFSlider->value();
      break;
    }
  }
}

void MainWindow::on_KED_scaler_return()
{
  // Use QDoubleValidator to restrict user entry
  QDoubleValidator* validator = new QDoubleValidator(0.0, 1000.00, 2, this);
  validator->setNotation(QDoubleValidator::StandardNotation);
  // Set the locale to 'C' to ensure the dot (.) is always the decimal separator
  validator->setLocale(QLocale::C); 
  // Apply it to the line edit
  m_KEDScaleField->setValidator(validator);

  //set flag to false to bypass moduldo 
  m_KEDScaleSignalSource = false; 
  //get the user entry
  QString newScaleString = m_KEDScaleField->text();
  bool ok = false;
  double newScaleMapped = newScaleString.toDouble(&ok);
  //No check if !ok since QDoubleValidator does this already
  //Allowing use to enter 0-1000 so it is clear what the bounds are.
  //If I restrict QDoubleValitor to 0.1-10 then they don't know the limits
  //except by trial and error
  if(newScaleMapped > 10.) newScaleMapped = 10.;
  if(newScaleMapped < 0.1) newScaleMapped = 0.1;
  //map user entered value to slider position int
  int sliderValue = map_scaler_to_slider(newScaleMapped);
  int checkedId = m_KEDEnergyCalGroup->checkedId();
  KFileManager::getInstance().scale_KED_y_data(checkedId, newScaleMapped);
  handle_KED_graphing();
  m_KEDPlot->rescaleAxes();
  m_KEDPlot->replot();
  m_KEDSlider->setValue(sliderValue);
  save_KED_slider_positons(checkedId);
  std::string comment = "User changed KED slider scale box to " + std::to_string(newScaleMapped);
  KDevLogger::getInstance().logEvent(comment);
  m_KEDScaleSignalSource = true; //reset flag back 
}

void MainWindow::on_XRF_scaler_return()
{
  // Use QDoubleValidator to restrict user entry
  QDoubleValidator* validator = new QDoubleValidator(0.0, 1000.00, 2, this);
  validator->setNotation(QDoubleValidator::StandardNotation);
  // Set the locale to 'C' to ensure the dot (.) is always the decimal separator
  validator->setLocale(QLocale::C); 
  // Apply it to the line edit
  m_XRFScaleField->setValidator(validator);

  //set flag to false to bypass moduldo 
  m_XRFScaleSignalSource = false; 
  //get the user entry
  QString newScaleString = m_XRFScaleField->text();
  bool ok = false;
  double newScaleMapped = newScaleString.toDouble(&ok);
  //No check if !ok since QDoubleValidator does this already
  //Allowing use to enter 0-1000 so it is clear what the bounds are.
  //If I restrict QDoubleValitor to 0.1-10 then they don't know the limits
  //except by trial and error
  if(newScaleMapped > 10.) newScaleMapped = 10.;
  if(newScaleMapped < 0.1) newScaleMapped = 0.1;
  //map user entered value to slider position int
  int sliderValue = map_scaler_to_slider(newScaleMapped);
  int checkedId = m_XRFEnergyCalGroup->checkedId();
  KFileManager::getInstance().scale_XRF_y_data(checkedId, newScaleMapped);
  handle_XRF_graphing();
  m_XRFPlot->rescaleAxes();
  m_XRFPlot->replot();
  m_XRFSlider->setValue(sliderValue);
  save_XRF_slider_positons(checkedId);
  std::string comment = "User changed XRF slider scale box to " + std::to_string(newScaleMapped);
  KDevLogger::getInstance().logEvent(comment);
  m_XRFScaleSignalSource = true; //reset flag back 
}

double MainWindow::map_slider_to_scaler(int a_sliderValue)
{
  return pow(10, a_sliderValue/500. -1.);
}

int MainWindow::map_scaler_to_slider(double a_scalerValue)
{
  return static_cast<int>(std::round((std::log10(a_scalerValue) + 1.)*500.));
}

void MainWindow::reset_KED_slider()
{
  m_KEDSlider->setValue(500);
  m_KEDSlider->setDisabled(true);
  m_KEDSlider->setStyleSheet(
                              "QSlider:vertical \
                              {\
                                border: none;\
                              }\
                              QSlider::handle:vertical \
                              {\
                                background: lightgray;\
                                border: 1px solid lightgray;\
                                width: 18px;\
                                height: 9px;\
                                margin: -5px 0;\
                                border-radius: 9px;\
                              }");
}

void MainWindow::reset_XRF_slider()
{
  m_XRFSlider->setValue(500);
  m_XRFSlider->setDisabled(true);
  m_XRFSlider->setStyleSheet(
                              "QSlider:vertical \
                              {\
                                border: none;\
                              }\
                              QSlider::handle:vertical \
                              {\
                                background: lightgray;\
                                border: 1px solid lightgray;\
                                width: 18px;\
                                height: 9px;\
                                margin: -5px 0;\
                                border-radius: 9px;\
                              }");
}

void MainWindow::closeEvent(QCloseEvent* event)
{
  save_settings();
  event->accept();
}

void MainWindow::load_settings()
{
  QSettings settings;
  QString workingParamSet = settings.value("parameter_set", "EXAMPLE").toString();
  KFileManager::getInstance().load_previous_parameter_set(workingParamSet.toStdString());
}

void MainWindow::save_settings()
{
  QSettings settings;
  std::string workingParamSet = KFileManager::getInstance().m_workingParameterSet.m_setName;
  settings.setValue("parameter_set", QString::fromStdString(workingParamSet));
  std::string message = "Saved QSettings: parameter_set->" + workingParamSet;
  KDevLogger::getInstance().logEvent(message);
}

