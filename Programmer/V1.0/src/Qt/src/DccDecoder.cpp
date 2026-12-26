//
//  DccDecoder.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Holds the CV values of the selected decoder.
//  The Formsignal decoder has no RS-Bus, thus can not tell us its CV values. We therefore distinguish between:
//  - the values shown on the tabs, which the user may have changed (getCv / setCv), and
//  - the values that we have written into the decoder (getWrittenCv / setWrittenCv). As long as a CV has not been
//    written, we assume the decoder uses the default value.
//

#include "DccDecoder.h"
#include "CvNames.h"
#include <QtGlobal>

DccDecoder::DccDecoder()
{
  decoderAddress = -1;
  initialise();
}

void DccDecoder::initialise()
{
  cvStore.clear();
  writtenCvs.clear();
  signalType = OneArm;
  lastSet = QDateTime();
}

const QList<int> &DccDecoder::signalCvs()
{
  static const QList<int> cvs = {
    CV::TotalStepsLow, CV::TotalStepsHigh, CV::Speed, CV::Scenario, CV::InvertDir, CV::ExtraSteps,
    CV::PowerWhenIdle, CV::PowerOnBefore, CV::PowerOffAfter, CV::StepDelay, CV::LampMaxHp0, CV::LampMaxHp1};
  return cvs;
}

// The defaults of the decoder: SetDefaultCVs() in signal_CVs.cpp of the firmware
uint8_t DccDecoder::defaultCv(int number)
{
  switch (number) {
    case CV::TotalStepsLow:  return 188;                  // 700 = 2 * 256 + 188
    case CV::TotalStepsHigh: return 2;
    case CV::Speed:          return 100;
    case CV::Scenario:       return 2;
    case CV::ExtraSteps:     return 10;
    case CV::StepDelay:      return 10;
    case CV::LampMaxHp0:     return 128;
    case CV::LampMaxHp1:     return 128;
    default:                 return 0;
  }
}

void DccDecoder::setCv(int number, uint8_t value)
{
  cvStore[number] = value;
}

uint8_t DccDecoder::getCv(int number) const
{
  return cvStore.value(number, defaultCv(number));
}

void DccDecoder::setWrittenCv(int number, uint8_t value)
{
  writtenCvs[number] = value;
}

uint8_t DccDecoder::getWrittenCv(int number) const
{
  return writtenCvs.value(number, defaultCv(number));
}

bool DccDecoder::isWritten(int number) const
{
  return writtenCvs.contains(number);
}

void DccDecoder::setTotalSteps(int steps)
{
  setCv(CV::TotalStepsLow, steps % 256);
  setCv(CV::TotalStepsHigh, steps / 256);
}

int DccDecoder::getTotalSteps() const
{
  return getCv(CV::TotalStepsHigh) * 256 + getCv(CV::TotalStepsLow);
}

bool DccDecoder::hasAddress() const
{
  return decoderAddress >= 0;
}

int DccDecoder::firstOutput() const
{
  return decoderAddress * 4 + 1;
}

int DccDecoder::pomAddress() const
{
  return decoderAddress + 7000;
}

int DccDecoder::movementTime() const
{
  // The decoder does not tell when a movement is completed, so we have to wait for the longest time it may take:
  // - the longest curve (fall_bounce in curve_data.cpp) lasts 1,9 seconds at a speed of 100%.
  // - parts of the curve may take longer, since StepDelay limits the speed of the motor. The arm makes 1,25 times the
  //   stroke, since it bounces. Taking the sum of both is on the safe side.
  // - the decoder waits 0,5 seconds after the last switch command (ASPECT_DELAY). The rest is margin.
  int speed = qBound(40, static_cast<int>(getWrittenCv(CV::Speed)), 250);
  int stepDelay = getWrittenCv(CV::StepDelay);            // Units of 0,1 ms
  int steps = getWrittenCv(CV::TotalStepsHigh) * 256 + getWrittenCv(CV::TotalStepsLow);
  int curve = 1900 * 100 / speed + steps * 5 / 4 * stepDelay / 10;
  int extra = getWrittenCv(CV::ExtraSteps) * stepDelay / 10 + getWrittenCv(CV::PowerOnBefore) + getWrittenCv(CV::PowerOffAfter);
  return curve + extra + 500 + 400;
}
