//******************************************************************************************************
//
// file:      curve_data.h
// author:    Aiko Pras
// history:   2026/08/18 V1.0 - Curves were derived from YouTube video recordings
//
// purpose:   The DATA of the predefined curves ("paths") for the movement: the tables only.
//            The Curve class that reads these tables lives in Curves.h / Curves.cpp.
//            A curve describes the shape and timing of the movement, and consists of a series of
//            curve points. Between two points the movement is linear.
//
//            The curve indexes are NOT visible to the user: he selects a drive type, and the
//            Signal picks the two curves that belong to it. The indexes may therefore be changed
//            freely, as long as the constants below are changed as well.
//
// source:    The concept of curves is copied from OpenDCC. 
//            The specific curves here were measured from video recordings of real semaphores; see the 
//            comments in curve_data.cpp for what each curve represents. 
//            The video recordings were translated into curve points using the Douglas-Peucker algorithm.
//
// Note: the ATtiny1616 (megaTinyCore, __AVR_ARCH__ == 103) has its flash memory mapped, so const
// arrays can be read directly, without PROGMEM or pgm_read_byte(). 
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>


#define NUMBER_OF_LAST_CURVE   3                 // Should match the array in curve_data.cpp

// The index of each curve in the PredefinedCurves array of curve_data.cpp. Signal uses these to
// build the pair of curves that belongs to a scenario.
#define RISE_SMOOTH    0                         // Raising the arms, no pause
#define RISE_PAUSE     1                         // Raising the arms, the signalman regrips halfway
#define FALL_SMOOTH    2                         // Lowering the arms, taken back actively
#define FALL_BOUNCE    3                         // Lowering the arms, bouncing on their stop

// The curve values range between 0..255, but its begin / end values are either 0 or CURVE_REST_VALUE
#define CURVE_REST_VALUE     230                 // The value at which every curve comes to rest

// The longest curve (fall_bounce) holds 13 points plus the terminator.
#define SIZE_STEPPER_CURVE    14                 // Maximum number of curve points within a curve

typedef struct {                                 // A curve consists of a sequence of points
  uint8_t time;                                  // Time, in steps of 10ms. 0 marks the end.
  uint8_t value;                                 // 0 .. CURVE_REST_VALUE, or slightly above it
} curvePoint_t;                                  // for a temporary overshoot

extern const curvePoint_t *PredefinedCurves[];   // The collection of all predefined curves