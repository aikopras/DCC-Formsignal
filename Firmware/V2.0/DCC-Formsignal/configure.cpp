// *****************************************************************************************************
//
// File:      configure.cpp
// Author:    Aiko Pras
// History:   2026/08/28 V1.0 - Initial version for the Formsignal decoder
//
// Purpose:   Configuration of the signal and lamp with a handheld: the speed of the movement, the Hp2
//            position, the way the signal is operated, and the position of the mechanical stop.
//
// To get a high-level understanding of what the user is supposed to do, see configure.h.
//
// Design of the state machine
// ===========================
// Each of the keys F1..F6 has its own state, and doIdle() is the state in which none of them is
// active. Every state routine follows the same three steps:
// 1. If the arms are still moving, do nothing and try again in the next main loop iteration.
//    Movements are thus never disturbed, and no state needs its own completion tests.
// 2. Ask functionIsActive() whether the key is still pressed, and whether F0 was pushed to save.
//    That routine also decides when the loco speed knob is allowed to have effect again.
// 3. Do the work of this state, which is the only part that differs between them.
//
// doIdle() guards two invariants before it lets any state begin: the arms have come to rest, and
// the signal is showing Hp0. No state therefore needs to know where a previous one left the arms.
// Leaving a state is just as simple: the state returns to Idle, and doIdle() brings the signal
// back to Hp0 before the next one starts.
//
// F0 is handled the same way in every state: it makes the current setting permanent, by writing
// it to the CVs. Releasing a key without having pushed F0 cancels the change: doIdle() reads
// those CVs back, but only after it has brought the arms back to Hp0, since that movement must
// use the settings the arms were adjusted with. For F2 there is nothing to save, since the
// position of the mechanical stop is a property of the mechanism and not a setting of the decoder.
//
// The loco speed knob means something different in every state - a deflection, a pace, or a
// choice - and each state therefore interprets it itself. What they have in common is that the
// knob only starts to work once it has been at zero; see functionIsActive().
//
// Since this board has no separate configuration LED, the onboard LED is used instead.
//
// *****************************************************************************************************
#include <Arduino.h>                          // For general definitions
#include <AP_DCC_Decoder_Core.h>              // For the onBoardLed object
#include "hardware.h"
#include "configure.h"
#include "Signal.h"                           // Signal configuration commands go via signal
#include "lamp.h"                             // Lamp configuration commands go via lamp

extern FormSignal formSignal;                 // Instantiated in the main sketch
extern Lamp signalLamp;                       // Instantiated in the main sketch

#define F0  (bitRead(F0F4, 4))
#define F1  (bitRead(F0F4, 0))
#define F2  (bitRead(F0F4, 1))
#define F3  (bitRead(F0F4, 2))
#define F4  (bitRead(F0F4, 3))
#define F5  (bitRead(F5F8, 0))
#define F6  (bitRead(F5F8, 1))
#define F9  (bitRead(F9F12, 0))


// *****************************************************************************************************
// To enter configuration mode
// To enter configuration mode, push F9 multiple times on and off, within a certain time interval.
// The number of times is determined by the F9_ATTEMPTS_REQUIRED define. The interval in which these
// pushes are needed, is given by the F9_ATTEMPTS_INTERVAL define. Time is in milliseconds. If this
// time is exceeded, reinitialise to start over.
// The last push should be F9 = ON, to ensure config mode is left once the handheld shows F9 = OFF
// *****************************************************************************************************
bool Configure::checkStart(uint8_t value) {
  F9F12 = value;
  if ((F9) && (F9_AttemptsLeft == F9_ATTEMPTS_REQUIRED)) {
    // F9 is pushed ON for the first time.
    F9_TimeFirstPush = millis();
    return 0;
  }
  // is this push still within the time interval
  if ((millis() - F9_TimeFirstPush) > F9_ATTEMPTS_INTERVAL) {
    // Too long. Reinitialise to allow a next configuration attempt
    F9_TimeFirstPush = millis();
    F9_AttemptsLeft = F9_ATTEMPTS_REQUIRED;
    return 0;
  }
  if (F9_AttemptsLeft == 0) {         // switch to config mode
    aspectBeforeConfig = formSignal.aspect();
    configState = Idle;
    onBoardLed.turn_on();
    return 1;
  }
  if (!F9 && F9_AttemptsLeft > 0) {   // F9 is OFF?
    F9_AttemptsLeft--;
  }
  return 0;
}


