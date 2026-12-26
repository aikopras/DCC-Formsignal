//******************************************************************************************************
//
// File:      Curves.cpp
// Author:    Aiko Pras
// History:   2026/08/18 V1.0 - Converts a predefined curve into the tickTable, which the
//                              stepGenerator runs.
//
// To get a high-level understanding of what this code is supposed to do, see Curves.h.
//
// The step positions are calculated as ABSOLUTE positions: for every curve point we determine where
// the arm should be, and the number of steps of a segment is the difference between two of those
// positions. Rounding errors therefore do not accumulate, and the last segment ends exactly at 0 or
// at totalSteps. Calculating the number of steps per segment and adding them up would slowly drift.
//
// Note that the row BEFORE the terminating row always lasts exactly one tick: the terminator holds a
// tick value of 0, so the stepGenerator reaches it immediately. That row is therefore the one that
// holds powerOffAfter, and build() always adds it, even if that time is zero.
//
//******************************************************************************************************
#include <Arduino.h>
#include "Curves.h"
#include "curve_data.h"
#include "hardware.h"                // For the Monitor define

// The longest time a single row can wait: 65535 timer counts.
#define MAX_ROW_MICROSECONDS ((65535UL * TICK_NANOSECONDS) / 1000)


//******************************************************************************************************
//                                           Public methods
//******************************************************************************************************
void Curve::build(uint8_t curve) {
  if (curve > NUMBER_OF_LAST_CURVE) return;
  const curvePoint_t *src = PredefinedCurves[curve];
  uint8_t  index = 0;                                   // The row of the tickTable we are filling
  uint16_t tick = 1;                                    // currentTick starts at 1, thus so do we
  //
  // Step 1: the time the A4988 needs before the first step. A single tick, thus a single timer
  // period; the driver settles while the arms stand still.
  if (powerOnBefore > 0) {
    tickTable[index].tick = tick;
    tickTable[index].timerValue = timerValue((uint32_t)powerOnBefore * 1000);
    tickTable[index].direction = 0;
    index++;
    tick++;
  }
  //
  // Step 2: one row per curve segment. Within a segment the movement is linear, so the time
  // between two steps is constant.
  int16_t stepFrom = valueToSteps(src[0].value);
  uint8_t row = 1;                                      // The curve point we are moving towards
  while ((src[row].time != 0) && (index < (SIZE_TICK_TABLE - 2))) {
    int16_t  stepTo   = valueToSteps(src[row].value);
    int16_t  steps    = stepTo - stepFrom;
    uint32_t duration = (uint32_t)((src[row].time - src[row - 1].time) * 10000.0 / speed);
    //
    tickTable[index].tick = tick;
    if (steps == 0) {                                   // A pause: no steps, we only wait
      // A single timer period lasts at most 65535 counts, so a long pause is spread over
      // several ticks of equal length. Nothing moves, so the number of ticks does not matter.
      uint16_t nrOfTicks = (duration / MAX_ROW_MICROSECONDS) + 1;
      tickTable[index].direction = 0;
      tickTable[index].timerValue = timerValue(duration / nrOfTicks);
      tick += nrOfTicks;
    }
    else {                                              // A segment that moves the arms
      uint16_t nrOfSteps = (steps > 0) ? steps : -steps;
      uint32_t interval  = duration / nrOfSteps;
      if (interval < (uint32_t)stepDelay * 100)         // Faster than the motor can follow?
        interval = (uint32_t)stepDelay * 100;           // then limit it. See Curves.h
      tickTable[index].direction = (steps > 0) ? 1 : -1;
      tickTable[index].timerValue = timerValue(interval);
      tick += nrOfSteps;
    }
    index++;
    stepFrom = stepTo;
    row++;
  }
  //
  // Step 3: if the movement ends against the mechanical stop, add some extra steps to compensate
  // possible step loss. The stop itself limits how far the arms can actually go.
  if ((src[row - 1].value == 0) && (extraSteps > 0) && (index < (SIZE_TICK_TABLE - 2))) {
    tickTable[index].tick = tick;
    tickTable[index].timerValue = timerValue((uint32_t)stepDelay * 100);
    tickTable[index].direction = -1;
    index++;
    tick += extraSteps;
  }
  //
  // Step 4: the time the A4988 stays enabled after the last step. This row is always added, since
  // it is the row that the terminator cuts short (see the note at the top of this file).
  tickTable[index].tick = tick;
  tickTable[index].timerValue = timerValue((uint32_t)powerOffAfter * 1000);
  tickTable[index].direction = 0;
  index++;
  //
  // Step 5: the terminating row. Its tick value of 0 tells the stepGenerator that the movement is
  // completed: stop the timer, switch off the A4988 and set the ready flag.
  tickTable[index].tick = 0;
  tickTable[index].timerValue = 0;
  tickTable[index].direction = 0;
}


void Curve::buildStepUp() {
  buildSingleStep(1);
}


void Curve::buildStepDown() {
  buildSingleStep(-1);
}


//******************************************************************************************************
//                                           Private methods
//******************************************************************************************************
int16_t Curve::valueToSteps(uint8_t value) {
  // Map a curve value onto the step position that belongs to it. CURVE_REST_VALUE maps onto
  // totalSteps, so the values above it (the overshoot) end up beyond totalSteps.
  return (int16_t)((uint32_t)value * totalSteps / CURVE_REST_VALUE);
}

uint16_t Curve::timerValue(uint32_t microseconds) {
  // Convert a duration into the number of TCB counts that the stepGenerator should wait.
  if (microseconds > MAX_ROW_MICROSECONDS) return 65535;// avoid overflow
  uint32_t counts = (microseconds * 1000) / TICK_NANOSECONDS;
  if (counts < 10) counts = 10;                         // never ask the ISR for the impossible
  return (uint16_t)counts;
}

void Curve::buildSingleStep(int8_t direction) {
  // A single step, used while the Hp2 position is being adjusted. The step is made at the highest
  // rate the motor can follow; the rows around it are the same as for a complete movement.
  uint8_t  index = 0;
  uint16_t tick = 1;
  //
  if (powerOnBefore > 0) {
    tickTable[index].tick = tick;
    tickTable[index].timerValue = timerValue((uint32_t)powerOnBefore * 1000);
    tickTable[index].direction = 0;
    index++;
    tick++;
  }
  //
  tickTable[index].tick = tick;
  tickTable[index].timerValue = timerValue((uint32_t)stepDelay * 100);
  tickTable[index].direction = direction;
  index++;
  tick++;
  //
  tickTable[index].tick = tick;
  tickTable[index].timerValue = timerValue((uint32_t)powerOffAfter * 1000);
  tickTable[index].direction = 0;
  index++;
  //
  tickTable[index].tick = 0;
  tickTable[index].timerValue = 0;
  tickTable[index].direction = 0;
}


//******************************************************************************************************
//                                                 For debugging
//******************************************************************************************************
void Curve::print() {
  Monitor.print("Curve: totalSteps "); Monitor.print(totalSteps);
  Monitor.print(" - speed "); Monitor.println((int)(speed * 100));
  printTickTable();
}