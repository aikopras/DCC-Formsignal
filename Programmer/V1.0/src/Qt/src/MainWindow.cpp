//
//  MainWindow.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The main window: the address of the signal, LED ON and RESTART, the status lines and the tabs.
//  Differences with Programmer GBM-POM:
//  - The decoder can not be read. The values that are shown, are the values that were written with this program
//    before (see SignalStore), or else the default values of the decoder.
//  - The signal is selected via its (first) switch address, instead of its RS-Bus address.
//  - Before CVs are written, the arms are moved to Hp0. The decoder uses most CVs only after a restart, and it would
//    lose the position of the arms if the stroke changes while they are at 45 degrees.
//

#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "PomConnection.h"
#include "PreferencesDialog.h"
#include "SignalStore.h"
#include "FontSizes.h"
#include "HelpWindow.h"
#include "CvNames.h"
#include "InstallTab.h"
#include "SignalTab.h"
#include "OtherTab.h"
#include "OverviewTab.h"
#include <QIntValidator>
#include <QLocale>
#include <QMenuBar>
#include <QMessageBox>
#include <QSettings>
#include <QTabBar>

static const int RESTART_TIME = 1500;                     // Time (msec) the decoder needs to restart, with margin
static const int NEW_DECODER_POM_ADDRESS = 6999;          // Loco address of a decoder that has no address yet
static const int MAX_DECODER_ADDRESS = 510;               // CV1 and CV9 have 6 + 3 bits, and contain the address + 1

// ****************************************************************************************************************************************************
// ****************************************************************** INITIALISATION ******************************************************************
// ****************************************************************************************************************************************************
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
  ui->setupUi(this);
  setWindowTitle("Programmer Formsignal-POM");
  preferencesDialog = nullptr;
  helpWindow = nullptr;
  // Step 1: preferences. Create them if they do not exist
  PreferencesDialog::checkPreferences();
  // Step 2: pomConnection
  pomConnection = new PomConnection(this);
  connect(pomConnection, &PomConnection::generalStatus, ui->connectionStatus, &QLabel::setText);
  connect(pomConnection, &PomConnection::sendStatus, ui->sendStatus, &QLabel::setText);
  connect(pomConnection, &PomConnection::busy, this, [this](bool active) {
    ui->progressIndicator->setVisible(active);
    if (!active) enableControls(true);
  });
  ui->progressIndicator->setVisible(false);
  // Step 3: UI
  ui->ledOn->setCheckable(true);
  connect(ui->address, &QLineEdit::editingFinished, this, &MainWindow::takeDecoderAddress);
  connect(ui->ledOn, &QPushButton::clicked, this, &MainWindow::ledOnPushed);
  connect(ui->buttonRestart, &QPushButton::clicked, this, &MainWindow::restartPushed);
  createMenus();
  addTabs();
  scaleFontSizes(this);                                   // Only macOS
  // Command stations with software version 3.8 or higher support switch addresses up to 2048, older ones up to 1024
  setMaxSwitchAddress(1024);
  connect(pomConnection, &PomConnection::maxSwitchAddress, this, &MainWindow::setMaxSwitchAddress);
  setFixedSize(width(), height() + menuBar()->sizeHint().height());   // The .ui size excludes the menu bar
  // Step 4: open the TCP connection, and show the signal that was used last
  pomConnection->open();
  QSettings settings("Programmer Formsignal-POM", "Settings");
  selectDecoder(settings.value("LastDecoderAddress", -1).toInt());
}

MainWindow::~MainWindow()
{
  pomConnection->close();
  delete ui;
}