bool Configure::inactive() {            // Helper function: we are not in configuration mode!
  return (configState == InActive); 
}


// *****************************************************************************************************
// Called from the main loop, once we are in config mode
// *****************************************************************************************************
void Configure::setF0F4(uint8_t value) {F0F4 = value;}
void Configure::setF5F8(uint8_t value) {F5F8 = value;}
void Configure::setF9F12(uint8_t value) {F9F12 = value;}

void Configure::setSpeed(uint8_t speed, bool dir) {
  if (speed > 28) speed = 28;         // We assume a handheld that uses 28 steps
  locoSpeed = speed;
  locoDirection = dir;                // True = Forward / False = Reverse
}


void Configure::checkConfig() {
  // Runs the state machine
  switch (configState) {
    case InActive:                         // Nothing to do: we are not being configured
      break;
    case Idle: doIdle();                   // Waiting for one of the keys F1..F6
      break;
    case SetSpeed: doSetSpeed();           // F1: the speed of the movement
      break;
    case DoHome: doHome();                 // F2: drive the arms against their stop
      break;
    case SetMaximum: doSetMaximum();       // F3: the Hp2 position, thus totalSteps
      break;
    case SetScenario: doSetScenario();     // F4: how the signal is operated
      break;
    case SetLampRed: doSetLamp(F5, Hp0);   // F5: the brightness of the lamp for Hp0
      break;
    case SetLampGreen: doSetLamp(F6, Hp1); // F6: the brightness of the lamp for Hp1 and Hp2
      break;
  };
}


// *****************************************************************************************************
// Local methods: State machine states
// *****************************************************************************************************
void Configure::doIdle() {
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  // 
  // Step 1: invariant: on entry each state starts with HP0
  if (formSignal.aspect() != Hp0) {              // We are not yet in Hp0
    formSignal.set(Hp0);                         // So enforce it, before we enter a new state
    return;
  }
  // Step 2: undo what the previous state did not save. This must wait until the arms are back
  // in Hp0: that return movement has to be made with the settings the arms were actually
  // adjusted with (the stroke after F3 in particular). Otherwise the arms would come down over
  // the old stroke, and end up away from their stop. The lamp does not move, so for that one the
  // waiting is not needed, but doing it here keeps the undo in a single place.
  if (restoreSettings) {
    formSignal.readConfigurableCVs();
    signalLamp.restoreBrightness();
    restoreSettings = false;
  }  
  // Step 3: should we leave configuration mode?
  if (!F9) {                                     // Leave configuration mode
    formSignal.set(aspectBeforeConfig);          // Set the signal back to its original aspect 
    onBoardLed.turn_off();                       // No visual indication anymore
    F9_AttemptsLeft = F9_ATTEMPTS_REQUIRED;      // Reinitialise to allow a next configuration attempt
    configState = InActive;                      // This leaves config, although the arms may still move
    return;
  }
  // Step 4: check if a F1..F6 key was pressed
  // The lowest key that is pressed becomes the active one
  // Before that, we set the boolean locoSpeedValid to false to enforce for each of the
  // functions below that the handheld loco speed level should first be set at zero
  locoSpeedValid = false; 
  if (F1) configState = SetSpeed;
    else if (F2) configState = DoHome;
    else if (F3) configState = SetMaximum;
    else if (F4) configState = SetScenario;
    else if (F5) configState = SetLampRed;
    else if (F6) configState = SetLampGreen;
}


void Configure::doSetSpeed() {                   // F1
  // F1: adjust the speed of the movement. The signal keeps moving between Hp0 and Hp2, so the
  // speed can be judged; the knob sets how far the speed differs from the one that was stored.
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  if (!functionIsActive(F1)) return;             // Leaving, or saving with F0
  if (locoSpeedValid) {
    // The knob covers the whole range: full deflection reaches the limit of what we allow
    int8_t percentage = (locoSpeed * 100) / 28;
    formSignal.setSpeedOffset(locoDirection ? percentage : -percentage);
  }
  // Keep the signal moving, so the speed that was set can be seen
  formSignal.set(formSignal.aspect() == Hp0 ? Hp2 : Hp0);
}


