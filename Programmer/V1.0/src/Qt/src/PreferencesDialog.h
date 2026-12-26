//
//  PreferencesDialog.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See PreferencesDialog.cpp
//

#ifndef PREFERENCESDIALOG_H
#define PREFERENCESDIALOG_H

#include <QDialog>

namespace Ui { class PreferencesDialog; }

class PreferencesDialog : public QDialog
{
  Q_OBJECT

public:
  explicit PreferencesDialog(QWidget *parent = nullptr);
  ~PreferencesDialog() override;
  static void checkPreferences();         // Creates the preferences with default values, if they do not exist
  static QString language();              // "en", "de" or "nl"

signals:
  void dataDirectoryChanged();

private:
  Ui::PreferencesDialog *ui;
  void saveSettings();
  void setDataDirectory(const QString &directory);   // The directory with the saved settings of the signals
  void chooseDataDirectory();
  void showDataFileName();
  void chooseLogDirectory();              // The directory of the logfile
  void defaultLogDirectory();
  void showLogFileName();
  static QString logFileNameFor(const QString &directory);
};

#endif // PREFERENCESDIALOG_H
