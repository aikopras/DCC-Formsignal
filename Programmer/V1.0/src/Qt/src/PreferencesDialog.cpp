//
//  PreferencesDialog.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The values are stored with QSettings (Windows: registry, Linux: ~/.config, macOS: plist), and saved as soon as
//  a field is changed. The IP address and the logfile settings are used the next time the program connects.
//
//  - The IP address of the Lenz LAN/USB interface.
//  - The directory with the saved settings of the signals (see SignalStore). Used immediately.
//  - The settings for the logfile of the XpressNet library. The QSettings keys have the same names as the attributes
//    of the library.
//  - The language. As long as the user has not chosen a language, the language of the system is used.
//

#include "PreferencesDialog.h"
#include "ui_preferencesdialog.h"
#include "FontSizes.h"
#include "SignalStore.h"
#include "XpressNetLogFile.h"
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QLocale>
#include <QMessageBox>
#include <QSettings>

PreferencesDialog::PreferencesDialog(QWidget *parent) : QDialog(parent), ui(new Ui::PreferencesDialog)
{
  ui->setupUi(this);
  scaleFontSizes(this);                                   // Only macOS
  // Return in a field should save the value, and not push one of the buttons
  for (QPushButton *button : findChildren<QPushButton *>()) button->setAutoDefault(false);
  QSettings settings("Programmer Formsignal-POM", "Settings");
  ui->ipAddress->setText(settings.value("IpAddressForSending").toString());
  ui->dataDirectory->setText(QDir::toNativeSeparators(settings.value("DataDirectory").toString()));
  ui->logErrors->setChecked(settings.value("LogErrors").toBool());
  ui->logWarnings->setChecked(settings.value("LogWarnings").toBool());
  ui->logHexMessages->setChecked(settings.value("LogHexMessages").toBool());
  ui->logDetails->setChecked(settings.value("LogDetails").toBool());
  ui->logDirectory->setText(QDir::toNativeSeparators(settings.value("LogDirectory").toString()));
  ui->comboLanguage->addItem("English", "en");
  ui->comboLanguage->addItem("Deutsch", "de");
  ui->comboLanguage->addItem("Nederlands", "nl");
  ui->comboLanguage->setCurrentIndex(ui->comboLanguage->findData(language()));
  showDataFileName();
  showLogFileName();
  connect(ui->ipAddress, &QLineEdit::editingFinished, this, &PreferencesDialog::saveSettings);
  connect(ui->dataDirectory, &QLineEdit::editingFinished, this, [this]() {setDataDirectory(ui->dataDirectory->text());});
  connect(ui->chooseDataDirectory, &QPushButton::clicked, this, &PreferencesDialog::chooseDataDirectory);
  connect(ui->defaultDataDirectory, &QPushButton::clicked, this, [this]() {setDataDirectory(QString());});
  connect(ui->logErrors, &QCheckBox::toggled, this, &PreferencesDialog::saveSettings);
  connect(ui->logWarnings, &QCheckBox::toggled, this, &PreferencesDialog::saveSettings);
  connect(ui->logHexMessages, &QCheckBox::toggled, this, &PreferencesDialog::saveSettings);
  connect(ui->logDetails, &QCheckBox::toggled, this, &PreferencesDialog::saveSettings);
  connect(ui->logDirectory, &QLineEdit::editingFinished, this, &PreferencesDialog::saveSettings);
  connect(ui->chooseLogDirectory, &QPushButton::clicked, this, &PreferencesDialog::chooseLogDirectory);
  connect(ui->defaultLogDirectory, &QPushButton::clicked, this, &PreferencesDialog::defaultLogDirectory);
  connect(ui->comboLanguage, &QComboBox::activated, this, [this]() {
    QSettings settings("Programmer Formsignal-POM", "Settings");
    settings.setValue("Language", ui->comboLanguage->currentData().toString());
  });
}

PreferencesDialog::~PreferencesDialog()
{
  delete ui;
}

void PreferencesDialog::saveSettings()
{
  QSettings settings("Programmer Formsignal-POM", "Settings");
  settings.setValue("IpAddressForSending", ui->ipAddress->text().trimmed());
  settings.setValue("LogErrors", ui->logErrors->isChecked());
  settings.setValue("LogWarnings", ui->logWarnings->isChecked());
  settings.setValue("LogHexMessages", ui->logHexMessages->isChecked());
  settings.setValue("LogDetails", ui->logDetails->isChecked());
  // The directory is stored with '/' as separator
  settings.setValue("LogDirectory", QDir::fromNativeSeparators(ui->logDirectory->text().trimmed()));
  showLogFileName();
}

