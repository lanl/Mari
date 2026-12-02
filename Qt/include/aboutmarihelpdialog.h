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

#ifndef ABOUTMARIHELPDIALOG_H
#define ABOUTMARIHELPDIALOG_H

//Qt includes
#include <QDialog>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
//Project Qt includes
#include "okbutton.h"
#include "custommsgbox.h"
#include "customtextedit.h"
//Project includes
#include "kdevlogger.h"
//C++ includes


/**
 * Class for building the 'New Paramter set' dialog box
 **/
class AboutMariHelpDialog : public QDialog 
{
  Q_OBJECT

public:
  explicit AboutMariHelpDialog(QWidget* parent = nullptr);
  ~AboutMariHelpDialog();


protected:

private:
  /**
   * Setup the GUI for the general info tab in the main tab widget.
   * Sends layout back to constructor.
   **/
  QWidget* layout_disclaimer_tab();

  /**
   * Setup the GUI for the instrument tab in the main tab widget.
   * Sends layout back to constructor.
   **/
  QWidget* layout_license_tab();

  /**
   * Setup the GUI for the instrument tab in the main tab widget.
   * Sends layout back to constructor.
   **/
  QWidget* layout_credits_tab();

    /**
   * Setup the GUI for the instrument tab in the main tab widget.
   * Sends layout back to constructor.
   **/
  QWidget* layout_contact_tab();

  //Various widgets. 
  //These are only the ones that need to be accessed at some point after creation.
  QTabWidget* m_mainTabWidget;
  OkButton* m_okButton;
  
signals:

private slots:
  void on_ok_button_clicked();

};

#endif
