//******************************************************************************************************
//
// File:      stepGenerator.cpp
// Author:    Aiko Pras
// History:   2026/08/22 V1.0 - Initial version
//
// To get a high-level understanding of what this code is supposed to do, see stepGenerator.h.
//
// The ISR, and the variables it uses, are local to this file. They are declared volatile, since
// they are written by the ISR and read (or written) by the main loop.
//
// This file claims TCB1 and its interrupt vector. See hardware.h for why the RSbus library must
// be told not to use that same timer.
//
// From hardware.h it uses the following defines:
// - STEPPER0_STEP_PIN / STEPPER1_STEP_PIN          the pins that make the motors step
// - STEPPER0_DIR_PIN / STEPPER1_DIR_PIN            the pins that select the direction
// - STEPPER0_ENABLE_PIN / STEPPER1_ENABLE_PIN      the pins that power the A4988s
// - STEPPER_ENABLE_VALUE                           the level at which an A4988 is enabled
// - STEPPER0_DIR_VALUE / STEPPER1_DIR_VALUE        the level that moves an arm away from its stop.
//                                                  The two are each other's opposite, since the
//                                                  mechanisms are mounted in opposite directions
//
// The STEP pins are set at the start of the ISR and cleared at its end. The A4988 steps on the
// RISING edge and needs the pulse to be at least 1us wide; the bookkeeping in between takes care
// of that. Since the pin numbers are #defines, digitalWriteFast() compiles into a single
// instruction, which is why the delay at the end is needed at all.
//
// The DIR pins are only written when a new row is loaded, thus well before the next rising edge.
// That satisfies the A4988, which wants DIR to be stable 200ns before it steps.
//
//******************************************************************************************************
#include <Arduino.h>
#include "stepGenerator.h"
#include "tickTable.h"
#include "hardware.h"                          // Pin definitions and the STEPPER_*_VALUE defines

// Instantiate the object that generates the step pulses
StepGenerator stepGenerator;

// The bookkeeping of the movement. Only the ISR and the methods below use these.
// currentTick counts the interrupts. Note that this is not the same as the step position:
// a row may step forward, step back, or not step at all.
// In fact, since movements are always between step = 0 and step = totalSteps, we do not
// even have a parameter that holds the current step position.
static volatile uint16_t currentTick;          // Counts the interrupts
static volatile uint8_t  currentRow;           // The row of the tickTable being executed
static volatile bool     useBothSteppers;      // Does the second A4988 step along?


//******************************************************************************************************
//                                           Local functions
//******************************************************************************************************
static void setDirectionPins() {
  // Set the DIR pins for the direction of the current row. The two steppers turn in opposite 
  // directions: their mechanisms are mounted such that stepper 0 moves away from its stop in one 
  // direction, and stepper 1 in the other.
  if (tickTable[currentRow].direction > 0) {
    digitalWriteFast(STEPPER0_DIR_PIN, STEPPER0_DIR_VALUE);
    digitalWriteFast(STEPPER1_DIR_PIN, STEPPER1_DIR_VALUE);
  }
  else {
    digitalWriteFast(STEPPER0_DIR_PIN, !STEPPER0_DIR_VALUE);
    digitalWriteFast(STEPPER1_DIR_PIN, !STEPPER1_DIR_VALUE);
  }
}

static void enableDrivers(bool bothSteppers) {
  digitalWriteFast(STEPPER0_ENABLE_PIN, STEPPER_ENABLE_VALUE);
  if (bothSteppers) digitalWriteFast(STEPPER1_ENABLE_PIN, STEPPER_ENABLE_VALUE);
}

static void disableDrivers() {
  digitalWriteFast(STEPPER0_ENABLE_PIN, !STEPPER_ENABLE_VALUE);
  digitalWriteFast(STEPPER1_ENABLE_PIN, !STEPPER_ENABLE_VALUE);
}

static void setStepPins() {
  digitalWriteFast(STEPPER0_STEP_PIN, HIGH);
  if (useBothSteppers) digitalWriteFast(STEPPER1_STEP_PIN, HIGH);
}

static void clearStepPins() {
  digitalWriteFast(STEPPER0_STEP_PIN, LOW);
  if (useBothSteppers) digitalWriteFast(STEPPER1_STEP_PIN, LOW);
}


