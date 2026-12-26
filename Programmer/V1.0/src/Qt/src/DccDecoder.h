//
//  DccDecoder.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See DccDecoder.cpp
//

#ifndef DCCDECODER_H
#define DCCDECODER_H

#include <QDateTime>
#include <QList>
#include <QMap>
#include <cstdint>

// The aspects of the signal
enum class Aspect {Hp0, Hp1, Hp2};

// The kind of signal. The values are used as index of the combo box, and are stored by SignalStore
enum SignalType {OneArm = 0, CoupledArms = 1, TwoMotors = 2};

class DccDecoder
{
public:
  DccDecoder();
  void initialise();                      // All CVs get their default value; nothing is known about the decoder
  static const QList<int> &signalCvs();   // The CVs that this program shows and stores
  static uint8_t defaultCv(int number);

  // The CV values as shown on the tabs
  void setCv(int number, uint8_t value);
  uint8_t getCv(int number) const;
  void setTotalSteps(int steps);
  int getTotalSteps() const;

  // The CV values that, as far as we know, the decoder uses: those last written, or else the defaults
  void setWrittenCv(int number, uint8_t value);
  uint8_t getWrittenCv(int number) const;
  bool isWritten(int number) const;

  bool hasAddress() const;
  int firstOutput() const;                // The first of the four switch addresses of this decoder (1, 5, 9, ...)
  int pomAddress() const;                 // The loco address for PoM messages
  int movementTime() const;               // The longest time (ms) a movement may take

  int decoderAddress;                     // 0..510, or -1 if no address has been entered
  int signalType;                         // See SignalType
  QDateTime lastSet;                      // Not valid: this signal has not been set with this program

private:
  QMap<int, uint8_t> cvStore;
  QMap<int, uint8_t> writtenCvs;
};

#endif // DCCDECODER_H
