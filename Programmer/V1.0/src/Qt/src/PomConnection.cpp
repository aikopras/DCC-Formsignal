//
//  PomConnection.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Sends PoM write messages and switch commands to the decoder.
//  The Formsignal decoder listens to the loco address equal to its decoder address + 7000 (6999 if the decoder has no
//  address yet). It has no RS-Bus, so we can not read CVs, or check if the decoder received a message.
//
//  Differences with Programmer GBM-POM:
//  - A single connection, since there are no feedback messages.
//  - Besides PoM write messages also switch commands are sent, to show an aspect and to move the motors to zero.
//  - All requests, including the times to wait for the signal or the decoder, are in a single queue. Each request holds
//    its own address, so the user may select another signal while requests are still waiting.
//  - If something goes wrong, all requests that are still waiting are removed. A function that has been queued with
//    call() is therefore only called if all requests before it have been sent.
//

#include "PomConnection.h"
#include "XpressNet.h"
#include "XpressNetLogFile.h"
#include <QSettings>

// ***************************************************************************************************************************************************
// ****************************************************************** Definitions ********************************************************************
// ***************************************************************************************************************************************************
static const int POM_WRITE_DELAY = 100;      // Delay (msec) between PoM write requests. Gives the decoder time to store the value
static const int SWITCH_ACTIVE_TIME = 100;   // Time (msec) between the activation and deactivation of a switch
static const int SWITCH_DELAY = 200;         // Delay (msec) between switch commands. Larger than SWITCH_ACTIVE_TIME * 1,5


PomConnection::PomConnection(QObject *parent) : QObject(parent)
{
  xpn = nullptr;
  state = Closed;
  inRun = false;
  running = false;
  numberOfWriteCvs = 0;
  timer.setSingleShot(true);
  connect(&timer, &QTimer::timeout, this, [this]() {running = false; startNext();});
}

PomConnection::~PomConnection()
{
  deleteConnection();
}


// ****************************************************************************************************************************************************
// ****************************************************************** CONNECT METHODS *****************************************************************
// ****************************************************************************************************************************************************
void PomConnection::open()
{
  deleteConnection();
  createConnection();
}

void PomConnection::openIfClosed()
{
  if (state == Closed) open();
}

void PomConnection::close()
{
  deleteConnection();
}

void PomConnection::createConnection()
{
  QSettings settings("Programmer Formsignal-POM", "Settings");
  ipAddress = settings.value("IpAddressForSending").toString();
  xpn = new XpressNetClass(this);
  xpn->AccessoryInterval = SWITCH_ACTIVE_TIME;
  // What is logged, and the directory of the logfile, are set via the preferences (see PreferencesDialog).
  // The connection messages are always logged by the library
  xpn->LogErrors = settings.value("LogErrors").toBool();
  xpn->LogWarnings = settings.value("LogWarnings").toBool();
  xpn->LogHexMessages = settings.value("LogHexMessages").toBool();
  xpn->LogDetails = settings.value("LogDetails").toBool();
  QString logDirectory = settings.value("LogDirectory").toString();
  if (!logDirectory.isEmpty()) {
    xpn->Logfile->setLogDirectory(logDirectory);
    // The constructor of XpressNetClass checked the logfile in the default directory only. Do the same for this
    // directory: rotate the logfiles if needed, and write an empty line to indicate a restart
    xpn->Logfile->OpenLogfile();
  }
  connect(xpn, &XpressNetClass::InterfaceConnected, this, [this]() {
    state = Connected;
    showConnected();
    if (queue.isEmpty()) emit busy(false);
    else timer.start(0);                                  // Requests have been queued while connecting
  });
  // The connection is lost. The XpressNet object is not deleted here, since we are called by that object
  auto connectionLost = [this](const QString &reason) {
    bool wasConnected = (state == Connected);
    state = Closed;
    abortRun((wasConnected ? tr("Connection to Lenz interface %1 lost (%2)") : tr("Could not connect to Lenz interface %1 (%2)"))
             .arg(ipAddress, reason));
  };
  connect(xpn, &XpressNetClass::TcpError, this, connectionLost);
  connect(xpn, &XpressNetClass::TcpClosedByRemoteHost, this, [connectionLost]() {connectionLost(tr("closed by the interface"));});
  connect(xpn, &XpressNetClass::SendError, this, [this](quint8, QString Description) {
    abortRun(tr("Lenz interface: %1").arg(Description));
  });
  connect(xpn, &XpressNetClass::InterfaceNichtAdressiert, this, [this]() {
    emit generalStatus(tr("Command station no longer connects to interface"));
  });
  connect(xpn, &XpressNetClass::InterfaceWiederAdressiert, this, &PomConnection::showConnected);
  connect(xpn, &XpressNetClass::NotAus, this, [this]() {emit generalStatus(tr("The track power is switched off"));});
  connect(xpn, &XpressNetClass::AllesAn, this, &PomConnection::showConnected);
  // Command stations with software version 3.8 or higher support switch addresses up to 2048, older ones up to 1024
  // (the same check as in XpressNetClass::CmdSwitchInfoRequest)
  connect(xpn, &XpressNetClass::ZentraleVersion, this, [this](QString Version) {
    emit maxSwitchAddress((Version.toDouble() < 3.8) ? 1024 : 2048);
  });
  state = Connecting;
  emit busy(true);
  xpn->CmdConnectTcp(ipAddress);
}

