//******************************************************************************************************
//
// File:      tickTable.h
// Author:    Aiko Pras
// History:   2026/08/18 V1.0 - Initial version
//
// Purpose:   The table that describes a single movement, as a list of rows that the stepGenerator
//            executes. The table is filled by Curve (see Curves.h) and read by the stepGenerator
//            (see stepGenerator.h); it belongs to neither of them, and therefore lives here.
//
// A movement is described as a series of rows. Each row states from which tick it is valid, how long
// the timer should run, and what should happen at every timer interrupt:
//   +1  one step away from the mechanical stop
//   -1  one step towards the mechanical stop
//    0  no step at all: a pause within the curve, or the settle time of the A4988
//
// The stepGenerator counts TICKS, not steps: currentTick is incremented at every timer interrupt,
// also for rows that do not move the arms. A row therefore ends once currentTick reaches the tick
// value of the NEXT row. Note that the tick column holds thresholds, not step positions: after a
// pause, or after the arms have moved back and forth, tick and step position no longer match.
//
// The last row is the terminator, which is recognised by its tick value of 0. Since currentTick is
// at least 1 once a movement has started, no valid row can be mistaken for it. Reaching the
// terminator means: stop the timer, switch off the A4988 (unless PowerWhenIdle is set), and set
// the ready flag.
//
// The table may only be filled while the previous movement has completed, thus while the ready flag
// of the stepGenerator is set. This is guaranteed by Signal, which refuses a new aspect as long as
// a movement is in progress.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>

// The stepGenerator runs TCB1 from the TCA prescaler, which megaTinyCore sets to /64 for every
// clock speed above 5 MHz (see _TIMERA_PRESCALER in the core's timers.h). At 20 MHz one count of
// timerValue therefore lasts 3,2 us, and a single row can span up to 210 ms.
#define TICK_NANOSECONDS   (64000UL / (F_CPU / 1000000UL))

#if (F_CPU <= 5000000)
  #error "The core uses a different TCA prescaler below 5 MHz; check TICK_NANOSECONDS"
#endif

// The longest curve holds 13 points, thus 12 segments. Add one row for the settle time before the
// movement starts, one for the settle time after it completed, one for the extra steps that
// compensate step loss against the mechanical stop, and one for the terminator.
#define SIZE_TICK_TABLE 28

typedef struct {
  uint16_t tick;                                 // this row is valid from this tick onwards
  uint16_t timerValue;                           // TCB compare value: the time between two ticks
  int8_t direction;                              // +1: the curve value increases, -1: it decreases,
                                                 // 0: no step at all (a pause, or an A4988 settle time)
} tickTableRow_t;

// The table is defined in tickTable.cpp. Filled by Curve, read by the stepGenerator.
extern tickTableRow_t tickTable[SIZE_TICK_TABLE];

void printTickTable();                           // Only for testing