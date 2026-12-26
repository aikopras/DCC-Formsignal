// *****************************************************************************************************
//
// File:      signal_CVs.h
// Author:    Aiko Pras
// History:   2026/08/24 V1.0 - Initial version
//
// Purpose:   The CVs that are specific for this decoder, and the functions to read and write them.
//
// The CV space is divided into three parts:
// 1) CV 1..32: the generic CVs, filled by cvValues.init() of AP_DCC_Decoder_Core
// 2) CV 33..44: the CVs of this decoder, defined below
// 3) EEPROM byte 64 and higher: the number of steppers, the boots counter and the circular
//    buffer. These are outside the CV range and survive a reset.
// See hardware.h for the complete EEPROM layout.
//
// Note that CV 1..63 are written to EEPROM by the library, whenever setDefaults() is called.
// The default values below must therefore be placed in cvValues.defaults[] before
// decoderHardware.init() is called; writing them to EEPROM directly would be undone by the
// next reset.
//
// This file converts between the way a value is stored and the way the rest of the decoder uses
// it. For example: the two EEPROM bytes for TotalSteps into one number, and the value of the
// Speed byte into a factor. For the CVs that may be changed via configure, this code checks
// whether a value fits whithin its constrains.
//
// TotalSteps (TotalStepsLow / TotalStepsHigh)
// ===========================================
// The stroke of the movement: the number of steps between the mechanical stop, where the arm
// rests in its Hp0 position, and the position it reaches when the signal is clear. Use
// ReadTotalSteps() and WriteTotalSteps(), which combine both bytes into one number.
// This value must be tuned to the mechanics; TotalSteps constrain the minimum (MIN_TOTAL_STEPS)
// and maximum values (MAX_TOTAL_STEPS) to the #defines in hardware.h. The default of 700
// corresponds to a stroke of 3,5 mm for a Viessmann semaphore, driven by an actuator of 
// 200 steps/mm. 
//
// Speed
// =====
// The speed of the movement, relative to the recordings the curves were derived from. The CV 
// value as stored in EEPROM is a multiply of the speed factor times hundred; 100 means
// exactly as fast as the real semaphores that were measured, 200 is twice as fast and 50 half
// as fast. Use ReadSpeed() and WriteSpeed(), which convert between the stored byte and the 
// factor that Curve works with. ReadSpeed() and WriteSpeed() constrain the minumum (MIN_SPEED)
// and maximum (MAX_SPEED) values, which are defined in this file below.
// Note that the highest speed the mechanism can reach is limited by StepDelay, not by this CV.
//
// Scenario
// ========
// How the prototype of this signal is operated. This determines which pair of curves is used;
// see curve_data.cpp for what each curve looks like.
//   1 = a local motor: a smooth movement in both directions
//   2 = wired from a remote signal box: the arm falls back and bounces on its stop
//   3 = as 2, but the signalman regrips the lever halfway, which gives a short pause while the
//       arm is raised
// In case the CV holds the value 0, ReadScenario() will return 1. In case the CV holds a 
// value > LAST_SCENARIO, the value LAST_SCENARIO will be returned.
//
// InvertDir
// =========
// 1 = the two switch positions are interpreted the other way around. Use this CV if the signal
// shows Hp1 when Hp0 was requested, and vice versa.
//
// ExtraSteps
// ==========
// The number of steps that are made against the mechanical stop, on top of the movement itself,
// to compensate for possible steps that may have been lost. The stop limits how far the arm can 
// actually go, so these steps are absorbed by the mechanism. 
//
// PowerWhenIdle
// =============
// 0 = the A4988s are disabled between movements. The motors are not powered, which keeps them
//     and the drivers cool. A Formsignal is mechanically stable in both positions, so this is
//     the default.
// 1 = the A4988s remain enabled between movements (holding torque).
//
// PowerOnBefore / PowerOffAfter
// =============================
// The time, in milliseconds, that the A4988s are enabled before the first step and stay enabled
// after the last one. Only relevant if PowerWhenIdle = 0. 
// If needed, Signal limits these to 210ms, the longest a row of the tickTable can last
//
// StepDelay
// =========
// The minimum time between two steps, in units of 100 microseconds. The default of 10 (= 1ms,
// thus 1000 steps/s) is a reasonable value for the AliExpress mini-steppers. If a segment of a
// curve asks for a higher step rate, Curve limits that segment and the movement takes slightly
// longer than the curve prescribes.
// Note: this is a property of the stepper motor, and should be measured via a number of tests.
// It is currently implemented as a CV, but might as well move to hardware.h, once it is known.
//
// LampMaxHp0 / LampMaxHp1
// =======================
// 1..255 - the brightness of the signal lamp when it is switched on. LampMaxHp0 is used while the
// signal shows Hp0 (red), LampMaxHp1 while it shows Hp1 or Hp2 (green). The Viessmann signals have
// a red and a green LED in series, so both are always lit; the coloured window of the arm
// determines which one is seen. Since both LEDs may differ in brightness, each has its own CV.
//
// ******************************************************************************************************
#pragma once
#include <Arduino.h>
#include "hardware.h"

// The speed limits. Below 0,4 the movement takes more than five seconds, above 2,5 it is faster
// than any real semaphore.
#define MIN_SPEED  0.4
#define MAX_SPEED  2.5

// The scenarios, as stored in the Scenario CV
#define SCENARIO_MOTOR         1     // A local motor
#define SCENARIO_REMOTE        2     // Remote operation via wires: the arm bounces on its stop
#define SCENARIO_REMOTE_PAUSE  3     // As above, but the signalman regrips the lever halfway
#define LAST_SCENARIO          3     // Used by Signal to detect illegal values


// The CVs of this decoder. These are absolute CV numbers, thus EEPROM addresses.
const uint8_t TotalStepsLow   = 33;  // Stroke of the movement - low byte
const uint8_t TotalStepsHigh  = 34;  // Stroke of the movement - high byte
const uint8_t Speed           = 35;  // Speed of the movement, in hundredths (100 = as recorded)
const uint8_t Scenario        = 36;  // 1 = local motor, 2 = remote, 3 = remote with a pause
const uint8_t InvertDir       = 37;  // 1 = interchange the meaning of both switch positions
const uint8_t ExtraSteps      = 38;  // 0..255 - Additional steps driven against the mechanical stop
const uint8_t PowerWhenIdle   = 39;  // 0 = the A4988s are disabled between movements
const uint8_t PowerOnBefore   = 40;  // 0..210 - In ms, before the first step
const uint8_t PowerOffAfter   = 41;  // 0..210 - In ms, after the last step
const uint8_t StepDelay       = 42;  // 0..255 - In 100us units, minimum time between two steps.
const uint8_t LampMaxHp0      = 43;  // 1..255 - lamp brightness for Hp0 (red)
const uint8_t LampMaxHp1      = 44;  // 1..255 - lamp brightness for Hp1 and Hp2 (green)


// Set the default CV values (1..63)
void SetDefaultCVs();

// Read and write CV values using their CV number
uint8_t ReadCV(uint8_t number);
void WriteCV(uint8_t number, uint8_t value);

// The CVs for configurable CVs should be read and written via these functions
uint16_t ReadTotalSteps();                       // Combines the low and the high byte
void WriteTotalSteps(uint16_t value);

float ReadSpeed();                               // Converts the stored hundredths into a factor
void WriteSpeed(float value);

uint8_t ReadScenario();                          // Returns a value between 1 and LAST_SCENARIO
void WriteScenario(uint8_t value);

