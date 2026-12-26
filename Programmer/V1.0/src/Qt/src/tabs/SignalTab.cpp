//
//  SignalTab.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The SIGNAL tab: how the arms move, and the brightness of the lamp. The red (Hp0) and the green LED (Hp1 and Hp2) may
//  differ in brightness, thus each has its own slider
//

#include "SignalTab.h"
#include "ui_signaltab.h"
#include "MainWindow.h"
#include "DccDecoder.h"
#include "CvNames.h"

static const QList<int> tabCvs = {CV::Speed, CV::Scenario, CV::LampMaxHp0, CV::LampMaxHp1};

SignalTab::SignalTab(MainWindow *mainWindow) : DecoderTab(mainWindow), ui(new Ui::SignalTab)
{
  ui->setupUi(this);
  connect(ui->comboMovement, &QComboBox::activated, this, &SignalTab::valueChanged);
  connect(ui->speedSlider, &QSlider::valueChanged, this, &SignalTab::valueChanged);
  connect(ui->lampRedSlider, &QSlider::valueChanged, this, &SignalTab::valueChanged);
  connect(ui->lampGreenSlider, &QSlider::valueChanged, this, &SignalTab::valueChanged);
  connect(ui->buttonHp0, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp0);});
  connect(ui->buttonHp1, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp1);});
  connect(ui->buttonHp2, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp2);});
  connect(ui->buttonSignalTabDefaults, &QPushButton::clicked, this, [this]() {setDefaults(tabCvs);});
  connect(ui->buttonSignalTabSet, &QPushButton::clicked, this, [this]() {this->mainWindow->writeCvs(tabCvs, false);});
}

SignalTab::~SignalTab()
{
  delete ui;
}

void SignalTab::updateTab()
{
  updating = true;
  ui->comboMovement->setCurrentIndex(qBound(1, static_cast<int>(decoder->getCv(CV::Scenario)), 3) - 1);
  ui->speedSlider->setValue(decoder->getCv(CV::Speed));
  ui->lampRedSlider->setValue(decoder->getCv(CV::LampMaxHp0));
  ui->lampGreenSlider->setValue(decoder->getCv(CV::LampMaxHp1));
  updating = false;
  setButtonRed(ui->buttonSignalTabSet, tabCvs);
  setEnabled(decoder->hasAddress());
  ui->buttonHp1->setEnabled(decoder->signalType != CoupledArms);
  ui->buttonHp2->setEnabled(decoder->signalType != OneArm);
}

void SignalTab::valueChanged()
{
  if (updating) return;
  decoder->setCv(CV::Scenario, ui->comboMovement->currentIndex() + 1);
  decoder->setCv(CV::Speed, ui->speedSlider->value());
  decoder->setCv(CV::LampMaxHp0, ui->lampRedSlider->value());
  decoder->setCv(CV::LampMaxHp1, ui->lampGreenSlider->value());
  setButtonRed(ui->buttonSignalTabSet, tabCvs);
}
