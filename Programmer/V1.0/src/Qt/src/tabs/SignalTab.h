//
//  SignalTab.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See SignalTab.cpp
//

#ifndef SIGNALTAB_H
#define SIGNALTAB_H

#include "DecoderTab.h"

namespace Ui { class SignalTab; }

class SignalTab : public DecoderTab
{
  Q_OBJECT

public:
  explicit SignalTab(MainWindow *mainWindow);
  ~SignalTab() override;
  void updateTab() override;

private:
  Ui::SignalTab *ui;
  void valueChanged();
};

#endif // SIGNALTAB_H
