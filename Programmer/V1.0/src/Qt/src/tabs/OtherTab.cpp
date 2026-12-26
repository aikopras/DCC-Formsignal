//
//  OtherTab.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The OTHER tab: settings that normally need not be changed
//

#include "OtherTab.h"
#include "ui_othertab.h"
#include "MainWindow.h"
#include "DccDecoder.h"
#include "CvNames.h"

static const QList<int> tabCvs = {CV::ExtraSteps, CV::StepDelay, CV::PowerOnBefore, CV::PowerOffAfter, CV::PowerWhenIdle, CV::InvertDir};

OtherTab::OtherTab(MainWindow *mainWindow) : DecoderTab(mainWindow), ui(new Ui::OtherTab)
{
  ui->setupUi(this);
  for (QSpinBox *spinBox : {ui->extraSteps, ui->stepDelay, ui->powerOnBefore, ui->powerOffAfter})
    connect(spinBox, &QSpinBox::valueChanged, this, &OtherTab::valueChanged);
  connect(ui->powerWhenIdle, &QCheckBox::toggled, this, &OtherTab::valueChanged);
  connect(ui->invertDir, &QCheckBox::toggled, this, &OtherTab::valueChanged);
  connect(ui->buttonOtherTabDefaults, &QPushButton::clicked, this, [this]() {setDefaults(tabCvs);});
  connect(ui->buttonOtherTabSet, &QPushButton::clicked, this, [this]() {this->mainWindow->writeCvs(tabCvs, false);});
}

OtherTab::~OtherTab()
{
  delete ui;
}

void OtherTab::updateTab()
{
  updating = true;
  ui->extraSteps->setValue(decoder->getCv(CV::ExtraSteps));
  ui->stepDelay->setValue(decoder->getCv(CV::StepDelay));
  ui->powerOnBefore->setValue(decoder->getCv(CV::PowerOnBefore));
  ui->powerOffAfter->setValue(decoder->getCv(CV::PowerOffAfter));
  ui->powerWhenIdle->setChecked(decoder->getCv(CV::PowerWhenIdle) != 0);
  ui->invertDir->setChecked(decoder->getCv(CV::InvertDir) != 0);
  updating = false;
  setButtonRed(ui->buttonOtherTabSet, tabCvs);
  setEnabled(decoder->hasAddress());
}

void OtherTab::valueChanged()
{
  if (updating) return;
  decoder->setCv(CV::ExtraSteps, ui->extraSteps->value());
  decoder->setCv(CV::StepDelay, ui->stepDelay->value());
  decoder->setCv(CV::PowerOnBefore, ui->powerOnBefore->value());
  decoder->setCv(CV::PowerOffAfter, ui->powerOffAfter->value());
  decoder->setCv(CV::PowerWhenIdle, ui->powerWhenIdle->isChecked() ? 1 : 0);
  decoder->setCv(CV::InvertDir, ui->invertDir->isChecked() ? 1 : 0);
  setButtonRed(ui->buttonOtherTabSet, tabCvs);
}
