//******************************************************************************************************
//
// File:      stepGenerator.h
// Author:    Aiko Pras
// History:   2026/08/22 V1.0 - Initial version
//
// Purpose:   Generates the step pulses for one or two A4988 stepper drivers, by executing the data
//            that was stored by Curve (see Curves.h) in the tickTable (see tickTable.h).
//
// The complete movement is performed by a hardware timer: TCB1. Every time it expires, its
// interrupt service routine looks up what the current row of the tickTable prescribes, sets the
// STEP pins of the steppers that take part, updates its bookkeeping and clears the pins again.
// Once it reaches the terminating row, it stops the timer, disables the A4988s unless
// powerWhenIdle is set, and sets the ready flag. The main loop does not need to poll or update
// the stepGenerator once it is started.
//
// TCB1 counts on the clock of the TCA prescaler, which makes one count of the tickTable's
// timerValue column last TICK_NANOSECONDS (see tickTable.h). That choice is made in init(), and
// it is what makes the values that Curve calculated correct.
//
// A movement can not be interrupted. A new movement may therefore only be started once ready is
// set, which Signal guarantees by refusing a new aspect while the arms are moving.
//
// Note that this module knows nothing about signal aspects or arms: it only knows that there are
// two steppers, and whether the second one takes part in the movement.
//
// The ISR, and all the variables it uses, live in stepGenerator.cpp; what remains here is the
// small interface that Signal needs.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>
#include "tickTable.h"


class StepGenerator {

  public:
    void init();                             // Should be called by setup(), before any movement
    void start(uint8_t numberOfSteppers);    // Execute the tickTable, starting at its first row
    uint16_t tick();                         // How many ticks of the tickTable have been executed

    volatile bool ready = true;              // False while a movement is in progress
    bool powerWhenIdle = false;              // Should the A4988 remain enabled after movement completion?
};


//******************************************************************************************************
// The object is defined in stepGenerator.cpp and may be used by Signal
extern StepGenerator stepGenerator;