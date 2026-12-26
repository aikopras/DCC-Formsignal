//
//  CvNames.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The CV numbers, with the names of the firmware of the Formsignal decoder (signal_CVs.h and AP_DCC_Decoder_Core).
//

#ifndef CVNAMES_H
#define CVNAMES_H

namespace CV
{
  // CVs used by all decoders
  constexpr int myAddrL        = 1;    // Decoder address, low order bits
  constexpr int myAddrH        = 9;    // Decoder address, high order bits
  constexpr int Search         = 23;   // 1: the LED of the decoder flashes
  constexpr int Restart        = 25;
  // CVs specific for the Formsignal decoder
  constexpr int TotalStepsLow  = 33;   // Stroke of the movement (Hp0 <-> 45 degrees), low byte
  constexpr int TotalStepsHigh = 34;   // Stroke of the movement, high byte
  constexpr int Speed          = 35;   // In percent; 100 is as fast as a real semaphore
  constexpr int Scenario       = 36;   // 1 = smooth, 2 = bouncing, 3 = bouncing with a pause
  constexpr int InvertDir      = 37;   // 1 = + and - of the switch commands are interchanged
  constexpr int ExtraSteps     = 38;   // Additional steps against the mechanical stop
  constexpr int PowerWhenIdle  = 39;   // 1 = the motors remain powered between movements
  constexpr int PowerOnBefore  = 40;   // In ms, before the first step
  constexpr int PowerOffAfter  = 41;   // In ms, after the last step
  constexpr int StepDelay      = 42;   // Minimum time between two steps, in units of 0,1 ms
  constexpr int LampMaxHp0     = 43;   // Brightness of the lamp for Hp0 (red)
  constexpr int LampMaxHp1     = 44;   // Brightness of the lamp for Hp1 and Hp2 (green)
}

#endif // CVNAMES_H