void PomConnection::deleteConnection()
{
  timer.stop();
  queue.clear();
  running = false;
  inRun = false;
  delete xpn;                                             // The destructor closes the TCP connection
  xpn = nullptr;
  state = Closed;
}

void PomConnection::showConnected()
{
  if (state == Connected) emit generalStatus(tr("Connected to Lenz interface %1").arg(ipAddress));
}


// ****************************************************************************************************************************************************
// ***************************************************** REQUESTS ARE QUEUED BEFORE TRANSMISSION ******************************************************
// ****************************************************************************************************************************************************
void PomConnection::writeCv(int pomAddress, int cvNumber, uint8_t cvValue)
{
  enqueue({WriteCv, pomAddress, cvNumber, cvValue, nullptr});
}

void PomConnection::setSwitch(int switchAddress, bool position)
{
  enqueue({SetSwitch, switchAddress, 0, position ? 1 : 0, nullptr});
}

void PomConnection::wait(int milliseconds)
{
  enqueue({Wait, 0, 0, milliseconds, nullptr});
}

void PomConnection::call(std::function<void()> function)
{
  enqueue({Call, 0, 0, 0, function});
}

void PomConnection::enqueue(const Request &request)
{
  // Without a connection nothing can be sent. The status line already tells what is wrong
  if (state == Closed) return;
  queue.enqueue(request);
  // The first request is sent via the timer, thus after the caller has queued all its requests. If sending fails,
  // abortRun can therefore remove the complete series
  if ((state == Connected) && !running && !timer.isActive()) timer.start(0);
}

bool PomConnection::isIdle() const
{
  return !running && queue.isEmpty();
}

void PomConnection::startNext()
{
  if (running || (state != Connected)) return;            // InterfaceConnected calls startNext again
  if (queue.isEmpty()) {finishRun(); return;}
  if (!inRun) {
    // First request of a series: clear the status line
    inRun = true;
    numberOfWriteCvs = 0;
    emit sendStatus("");
    emit busy(true);
  }
  Request request = queue.dequeue();
  running = true;
  // The timer is started first: if sending fails, abortRun stops it again
  switch (request.type) {
    case WriteCv:
      timer.start(POM_WRITE_DELAY);
      numberOfWriteCvs++;
      emit sendStatus(tr("PoM write message sent: CV=%1 Value=%2").arg(request.cvNumber).arg(request.value));
      xpn->CmdPomWrite(request.address, request.cvNumber, request.value);
      break;
    case SetSwitch:
      timer.start(SWITCH_DELAY);
      xpn->CmdAccessoryAuto(request.address, request.value);
      break;
    case Wait:
      timer.start(request.value);
      break;
    case Call:
      timer.start(0);
      request.function();
      break;
  }
}

void PomConnection::finishRun()
{
  if (!inRun) return;
  inRun = false;
  if (numberOfWriteCvs > 0) emit sendStatus(tr("Number of transmitted PoM write messages: %1").arg(numberOfWriteCvs));
  emit busy(false);
}

void PomConnection::abortRun(const QString &reason)
{
  timer.stop();
  queue.clear();
  running = false;
  inRun = false;
  emit generalStatus(reason);
  emit sendStatus("");
  emit busy(false);
}