//******************************************************************************************************
//                                           Public methods
//******************************************************************************************************
void StepGenerator::init() {
  // Step 1: the pins. Both A4988s start disabled, unless they should always remain enabled.
  pinMode(STEPPER0_STEP_PIN, OUTPUT);
  pinMode(STEPPER0_DIR_PIN, OUTPUT);
  pinMode(STEPPER0_ENABLE_PIN, OUTPUT);
  pinMode(STEPPER1_STEP_PIN, OUTPUT);
  pinMode(STEPPER1_DIR_PIN, OUTPUT);
  pinMode(STEPPER1_ENABLE_PIN, OUTPUT);
  digitalWriteFast(STEPPER0_STEP_PIN, LOW);
  digitalWriteFast(STEPPER1_STEP_PIN, LOW);
  if (powerWhenIdle) enableDrivers(true);      // true = Enable both drivers 
  else disableDrivers();
  //
  // Step 2: TCB1, in Periodic Interrupt mode. In that mode the counter counts up to the value in
  // the Compare/Capture (TCB1.CCMP) register, generates a CAPT interrupt, and restarts from BOTTOM.
  // See Figure 21-3 of the ATtiny1616 data sheet.
  //
  // As a clock we do NOT use CLK_PER, but the output of the TCA prescaler. megaTinyCore sets that
  // prescaler to /64 for every clock speed above 5MHz, so one count lasts TICK_NANOSECONDS (3,2us
  // at 20MHz) and a single row of the tickTable can last up to 210ms. With CLK_PER a count would
  // last 50ns, and a row could not last longer than 3,3ms.
  //
  noInterrupts();
  TCB1.CTRLA = 0;                              // Stop the timer while we configure it
  TCB1.CTRLB = TCB_CNTMODE_INT_gc;             // Periodic Interrupt mode
  TCB1.CCMP = 0xFFFF;                          // Any value: start() writes the one we need
  TCB1.CNT = 0;
  TCB1.INTFLAGS = TCB_CAPT_bm;                 // Clear a possibly pending interrupt
  TCB1.INTCTRL = TCB_CAPT_bm;                  // Enable CAPT interrupts
  interrupts();
  //
  // The timer itself stays stopped: it only runs while the arms are moving, and start() enables it.
  ready = true;
}


void StepGenerator::start(uint8_t numberOfSteppers) {
  // Execute the tickTable. Note that Signal should not call us while a movement is in progress:
  // the tickTable would be overwritten while the ISR is still reading it.
  if (!ready) return;
  useBothSteppers = (numberOfSteppers == 2);
  currentTick = 1;                             // The first row of the tickTable starts at tick 1
  currentRow = 0;
  ready = false;
  enableDrivers(useBothSteppers);
  setDirectionPins();
  TCB1.CCMP = tickTable[currentRow].timerValue;         // set the compare value  
  TCB1.CNT = 0;                                         // restart counting from zero
  TCB1.CTRLA = TCB_CLKSEL_CLKTCA_gc | TCB_ENABLE_bm;    // enable TCB1, using the clock from TCA
}


uint16_t StepGenerator::tick() {
  // Two bytes, that the ISR may change in between. So the interrupts are briefly disabled
  noInterrupts();
  uint16_t value = currentTick;
  interrupts();
  return value;
}


//******************************************************************************************************
// The Timer ISR, which performs the complete movement
//******************************************************************************************************
ISR(TCB1_INT_vect) {
  TCB1.INTFLAGS = TCB_CAPT_bm;                     // Clear the interrupt flag
  // Step 1: Set the STEP pin(s) HIGH.
  // A row with a direction of 0 is a pause: the timer runs, but nothing moves.
  if (tickTable[currentRow].direction != 0) setStepPins();
  // Step 2: the bookkeeping, which also provides the width of the pulse. Once we reach the tick
  // of the next row, that row takes over; a tick value of 0 marks the end of the movement.
  currentTick++;
  if (currentTick >= tickTable[currentRow + 1].tick) {
    currentRow++;                                  // New row
    if (tickTable[currentRow].tick != 0) {         // Not the last row? Set new timer value
      setDirectionPins();                          // The new row may step the other way
      TCB1.CCMP = tickTable[currentRow].timerValue;// Set new timer value
    }
    else {                                         // Last row reached
      TCB1.CTRLA = 0;                              // Stop the timer, thus no further interrupts
      if (!stepGenerator.powerWhenIdle) disableDrivers();
      stepGenerator.ready = true;
    }
  }
  //
  // Step 3: the falling edge. The A4988 needs the pulse to be at least 1us wide.
  delayMicroseconds(1);
  clearStepPins();
}
