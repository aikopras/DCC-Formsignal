//******************************************************************************************************
//
// File:      Curves.h
// Author:    Aiko Pras
// History:   2026/08/18 V1.0 - Converts a predefined curve into the tickTable.
//
// Purpose:   The Curve class fills the tickTable (see tickTable.h): the list of rows that the
//            stepGenerator executes. It does so either from one of the predefined curves
//            (see curve_data.cpp), or with a single step.
//
// A curve describes the SHAPE and the TIMING of a movement, as a series of curve points. Between
// two points the movement is linear, so within such a segment the time between two steps is
// constant. That is exactly what a row of the tickTable holds, which is why build() needs no more
// than one row per segment.
//
// A single step is used while the Hp2 position is being adjusted: it moves both arms a little
// further, or a little back, and Signal changes totalSteps by that same step.
//
// Curve is the only code that writes into the tickTable. Both ways of filling it also add the
// rows that switch the A4988 on and off, and the terminating row.
//
// build() also adds the rows that switch the A4988 on and off, and the terminating row. It is
// therefore the only code that writes into the tickTable.
//
// Besides a complete movement, Curve can also fill the tickTable with a single step. That is used
// while the Hp2 position is being adjusted: each step moves both arms a little further, and the
// stroke of the movement grows or shrinks by that same step.
//
// A curve knows nothing about motors, pins or signal aspects: it only converts curve values into
// step positions, and curve times into timer values. Which arms move, and in which physical
// direction they turn, is decided by Signal and by the stepGenerator.
//
// The six attributes below must be set before one of the three build methods is called; 
// Signal does that in its init(), from the CV values. Their meaning:
//
// totalSteps
// ==========
// The stroke of the movement, in steps: the distance between the mechanical stop and the
// operational maximum of the arm. A curve value of CURVE_REST_VALUE maps onto this number.
//
// extraSteps
// ==========
// Extra steps against the mechanical stop, to compensate possible step loss. 
// Only added if the curve ends at 0
//
// speed
// =====
// The speed of the movement, relative to the recordings the curves were derived from. 1.0 means:
// exactly as recorded. 2.0 is twice as fast, 0.5 half as fast. The duration of the movement is
// therefore the time in the curve table, divided by this number.
//
// powerOnBefore / powerOffAfter
// =============================
// The time, in milliseconds, the A4988 is enabled before the first step and stays enabled after
// the last one. If the driver is to remain enabled between movements, Signal switches the A4988
// by default.
//
// stepDelay
// =========
// The minimum time between two steps, in units of 100 microseconds. If a segment of the curve
// asks for a higher step rate than this allows, build() limits that segment; the movement then
// takes slightly longer than the curve prescribes. A single step is made at exactly this rate.
// Note: this is a property of the stepper motor, and not of the curve. It is a CV as long as the
// real limit has not been measured; once it is known, it can move to hardware.h.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>
#include "tickTable.h"


class Curve {

  public:
    void build(uint8_t curve);              // Fill the tickTable from a predefined curve
    void buildStepUp();                     // Fill the tickTable with a single step away from the stop
    void buildStepDown();                   // Fill it with a single step towards the stop
                                            
    uint16_t  totalSteps = 0;               // The stroke of the movement, in steps
    uint8_t  extraSteps = 0;                // Extra steps against the mechanical stop. Compensates step loss.
    float    speed = 1.0;                   // 1 = as recorded, 2 = twice as fast, 0.5 = half as fast
    uint16_t powerOnBefore = 0;             // Time (ms) the A4988 is enabled before the first step
    uint16_t powerOffAfter = 0;             // Time (ms) it stays enabled after the last one
    uint8_t  stepDelay = 10;                // Minimum time between two steps, in 100us units (hardware specific)

    void print();                           // For debugging

  //====================================================================================================
  private:
    void buildSingleStep(int8_t direction);       // Fills the tickTable with a step up or down
    int16_t valueToSteps(uint8_t value);          // Map a curve value onto a step position
    uint16_t timerValue(uint32_t microseconds);   // Convert a duration into TCB counts

};