void PreferencesDialog::checkPreferences()
{
  // Check if all preferences exist. If not, create them with their default value.
  QSettings settings("Programmer Formsignal-POM", "Settings");
  if (!settings.contains("IpAddressForSending")) settings.setValue("IpAddressForSending", "192.168.24.212");
  if (!settings.contains("DataDirectory")) settings.setValue("DataDirectory", "");
  if (!settings.contains("LogErrors")) settings.setValue("LogErrors", true);
  if (!settings.contains("LogWarnings")) settings.setValue("LogWarnings", true);
  if (!settings.contains("LogHexMessages")) settings.setValue("LogHexMessages", false);
  if (!settings.contains("LogDetails")) settings.setValue("LogDetails", false);
  if (!settings.contains("LogDirectory")) settings.setValue("LogDirectory", "");
}

QString PreferencesDialog::language()
{
  QSettings settings("Programmer Formsignal-POM", "Settings");
  QString code = settings.value("Language").toString();
  if (code.isEmpty()) code = QLocale::system().name().left(2);
  return ((code == "de") || (code == "nl")) ? code : QString("en");
}


// ****************************************************************************************************************************************************
// ***************************************************** DIRECTORY WITH THE SAVED SETTINGS OF THE SIGNALS *********************************************
// ****************************************************************************************************************************************************
void PreferencesDialog::setDataDirectory(const QString &directory)
{
  QSettings settings("Programmer Formsignal-POM", "Settings");
  QString oldDirectory = settings.value("DataDirectory").toString();
  QString newDirectory = QDir::fromNativeSeparators(directory.trimmed());
  if (newDirectory == oldDirectory) {
    ui->dataDirectory->setText(QDir::toNativeSeparators(oldDirectory));
    return;
  }
  // An empty directory is the default directory. Another directory must exist
  if (!newDirectory.isEmpty() && !QDir(newDirectory).exists()) {
    ui->dataDirectory->setText(QDir::toNativeSeparators(oldDirectory));
    QMessageBox::warning(this, windowTitle(), tr("The directory does not exist:\n%1").arg(QDir::toNativeSeparators(newDirectory)));
    return;
  }
  if (!SignalStore::changeDirectory(oldDirectory, newDirectory)) {
    ui->dataDirectory->setText(QDir::toNativeSeparators(oldDirectory));
    QMessageBox::warning(this, windowTitle(), tr("The saved settings could not be copied to:\n%1").arg(QDir::toNativeSeparators(newDirectory)));
    return;
  }
  settings.setValue("DataDirectory", newDirectory);
  ui->dataDirectory->setText(QDir::toNativeSeparators(newDirectory));
  showDataFileName();
  emit dataDirectoryChanged();
}

void PreferencesDialog::chooseDataDirectory()
{
  QString start = QFileInfo(SignalStore::fileName()).absolutePath();
  QString directory = QFileDialog::getExistingDirectory(this, tr("Directory for the saved settings"), start);
  if (!directory.isEmpty()) setDataDirectory(directory);
}

void PreferencesDialog::showDataFileName()
{
  ui->dataFileName->setText(tr("File: %1").arg(QDir::toNativeSeparators(SignalStore::fileName())));
}


// ****************************************************************************************************************************************************
// **************************************************************** LOGFILE SETTINGS ******************************************************************
// ****************************************************************************************************************************************************
QString PreferencesDialog::logFileNameFor(const QString &directory)
{
  // The name of the logfile is determined by the library itself. A LogFileClass object starts with the default
  // directory; setLogDirectory does nothing if the directory is empty, and keeps the default directory if the
  // directory can not be created. The constructor and setLogDirectory do not use the XpressNet object (parent),
  // so nullptr may be used. Like the library, this creates the directory if it does not exist yet.
  LogFileClass logFile(nullptr);
  logFile.setLogDirectory(QDir::fromNativeSeparators(directory.trimmed()));
  return logFile.logFileName;
}

void PreferencesDialog::showLogFileName()
{
  ui->logFileName->setText(tr("Logfile: %1").arg(QDir::toNativeSeparators(logFileNameFor(ui->logDirectory->text()))));
}

void PreferencesDialog::chooseLogDirectory()
{
  // The dialog starts in the directory of the current logfile
  QString start = QFileInfo(logFileNameFor(ui->logDirectory->text())).absolutePath();
  QString directory = QFileDialog::getExistingDirectory(this, tr("Directory for the logfile"), start);
  if (directory.isEmpty()) return;                        // Cancel
  ui->logDirectory->setText(QDir::toNativeSeparators(directory));
  saveSettings();
}

void PreferencesDialog::defaultLogDirectory()
{
  ui->logDirectory->clear();
  saveSettings();
}
