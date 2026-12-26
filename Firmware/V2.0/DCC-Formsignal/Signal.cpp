//******************************************************************************************************
//
// File:      Signal.cpp
// Author:    Aiko Pras
// History:   2026/08/25 V1.0 - Initial version for the Formsignal decoder
//
// To get a high-level understanding of what this code is supposed to do, see Signal.h.
//
// The scenario table below ties an aspect to a curve. Adding a scenario is
// therefore a matter of adding a row here, and raising LAST_SCENARIO in signal_CVs.h.
//
//******************************************************************************************************
#include <Arduino.h>
#include "Signal.h"
#include "signal_CVs.h"                          // The CVs of this decoder
#include "curve_data.h"                          // The curves, and thus their indexes
#include "stepGenerator.h"                       // Performs the movement
#include "hardware.h"                            // MIN_TOTAL_STEPS and MAX_TOTAL_STEPS


// The following defines are for readability only
#define UP          0
#define DOWN        1
#define ONE_MOTOR   1
#define TWO_MOTORS  2

// Which curves belong to a scenario. The first column raises the arms, the second lowers them.
// The rows are in the order of the Scenario CV, thus scenario 1 is the first row.
const uint8_t scenarioCurves[LAST_SCENARIO][2] = {
  { RISE_SMOOTH, FALL_SMOOTH },                  // 1: a local motor
  { RISE_SMOOTH, FALL_BOUNCE },                  // 2: wired from a remote signal box
  { RISE_PAUSE,  FALL_BOUNCE },                  // 3: as 2, the signalman regrips the lever
};


//******************************************************************************************************
//                                           Showing an aspect
//******************************************************************************************************
void FormSignal::init(uint8_t lastAspect) {
  // The stepGenerator must know whether it may switch the A4988s off before it initialises the pins
  stepGenerator.powerWhenIdle = ReadCV(PowerWhenIdle);
  stepGenerator.init();
  //
  // The CV values that Curve needs to fill the tickTable
  readConfigurableCVs();                          // totalSteps, speed and scenario
  curve.stepDelay = ReadCV(StepDelay);
  curve.extraSteps = ReadCV(ExtraSteps);
  curve.powerOnBefore = ReadCV(PowerOnBefore);
  curve.powerOffAfter = ReadCV(PowerOffAfter);
  //
  // The main sketch reads the last aspect before power down from the circular buffer.
  // Protect against cases where the EEPROM has invalid data
  currentAspect = (lastAspect > Hp2) ? Hp0 : lastAspect;
  currentLampAspect = currentAspect;
}


void FormSignal::set(uint8_t aspect) {
  if (!isReady()) return;                        // A movement can not be interrupted
  if (aspect == currentAspect) return;           // The arms are already where they should be
  if (aspect > Hp2) return;                      // Not an aspect we know
  if ((currentAspect != Hp0) && (aspect != Hp0)) return;   // Hp1 <-> Hp2 does not exist
  //
  // Hp1 is the only aspect that moves the upper arm alone. If we should only move a single arm
  // either the old aspect is HP0 and we move to the new aspect HP1, or the other way around.
  // So this must be tested before currentAspect is updated.
  bool singleArm = ((aspect == Hp1) || (currentAspect == Hp1));
  curve.build(curveFor(aspect));
  currentAspect = aspect;
  // Only if the old or new aspect is HP1, a single arm is moved. Otherwise both arms.
  stepGenerator.start(singleArm ? ONE_MOTOR : TWO_MOTORS);
}


void FormSignal::home() {
  // Drive the arms against their stop, and call that Hp0. As opposed to a normal movement we do
  // not trust our own bookkeeping: the curve makes the whole stroke, whatever the arms were
  // showing, and the extra steps take up whatever is left.
  if (!isReady()) return;
  curve.build(FALL_SMOOTH);                      // Homing is not a signal movement: no bounce
  currentAspect = Hp0;
  stepGenerator.start(TWO_MOTORS);
}


bool FormSignal::isReady() {
  return stepGenerator.ready;
}


uint8_t FormSignal::lampAspect() {
  // The coloured window of the arm moves along with the arm. We assume that halfway the movement
  // the other window arrives in front of the lamp. All curves start by going straight to their other
  // end, with one tick per step, so half of the steps is also the right tick for a bouncing curve.
  if (isReady() || (stepGenerator.tick() > curve.totalSteps / 2)) currentLampAspect = currentAspect;
  return currentLampAspect;
}


//******************************************************************************************************
//                                       Adjusting the settings
//******************************************************************************************************
void FormSignal::setSpeedOffset(int8_t percentage) {
  // The percentage is the deflection of the handheld's knob: 0 keeps the stored speed, +100 is as
  // fast as we allow and -100 as slow. In between the speed is proportional to the room that is
  // left towards that limit, so the knob always covers the whole range.
  float stored = ReadSpeed();   // The speed as stored in the CV, but as a factor between 0,4 and 2,5
  // A positive percentage increases the speed
  if (percentage >= 0) curve.speed = stored + (MAX_SPEED - stored) * percentage / 100.0;
    else curve.speed = stored + (stored - MIN_SPEED) * percentage / 100.0;
}


void FormSignal::setMaximum(bool up) {
  // Adjusting the Hp2 position: the arms move one step, and the stroke of the movement grows or
  // shrinks with it. The arms should be showing Hp2, since that is the position being adjusted.
  if (!isReady()) return;
  if (up) {
    if (curve.totalSteps >= MAX_TOTAL_STEPS) return;
    curve.buildStepUp();
    curve.totalSteps++;
  }
  else {
    if (curve.totalSteps <= MIN_TOTAL_STEPS) return;
    curve.buildStepDown();
    curve.totalSteps--;
  }
  stepGenerator.start(TWO_MOTORS);
}


void FormSignal::setMinimum() {
  // Recovering the zero position after step loss: the arms are pushed a little further towards
  // their stop. The stroke is unchanged, since only the zero moved.
  if (!isReady()) return;
  curve.buildStepDown();
  stepGenerator.start(TWO_MOTORS);
}


void FormSignal::setScenario(uint8_t newScenario) {
  if (newScenario == 0) return;                  // The knob is in its neutral position
  if (newScenario > LAST_SCENARIO) newScenario = SCENARIO_MOTOR;
  scenario = newScenario;
}


uint8_t FormSignal::aspect() {
  return currentAspect;
};



void FormSignal::readConfigurableCVs() {
  // Reload what the CVs hold, and limit those values to what we can actually use. A CV may have
  // been written via PoM, thus without passing our own code.
  curve.speed = ReadSpeed();
  curve.totalSteps = ReadTotalSteps();
  scenario = ReadScenario();
}


void FormSignal::writeConfigurableCVs() {
  WriteSpeed(curve.speed);
  WriteTotalSteps(curve.totalSteps);
  WriteScenario(scenario);
}


//******************************************************************************************************
//                                           Private methods
//******************************************************************************************************
uint8_t FormSignal::curveFor(uint8_t aspect) {
  // Towards Hp0 the arms come down, away from it they go up
  // Note: scenario's start from 1, whereas the scenarioCurves array start from 0.
  uint8_t index = scenario - 1;
  if (aspect == Hp0) return scenarioCurves[index][DOWN];
    else return scenarioCurves[index][UP];
}