void Configure::doHome() {                      // F2
  // F2: this function can be used to correct possible step loss that prevented the arms from
  // reaching their mechanical stop. Use the loco speed knob to force the motors against that
  // stop. The further the knob is turned, the faster they follow. Nothing is saved: the position
  // of the stop is a property of the mechanism.
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  if (!functionIsActive(F2)) return;             // Leaving, or saving with F0
  if (!locoSpeedValid) return;                   // The knob has not been at zero yet
  if (locoSpeed == 0) return;                    // The knob is in its neutral position
  if (!stepIsDue()) return;                      // The loco speed sets the pace of the steps
  formSignal.setMinimum();                       // Both directions push towards the stop
}


void Configure::doSetMaximum() {                 // F3
  // F3: adjust the Hp2 position, thus how far the arms travel. Turning the knob moves both arms
  // a little further or a little back, and the stroke follows those steps. The idea is to keep
  // going until both arms are parallel, at roughly 45 degrees.
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  if (!functionIsActive(F3)) return;             // Leaving, or saving with F0
  if (formSignal.aspect() == Hp0) {              // We just entered this state
    formSignal.set(Hp2);                         // Raise the arms first: that is what we adjust
    return;
  }
  if (!locoSpeedValid) return;                   // The knob has not been at zero yet
  if (locoSpeed == 0) return;                    // The knob is in its neutral position
  if (!stepIsDue()) return;                      // The loco speed sets the pace of the steps
  formSignal.setMaximum(locoDirection);          // Forward moves the arms further from their stop
}


void Configure::doSetScenario() {
  // F4: choose how the prototype of this signal is operated. The loco speed selects the scenario,
  // and the signal keeps moving between Hp0 and Hp2, so the movement can be judged.
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  if (!functionIsActive(F4)) return;             // Leaving, or saving with F0
  if (locoSpeedValid) formSignal.setScenario(locoSpeed);
  //
  // Keep the signal moving, so the scenario that was set can be seen
  formSignal.set(formSignal.aspect() == Hp0 ? Hp2 : Hp0);
}


void Configure::doSetLamp(bool key, uint8_t aspect) {    // F5 and F6
  // F5: adjust the brightness of the lamp for Hp0 (red). F6: for Hp1 and Hp2 (green).
  // Each position of the knob gives a fixed brightness, between 9 (1) and 255 (28).
  if (!formSignal.isReady()) return;             // Wait until the arms have come to rest
  if (!functionIsActive(key)) return;            // Leaving, or saving with F0
  if (formSignal.aspect() != aspect) {           // F6, and we just entered this state
    formSignal.set(aspect);                      // Show the green window first
    return;
  }
  if (!locoSpeedValid) return;                   // The knob has not been at zero yet
  if (locoSpeed == 0) return;                    // The knob is in its neutral position
  signalLamp.setBrightness((locoSpeed * 255) / 28);
}


// *****************************************************************************************************
// Local support methods
// *****************************************************************************************************
bool Configure::functionIsActive(bool keyPressed) {
  // The common start of every state: leave when the key was released, save when F0 is pressed.
  // Returns false if there is nothing more to do in this iteration.
  if (!keyPressed) {
    restoreSettings = true;                      // doIdle() undoes what was not saved, once in Hp0
    configState = Idle;
    return false;
  }
  if (F0) {
    if (configState == SetLampRed || configState == SetLampGreen) signalLamp.saveBrightness();     
      else formSignal.writeConfigurableCVs();
    locoSpeedValid = false;                      // The knob must be at zero again before it works
    return false;
  }
  if (locoSpeed == 0) locoSpeedValid = true;     // The knob has been at zero, so it may work again
  return true;
}


bool Configure::stepIsDue() {
  // The loco speed determines how fast the single steps follow each other: the further the knob
  // is turned, the shorter the time in between. Should only be called with locoSpeed above zero.
  if ((millis() - lastConfigTime) < (CONFIG_STEP_TIME / locoSpeed)) return false;
  lastConfigTime = millis();
  return true;
}