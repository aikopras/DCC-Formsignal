//
//  OverviewTab.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 26-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See OverviewTab.cpp
//

#ifndef OVERVIEWTAB_H
#define OVERVIEWTAB_H

#include "DecoderTab.h"

namespace Ui { class OverviewTab; }

class OverviewTab : public DecoderTab
{
  Q_OBJECT

public:
  explicit OverviewTab(MainWindow *mainWindow);
  ~OverviewTab() override;
  void updateTab() override;

protected:
  void showEvent(QShowEvent *event) override;

private:
  Ui::OverviewTab *ui;
  void deletePushed(int decoderAddress);
};

#endif // OVERVIEWTAB_H