void MainWindow::createMenus()
{
  // On macOS Qt moves Preferences, Quit and About to the application menu
  QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
  QAction *preferencesAction = fileMenu->addAction(tr("Preferences..."), this, &MainWindow::showPreferences);
  preferencesAction->setMenuRole(QAction::PreferencesRole);
  preferencesAction->setShortcut(QKeySequence::Preferences);
  fileMenu->addSeparator();
  QAction *quitAction = fileMenu->addAction(tr("Quit"), this, &QWidget::close);
  quitAction->setMenuRole(QAction::QuitRole);
  quitAction->setShortcut(QKeySequence::Quit);
  QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
  QAction *helpAction = helpMenu->addAction(tr("Programmer Formsignal-POM Help"), this, &MainWindow::showHelp);
  helpAction->setShortcut(QKeySequence::HelpContents);
  QAction *aboutAction = helpMenu->addAction(tr("About Programmer Formsignal-POM"), this, &MainWindow::showAbout);
  aboutAction->setMenuRole(QAction::AboutRole);
}

void MainWindow::addTabs()
{
  installTab = new InstallTab(this);
  tabs.append(installTab);
  tabs.append(new SignalTab(this));
  tabs.append(new OtherTab(this));
  tabs.append(new OverviewTab(this));
  const QStringList names = {tr("Installation"), tr("Signal"), tr("Other"), tr("Overview")};
  for (int i = 0; i < tabs.size(); i++) ui->windowTabs->addTab(tabs[i], names[i]);
  // Bold texts for the tab names and all buttons (the standard Windows font looks rather thin)
  QFont font = ui->windowTabs->tabBar()->font();
  font.setBold(true);
  ui->windowTabs->tabBar()->setFont(font);
  for (QPushButton *button : findChildren<QPushButton *>()) {
    font = button->font();
    font.setBold(true);
    button->setFont(font);
  }
}

void MainWindow::updateTabs()
{
  updateMainWindow();
  for (DecoderTab *tab : tabs) tab->updateTab();
}

void MainWindow::updateMainWindow()
{
  bool selected = dccDecoder.hasAddress();
  int first = dccDecoder.firstOutput();
  ui->address->setText(selected ? QString::number(first) : QString());
  ui->decoderAddress->setText(selected ? QString::number(dccDecoder.decoderAddress) : QString());
  ui->pomAddress->setText(selected ? QString::number(dccDecoder.pomAddress()) : QString());
  ui->outputs->setText(selected ? QString("%1..%2").arg(first).arg(first + 3) : QString());
  ui->lastSet->setText(selected ? lastSetText(dccDecoder) : QString());
  ui->ledOn->setEnabled(selected);
  ui->buttonRestart->setEnabled(selected);
}

QString MainWindow::lastSetText(const DccDecoder &target)
{
  return target.lastSet.isValid() ? QLocale().toString(target.lastSet, "dd-MM-yyyy HH:mm") : tr("Not yet set");
}

void MainWindow::setMaxSwitchAddress(int address)
{
  int maximum = qMin(address, MAX_DECODER_ADDRESS * 4 + 4);
  delete ui->address->validator();
  ui->address->setValidator(new QIntValidator(1, maximum, ui->address));
  ui->addressRange->setText(QString("1..%1").arg(maximum));
  installTab->setMaxSwitchAddress(maximum);
}


// ****************************************************************************************************************************************************
// ******************************************************************* SELECT A SIGNAL ****************************************************************
// ****************************************************************************************************************************************************
void MainWindow::takeDecoderAddress()
{
  // All four switch addresses of a decoder are accepted. Empty field: no signal is selected
  int address = ui->address->text().toInt();
  chooseDecoder((address < 1) ? -1 : (address - 1) / 4);
}

void MainWindow::chooseDecoder(int newDecoderAddress)
{
  pomConnection->openIfClosed();                          // Reconnect if the Lenz interface was not available before
  if (newDecoderAddress == dccDecoder.decoderAddress) {
    updateMainWindow();                                   // Shows the first switch address
    return;
  }
  selectDecoder(newDecoderAddress);
}

void MainWindow::selectDecoder(int decoderAddress)
{
  dccDecoder.decoderAddress = ((decoderAddress >= 0) && (decoderAddress <= MAX_DECODER_ADDRESS)) ? decoderAddress : -1;
  SignalStore::load(&dccDecoder);
  sinceMovement.invalidate();
  ui->ledOn->setChecked(false);
  ui->ledOn->setStyleSheet("");
  updateTabs();
  QSettings settings("Programmer Formsignal-POM", "Settings");
  settings.setValue("LastDecoderAddress", dccDecoder.decoderAddress);
  if (!SignalStore::isAvailable())
    ui->sendStatus->setText(tr("The directory with the saved settings is not available: see Preferences"));
}

