//******************************************************************************************************
//
// File:      Signal.h
// Author:    Aiko Pras
// History:   2026/08/25 V1.0 - Initial version for the Formsignal decoder
//
// Purpose:   The FormSignal class shows an aspect: Hp0, Hp1 or Hp2.
//
// It is the only place that knows what an aspect means for the arms. Hp0 is the position both
// arms rest in, against their mechanical stop; Hp1 raises the upper arm, and Hp2 raises both.
// A signal is always set from Hp0 to another aspect, or back: going from Hp1 to Hp2 directly is
// not something the prototype can do, and such a request is therefore ignored.
//
// Showing an aspect takes three steps. Signal picks the curve that belongs to the movement, has
// Curve convert it into the tickTable, and asks the stepGenerator to execute that table. Since
// both arms follow the same curve at the same time, one table and one timer are enough; the only
// difference between the arms is the direction their motors turn, which the stepGenerator knows.
//
// Which pair of curves is used depends on the scenario: thus how this signal is operated. 
// See signal_CVs.h for what the scenarios mean, and curve_data.cpp for the curves.
//
// A movement can not be interrupted, and isReady() tells whether the arms have come to rest. The
// main sketch and the configuration code both check that: they only ask for a new aspect once the
// previous movement has completed.
//
// Settings
// ========
// Signal reads them from the CVs in init(); see signal_CVs.h for details.
//
// While the signal is being configured from a handheld, the settings may temporarily differ from
// the ones in the CVs. There are two ways in which they are changed. The speed is set as a
// deflection towards a limit, so that the full range of the knob can be used regardless of what
// is stored. The stroke is set by moving the arms one step at a time, until they are where they
// should be; the stroke follows those steps.
// writeConfigurableCVs() makes such a change permanent, and readConfigurableCVs() undoes what was 
// not saved.
//
// Note that Signal knows nothing about DCC, nor about the handheld: it is given an aspect and a
// deflection, and what those came from is the concern of the main sketch and of configure.cpp.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>
#include "Curves.h"

// The aspects a Formsignal can show. Hp0 is the position both arms fall back to, so it is stored
// as 0: an erased EEPROM byte then reads as the safest aspect.
#define Hp0   0                                  // Halt:          both arms against their stop
#define Hp1   1                                  // Fahrt:         the upper arm is raised
#define Hp2   2                                  // Langsamfahrt:  both arms are raised


class FormSignal {

  public:
    void init(uint8_t lastAspect);              // Set up the signal, using the values in the CVs
    void set(uint8_t aspect);                   // Show Hp0, Hp1 or Hp2
    void home();                                // Drive the arms against their mechanical stop
    bool isReady();                             // False while the arms are moving
    uint8_t lampAspect();                       // The aspect the lamp should be lit for

    // Specific methods handheld configurion only
    void setSpeedOffset(int8_t percentage);     // -100..100. Deflection towards the speed limits
    void setMaximum(bool up);                   // Move the arms around the maximim one step up or down
    void setMinimum();                          // Move the arms around the minimum one step down
    void setScenario(uint8_t scenario);         // Which pair of curves is used. 0 changes nothing
    uint8_t aspect();                           // returns the value of currentAspect;

    void readConfigurableCVs();                 // Read totalSteps, speed and scenario, and limit them
    void writeConfigurableCVs();                // Save the current CV settings a handheld may change

  //====================================================================================================
  private:
    uint8_t curveFor(uint8_t aspect);           // The curve that brings the arms to this aspect

    Curve curve;                                // Converts a curve into the tickTable

    uint8_t currentAspect;                      // The aspect the arms are showing
    uint8_t currentLampAspect;                  // Follows currentAspect, halfway the movement
    uint8_t scenario;                           // Selects the pair of curves, see curve_data.cpp
};
