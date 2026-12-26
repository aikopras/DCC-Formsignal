//
//  InstallTab.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See InstallTab.cpp
//

#ifndef INSTALLTAB_H
#define INSTALLTAB_H

#include "DecoderTab.h"

namespace Ui { class InstallTab; }

class InstallTab : public DecoderTab
{
  Q_OBJECT

public:
  explicit InstallTab(MainWindow *mainWindow);
  ~InstallTab() override;
  void updateTab() override;
  void setMaxSwitchAddress(int address);

private:
  Ui::InstallTab *ui;
  void valueChanged();
  void setAddressPushed();
  void signalTypeChanged(int index);
  void showTexts();                                   // The texts and pictures that depend on the type of signal
};

#endif // INSTALLTAB_H
