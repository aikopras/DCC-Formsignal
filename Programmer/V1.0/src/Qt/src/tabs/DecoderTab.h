//
//  DecoderTab.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Base class of all tabs. Each tab has its own .ui file and its own class.
//

#ifndef DECODERTAB_H
#define DECODERTAB_H

#include <QWidget>

class MainWindow;
class DccDecoder;
class QPushButton;

class DecoderTab : public QWidget
{
  Q_OBJECT

public:
  explicit DecoderTab(MainWindow *mainWindow, QWidget *parent = nullptr);
  virtual void updateTab() {}                         // Shows the current CV values

protected:
  MainWindow *mainWindow;
  DccDecoder *decoder;
  bool updating;                                      // updateTab is busy: the user did not change anything
  void setButtonRed(QPushButton *button, const QList<int> &cvs);   // Red: values that are not yet in the decoder
  void setDefaults(const QList<int> &cvs);            // Shows the default values; these are not yet written
};

#endif // DECODERTAB_H
