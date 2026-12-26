//
//  MainWindow.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See MainWindow.cpp
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QElapsedTimer>
#include <QList>
#include "DccDecoder.h"

namespace Ui { class MainWindow; }
class PomConnection;
class DecoderTab;
class InstallTab;
class PreferencesDialog;
class HelpWindow;

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

  // Called by the tabs
  DccDecoder *decoder() {return &dccDecoder;}
  void showAspect(Aspect aspect);
  void moveToZeroPoint();
  void writeCvs(const QList<int> &cvs, bool showResult);   // showResult: the arms move to 45 degrees after writing
  void initialiseDecoder(int newDecoderAddress);           // Gives a new decoder its address
  void chooseDecoder(int newDecoderAddress);               // Selects another signal; -1: no signal
  void setSignalType(int type);
  void deleteStoredSettings(int decoderAddress);
  static QString lastSetText(const DccDecoder &target);

private:
  Ui::MainWindow *ui;
  DccDecoder dccDecoder;
  PomConnection *pomConnection;
  PreferencesDialog *preferencesDialog;
  HelpWindow *helpWindow;
  QList<DecoderTab *> tabs;
  InstallTab *installTab;
  QElapsedTimer sinceMovement;            // Since the last command that may have started a movement

  void createMenus();
  void addTabs();
  void updateTabs();                      // Shows the current values on the main window and all tabs
  void updateMainWindow();
  void setMaxSwitchAddress(int address);
  void takeDecoderAddress();
  void selectDecoder(int decoderAddress);
  void queueAspect(const DccDecoder &target, Aspect aspect);
  void queueWaitForMovement(const DccDecoder &target);
  bool startSeries();                     // To be called before a series of requests is queued
  void enableControls(bool enable);
  void cvsWritten(const DccDecoder &target, bool stored);
  void ledOnPushed(bool checked);
  void restartPushed();
  void reloadSettings();
  void showPreferences();
  void showHelp();
  void showAbout();
};

#endif // MAINWINDOW_H
