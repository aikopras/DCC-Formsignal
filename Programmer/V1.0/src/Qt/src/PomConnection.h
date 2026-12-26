//
//  PomConnection.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See PomConnection.cpp
//

#ifndef POMCONNECTION_H
#define POMCONNECTION_H

#include <QObject>
#include <QQueue>
#include <QTimer>
#include <cstdint>
#include <functional>

class XpressNetClass;

class PomConnection : public QObject
{
  Q_OBJECT

public:
  explicit PomConnection(QObject *parent = nullptr);
  ~PomConnection() override;

  void open();                            // Opens the connection, with the IP address of the preferences
  void openIfClosed();
  void close();
  // The requests below are queued, and performed one after the other
  void writeCv(int pomAddress, int cvNumber, uint8_t cvValue);
  void setSwitch(int switchAddress, bool position);   // position: false = -, true = +
  void wait(int milliseconds);            // Wait before the next request is performed
  void call(std::function<void()> function);          // Called once all previous requests have been performed
  bool isIdle() const;                    // Nothing queued and nothing being sent
  bool isClosed() const {return state == Closed;}

signals:
  void generalStatus(const QString &text);
  void sendStatus(const QString &text);
  void busy(bool active);
  void maxSwitchAddress(int address);     // 1024 or 2048, depending on the software version of the command station

private:
  enum RequestType {WriteCv, SetSwitch, Wait, Call};
  struct Request {
    RequestType type;
    int address;                          // WriteCv: loco address. SetSwitch: switch address
    int cvNumber;                         // WriteCv only
    int value;                            // WriteCv: CV value. SetSwitch: position. Wait: milliseconds
    std::function<void()> function;       // Call only
  };

  XpressNetClass *xpn;
  enum ConnectionState {Closed, Connecting, Connected};
  ConnectionState state;
  QString ipAddress;
  QQueue<Request> queue;
  bool inRun;                             // A series of requests is being performed (for the status lines)
  bool running;                           // A request is being performed
  QTimer timer;                           // The time till the next request
  int numberOfWriteCvs;

  void createConnection();
  void deleteConnection();
  void enqueue(const Request &request);
  void startNext();
  void finishRun();
  void abortRun(const QString &reason);
  void showConnected();
};

#endif // POMCONNECTION_H
