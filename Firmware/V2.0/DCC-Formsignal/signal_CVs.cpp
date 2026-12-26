//*****************************************************************************************************
//
// File:      signal_CVs.cpp
// Author:    Aiko Pras
// History:   2026/08/24 V1.0 - Initial version
//
// Read, write and initialise the CVs specific for this decoder.
//
// To get a high-level understanding of what these CVs mean, see signal_CVs.h. 
// The methods for configurable CVs constrain the values while reading and writing.
//
//******************************************************************************************************
#include "signal_CVs.h"                 // CVs specific for this decoder
#include <AP_DCC_Decoder_Core.h>        // To use cvValues read and write
#include <EEPROM.h>


//******************************************************************************************************
// Reading and writing a single CV
//******************************************************************************************************
uint8_t ReadCV(uint8_t number) {
  return EEPROM.read(number);
};


void WriteCV(uint8_t number, uint8_t value) {
  EEPROM.update(number, value);
};


//******************************************************************************************************
// The CVs that hold a value that configure may change
//******************************************************************************************************
uint16_t ReadTotalSteps() {
  // The stroke does not fit in a single byte, and is therefore stored in two of them
  uint16_t value = ((uint16_t)ReadCV(TotalStepsHigh) * 256) + ReadCV(TotalStepsLow);
  value = constrain(value, MIN_TOTAL_STEPS, MAX_TOTAL_STEPS);
  return value;
};


void WriteTotalSteps(uint16_t value) {
  value = constrain(value, MIN_TOTAL_STEPS, MAX_TOTAL_STEPS);
  WriteCV(TotalStepsLow, value % 256);
  WriteCV(TotalStepsHigh, value / 256);
};


float ReadSpeed() {
  // The speed is stored in hundredths, so that it fits in a byte: 100 means "as recorded"
  float value = ReadCV(Speed) / 100.0;
  value = constrain(value, MIN_SPEED, MAX_SPEED);
  return value;
};


void WriteSpeed(float value) {
  value = constrain(value, MIN_SPEED, MAX_SPEED);
  WriteCV(Speed, (uint8_t)(value * 100.0 + 0.5));   // + 0.5 rounds instead of truncating
};

uint8_t ReadScenario() {
  uint8_t value = ReadCV(Scenario);
  value = constrain(value, 1, LAST_SCENARIO);
  return value;
};

void WriteScenario(uint8_t value) {
  value = constrain(value, 1, LAST_SCENARIO);
  WriteCV(Scenario, value);
};


//******************************************************************************************************
// Initialisation of the CVs of this decoder
//******************************************************************************************************
void SetDefaultCVs() {
  // These CVs are part of the range that setDefaults() writes (EEPROM 0..63), so their defaults
  // go into cvValues.defaults[]; a direct EEPROM write would be undone by the next reset.
  cvValues.defaults[TotalStepsLow]  = 188;   // 700 = 2 * 256 + 188. A stroke of 3,5 mm for a
  cvValues.defaults[TotalStepsHigh] =   2;   // Viessmann semaphore, at 200 steps/mm
  cvValues.defaults[Speed]          = 100;   // As fast as the semaphores that were measured
  cvValues.defaults[Scenario]       = SCENARIO_REMOTE;    // The arm falls back and bounces
  cvValues.defaults[InvertDir]      =   0;   // The switch positions have their normal meaning
  cvValues.defaults[ExtraSteps]     =  10;   // Steps against the mechanical stop
  cvValues.defaults[PowerWhenIdle]  =   0;   // A4988s disabled between movements
  cvValues.defaults[PowerOnBefore]  =   0;   // The A4988 needs hardly any time to settle
  cvValues.defaults[PowerOffAfter]  =   0;   // The arm stays where it is once the power is gone
  cvValues.defaults[StepDelay]      =  10;   // 1 ms between steps, thus 1000 steps/s at most
  cvValues.defaults[LampMaxHp0]     = 128;   // Lamp: half brightness, for red ...
  cvValues.defaults[LampMaxHp1]     = 128;   // ... as well as for green
};