void MainWindow::setSignalType(int type)
{
  dccDecoder.signalType = type;
  // Stored immediately, since there is nothing to write into the decoder
  if (!SignalStore::save(&dccDecoder)) ui->sendStatus->setText(tr("The settings could not be saved: see Preferences"));
  updateTabs();
}

void MainWindow::deleteStoredSettings(int decoderAddress)
{
  if (!SignalStore::remove(decoderAddress)) ui->sendStatus->setText(tr("The settings could not be deleted: see Preferences"));
  // If the selected signal has been deleted, the tabs show the default values again. Otherwise values that have been
  // changed, but not yet written, are kept
  if (decoderAddress == dccDecoder.decoderAddress) selectDecoder(decoderAddress);
  else updateTabs();
}


// ****************************************************************************************************************************************************
// *************************************************************** REQUESTS TO THE DECODER ************************************************************
// ****************************************************************************************************************************************************
bool MainWindow::startSeries()
{
  // The controls are disabled till the series is completed, or has been aborted (signal busy of PomConnection)
  pomConnection->openIfClosed();
  if (pomConnection->isClosed()) return false;
  enableControls(false);
  return true;
}

void MainWindow::enableControls(bool enable)
{
  ui->address->setEnabled(enable);
  ui->windowTabs->setEnabled(enable);
  ui->ledOn->setEnabled(enable && dccDecoder.hasAddress());
  ui->buttonRestart->setEnabled(enable && dccDecoder.hasAddress());
}

void MainWindow::queueAspect(const DccDecoder &target, Aspect aspect)
{
  // Output 1 is Hp1, output 2 is Hp2, both off is Hp0. We always set both outputs, since we do not know their state.
  // The decoder waits 0,5 seconds for further commands, so it does not show the state in between.
  // CV37 (InvertDir) interchanges + and -
  bool inverted = (target.getWrittenCv(CV::InvertDir) != 0);
  pomConnection->setSwitch(target.firstOutput(), (aspect == Aspect::Hp1) != inverted);
  pomConnection->setSwitch(target.firstOutput() + 1, (aspect == Aspect::Hp2) != inverted);
  sinceMovement.start();
}

void MainWindow::queueWaitForMovement(const DccDecoder &target)
{
  // Wait until the last movement is completed. From Hp1 to Hp2 (via Hp0) takes two movements
  if (!sinceMovement.isValid()) return;
  qint64 remaining = 2 * target.movementTime() - sinceMovement.elapsed();
  if (remaining > 0) pomConnection->wait(static_cast<int>(remaining));
}

void MainWindow::showAspect(Aspect aspect)
{
  pomConnection->openIfClosed();
  if (!pomConnection->isClosed()) queueAspect(dccDecoder, aspect);
}

void MainWindow::moveToZeroPoint()
{
  // Switch address 4 drives the motor(s) against the stop, over a distance of the complete stroke. If the slider is
  // further away, once is not enough. Therefore we do this twice. The position (- or +) has no meaning, but the
  // decoder ignores a command that is equal to the previous one
  if (!startSeries()) return;
  queueWaitForMovement(dccDecoder);
  pomConnection->setSwitch(dccDecoder.firstOutput() + 3, true);
  pomConnection->wait(dccDecoder.movementTime());
  pomConnection->setSwitch(dccDecoder.firstOutput() + 3, false);
  pomConnection->wait(dccDecoder.movementTime());
}

