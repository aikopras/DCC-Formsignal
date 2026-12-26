//
//  DecoderTab.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Base class of all tabs (see DecoderTab.h)
//

#include "DecoderTab.h"
#include "MainWindow.h"
#include "DccDecoder.h"
#include <QPushButton>

DecoderTab::DecoderTab(MainWindow *mainWindow, QWidget *parent) : QWidget(parent)
{
  this->mainWindow = mainWindow;
  decoder = mainWindow->decoder();
  updating = false;
}

void DecoderTab::setButtonRed(QPushButton *button, const QList<int> &cvs)
{
  bool changed = false;
  for (int number : cvs)
    if (decoder->getCv(number) != decoder->getWrittenCv(number)) changed = true;
  button->setStyleSheet(changed ? "color: red" : "");
}

void DecoderTab::setDefaults(const QList<int> &cvs)
{
  for (int number : cvs) decoder->setCv(number, DccDecoder::defaultCv(number));
  updateTab();
}
