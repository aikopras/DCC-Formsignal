//
//  InstallTab.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The INSTALLATION tab: everything that has to be done once, in the order in which it has to be done.
//  1. The DCC address, for a new decoder.
//  2. Fasten the wire. The motor is first moved to its zero point; the arm(s) should then show Hp0.
//  3. Adjust the stroke of the motor, such that the arm(s) stand at 45 degrees.
//  4. Test.
//  The texts, the pictures and the test buttons depend on the type of signal.
//

#include "InstallTab.h"
#include "ui_installtab.h"
#include "MainWindow.h"
#include "DccDecoder.h"
#include "CvNames.h"
#include <QPixmap>
#include <utility>

static const QList<int> tabCvs = {CV::TotalStepsLow, CV::TotalStepsHigh};
static const int STROKE_STEP = 5;                         // The - and + buttons: 5 steps = 0,025 mm
static const int MAX_DECODER_ADDRESS = 510;               // CV1 and CV9 have 6 + 3 bits, and contain the address + 1

InstallTab::InstallTab(MainWindow *mainWindow) : DecoderTab(mainWindow), ui(new Ui::InstallTab)
{
  ui->setupUi(this);
  connect(ui->buttonAddressSet, &QPushButton::clicked, this, &InstallTab::setAddressPushed);
  connect(ui->addressNew, &QSpinBox::editingFinished, this, [this]() {
    // A decoder has four switch addresses; show the first of these
    ui->addressNew->setValue((ui->addressNew->value() - 1) / 4 * 4 + 1);
  });
  connect(ui->comboSignalType, &QComboBox::activated, this, &InstallTab::signalTypeChanged);
  connect(ui->buttonZeroPoint, &QPushButton::clicked, mainWindow, &MainWindow::moveToZeroPoint);
  connect(ui->strokeSlider, &QSlider::valueChanged, this, &InstallTab::valueChanged);
  connect(ui->strokeMinus, &QPushButton::clicked, this, [this]() {ui->strokeSlider->setValue(ui->strokeSlider->value() - STROKE_STEP);});
  connect(ui->strokePlus, &QPushButton::clicked, this, [this]() {ui->strokeSlider->setValue(ui->strokeSlider->value() + STROKE_STEP);});
  connect(ui->buttonInstallTabSet, &QPushButton::clicked, this, [this]() {
    // After writing, the arms move to 45 degrees, to show the result
    this->mainWindow->writeCvs(tabCvs, true);
  });
  connect(ui->buttonHp0, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp0);});
  connect(ui->buttonHp1, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp1);});
  connect(ui->buttonHp2, &QPushButton::clicked, this, [this]() {this->mainWindow->showAspect(Aspect::Hp2);});
}

InstallTab::~InstallTab()
{
  delete ui;
}

void InstallTab::updateTab()
{
  updating = true;
  ui->comboSignalType->setCurrentIndex(decoder->signalType);
  ui->strokeSlider->setValue(decoder->getTotalSteps());
  updating = false;
  showTexts();
  setButtonRed(ui->buttonInstallTabSet, tabCvs);
  // Without an address, only a new decoder can be given an address
  bool enable = decoder->hasAddress();
  for (QWidget *widget : QList<QWidget *>{ui->comboSignalType, ui->buttonZeroPoint, ui->strokeMinus, ui->strokeSlider, ui->strokePlus,
                                          ui->buttonInstallTabSet, ui->buttonHp0, ui->buttonHp1, ui->buttonHp2})
    widget->setEnabled(enable);
}

void InstallTab::showTexts()
{
  int type = decoder->signalType;
  const QString pictures = (type == OneArm) ? ":/one-arm-" : ":/two-arms-";
  for (auto picture : {std::make_pair(ui->pictureHp0, "hp0"), std::make_pair(ui->picture45, "45")}) {
    QPixmap pixmap(pictures + picture.second + ".png");
    pixmap.setDevicePixelRatio(3);                        // The pictures have three times the size of the label
    picture.first->setPixmap(pixmap);
  }
  const QString aspect = (type == OneArm) ? "Hp1" : "Hp2";
  ui->aspect45->setText(aspect);
  ui->textAfterSet->setText(tr("The signal then moves to %1 by itself.").arg(aspect));
  switch (type) {
    case OneArm:
      ui->textLoosen->setText(tr("Loosen the screw on the slider."));
      ui->textZero->setText(tr("Motor to zero point = upper (3D) limiter:"));
      ui->textHold->setText(tr("Put the arm exactly horizontal and hold the wire."));
      ui->textTighten->setText(tr("Tighten the screw."));
      ui->textAdjust->setText(tr("Adjust until the arm is at 45°."));
      ui->textTest->setText(tr("Hp0: arm horizontal. Hp1: arm at 45°."));
      break;
    case CoupledArms:
      ui->textLoosen->setText(tr("Loosen the screw on the slider."));
      ui->textZero->setText(tr("Motor to zero point = upper (3D) limiter:"));
      ui->textHold->setText(tr("Put the upper arm exactly horizontal and hold the wire."));
      ui->textTighten->setText(tr("Tighten the screw."));
      ui->textAdjust->setText(tr("Adjust until both arms are at 45°."));
      ui->textTest->setText(tr("Hp0 and Hp2: see the drawings."));
      break;
    default:
      ui->textLoosen->setText(tr("Loosen the screws on both sliders."));
      ui->textZero->setText(tr("Both motors to their zero point:"));
      ui->textHold->setText(tr("Hold the upper arm horizontal, the lower arm vertical."));
      ui->textTighten->setText(tr("Tighten both screws."));
      ui->textAdjust->setText(tr("Adjust until both arms are at 45° (parallel)."));
      ui->textTest->setText(tr("Hp0 and Hp2: see the drawings. Hp1: only the upper arm at 45°."));
      break;
  }
  // The buttons that are not used by this type of signal are hidden. Hp2 takes the place of Hp1, if that is hidden
  ui->buttonHp1->setVisible(type != CoupledArms);
  ui->buttonHp2->setVisible(type != OneArm);
  int distance = ui->buttonHp1->x() - ui->buttonHp0->x();
  ui->buttonHp2->move(ui->buttonHp1->x() + ((type == CoupledArms) ? 0 : distance), ui->buttonHp2->y());
}

void InstallTab::setMaxSwitchAddress(int address)
{
  ui->addressNew->setMaximum(qMin(address / 4 - 1, MAX_DECODER_ADDRESS) * 4 + 1);
}

void InstallTab::setAddressPushed()
{
  mainWindow->initialiseDecoder((ui->addressNew->value() - 1) / 4);
}

void InstallTab::signalTypeChanged(int index)
{
  // The type of signal is not stored in the decoder, only in the file with the saved settings
  mainWindow->setSignalType(index);
}

void InstallTab::valueChanged()
{
  if (updating) return;
  decoder->setTotalSteps(ui->strokeSlider->value());
  setButtonRed(ui->buttonInstallTabSet, tabCvs);
}