void MainWindow::writeCvs(const QList<int> &cvs, bool showResult)
{
  if (!startSeries()) return;
  // Step 1: move the arms to Hp0, using the settings that are still in the decoder
  queueWaitForMovement(dccDecoder);
  queueAspect(dccDecoder, Aspect::Hp0);
  pomConnection->wait(dccDecoder.movementTime());
  // Step 2: write all CVs of the tab, also those that did not change. This also corrects CVs that were changed
  // without this program
  DccDecoder target = dccDecoder;
  for (int number : cvs) {
    pomConnection->writeCv(target.pomAddress(), number, target.getCv(number));
    target.setWrittenCv(number, target.getCv(number));
  }
  // Step 3: restart the decoder, since it reads most CVs only at startup
  pomConnection->writeCv(target.pomAddress(), CV::Restart, 1);
  pomConnection->wait(RESTART_TIME);
  // Step 4: everything has been sent. Save the values, and show the result
  pomConnection->call([this, target, showResult]() mutable {
    target.lastSet = QDateTime::currentDateTime();
    dccDecoder = target;
    sinceMovement.invalidate();
    updateTabs();
    enableControls(false);                                // updateTabs enables LED ON and RESTART
    if (!SignalStore::save(&dccDecoder)) QMessageBox::warning(this, "Programmer Formsignal-POM",
      tr("The decoder has been set, but the settings could not be saved in:\n%1").arg(SignalStore::fileName()));
    if (showResult) queueAspect(dccDecoder, (dccDecoder.signalType == OneArm) ? Aspect::Hp1 : Aspect::Hp2);
  });
}

void MainWindow::initialiseDecoder(int newDecoderAddress)
{
  // The decoder adds one to its address, since the value 0 is not used in CV1
  if (!startSeries()) return;
  int value = newDecoderAddress + 1;
  pomConnection->writeCv(NEW_DECODER_POM_ADDRESS, CV::myAddrL, value & 0x3F);
  pomConnection->writeCv(NEW_DECODER_POM_ADDRESS, CV::myAddrH, (value >> 6) & 0x07);
  pomConnection->writeCv(NEW_DECODER_POM_ADDRESS, CV::Restart, 1);
  pomConnection->wait(RESTART_TIME);
  pomConnection->call([this, newDecoderAddress]() {
    // What was saved for this address belonged to another decoder. A new decoder has the default values
    SignalStore::remove(newDecoderAddress);
    selectDecoder(newDecoderAddress);
    enableControls(false);
  });
}

void MainWindow::ledOnPushed(bool checked)
{
  pomConnection->openIfClosed();
  pomConnection->writeCv(dccDecoder.pomAddress(), CV::Search, checked ? 1 : 0);
  ui->ledOn->setStyleSheet(checked ? "color: red" : "");
}

void MainWindow::restartPushed()
{
  if (!startSeries()) return;
  queueWaitForMovement(dccDecoder);
  pomConnection->writeCv(dccDecoder.pomAddress(), CV::Restart, 1);
  pomConnection->wait(RESTART_TIME);
  ui->ledOn->setChecked(false);                           // After a restart the LED no longer flashes
  ui->ledOn->setStyleSheet("");
}


// ****************************************************************************************************************************************************
// ******************************************************************** MENUS *************************************************************************
// ****************************************************************************************************************************************************
void MainWindow::showPreferences()
{
  if (preferencesDialog == nullptr) {
    preferencesDialog = new PreferencesDialog(this);
    connect(preferencesDialog, &PreferencesDialog::dataDirectoryChanged, this, &MainWindow::reloadSettings);
  }
  preferencesDialog->show();
  preferencesDialog->raise();
}

void MainWindow::reloadSettings()
{
  selectDecoder(dccDecoder.decoderAddress);
}

void MainWindow::showHelp()
{
  if (helpWindow == nullptr) helpWindow = new HelpWindow(this);
  helpWindow->show();
  helpWindow->raise();
}

void MainWindow::showAbout()
{
  QMessageBox::about(this, tr("About Programmer Formsignal-POM"),
    "<b>Programmer Formsignal-POM</b><br>" + tr("Version %1").arg(QString(APP_VERSION)) + "<br><br>"
    + tr("Installs and sets my decoder for semaphore signals via PoM, using a Lenz LAN/USB interface (23151).") + "<br><br>"
    + tr("Qt version: %1").arg(QString(qVersion())) + "<br><br>"
    "Copyright (c) 2026 by Aiko Pras");
}
