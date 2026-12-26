//
//  OtherTab.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See OtherTab.cpp
//

#ifndef OTHERTAB_H
#define OTHERTAB_H

#include "DecoderTab.h"

namespace Ui { class OtherTab; }

class OtherTab : public DecoderTab
{
  Q_OBJECT

public:
  explicit OtherTab(MainWindow *mainWindow);
  ~OtherTab() override;
  void updateTab() override;

private:
  Ui::OtherTab *ui;
  void valueChanged();
};

#endif // OTHERTAB_H
