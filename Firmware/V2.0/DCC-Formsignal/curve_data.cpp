//******************************************************************************************************
//
// file:      curve_data.cpp
// author:    Aiko Pras
// history:   2026/08/18 V2.0 - All curves are derived from video recordings of real semaphores
//
// purpose:   Predefined curves ("paths") for the stepper movement.
//
// source:    The shape and the timing of these curves were measured, frame by frame, from video
//            recordings of two real semaphores. For each frame the angle of both arms was
//            determined, and the result was scaled onto the range below. The measurements are
//            kept in "formsignal-armhoeken.csv".
//            Earlier versions of this file used the curves of the opendcc decoder project
//            (copyright Wolfgang Kufer), which in turn were used by the AVR-Servo decoders.
//
// Note on Scaling:
//  x: time, in steps of 10ms. When the curve is processed, this is multiplied by the speed
//     that is set via the CVs; the times below are those of the recordings themselves.
//  y: Independent of the actual positioning, the predefined curves always begin and end at
//     0 or CURVE_REST_VALUE (230). 0 is the position against the mechanical stop, which is Hp0
//     for both arms. The space between 230 and 255 is used for temporary overshoots.
//
// How the movements differ (see the Stummiforum thread "Wie bewegen sich die Flügel eines
// Formsignals wirklich?"):
// - A semaphore that is operated remotely, from a signal box via a double wire line, falls back
//   to Hp0 by the weight of its arms: the Signalfluegelkupplung releases the arms before the
//   lever is returned. The arms therefore hit their mechanical stop and bounce against it.
//   This is the "fall_bounce" curve.
// - A semaphore that is taken back actively, thus by the lever or by a local motor, does not
//   bounce at all. This is the "fall_smooth" curve.
// - Raising a semaphore is always a controlled movement, and shows hardly any after-swing.
//   This is the "rise_smooth" curve.
// - Signal drives for a 500mm stroke are operated from a lever, and the signalman has to regrip
//   halfway. That short pause is clearly visible. This is the "rise_pause" curve. Drives for a
//   1000mm stroke use a crank; their movement is slower but even, and therefore uses
//   "rise_smooth" with a lower speed setting.
//
// -------------------------------------------------------------------------------------
//    Name          Description                        start  end   time   steps/s
// -------------------------------------------------------------------------------------
//  0 rise_smooth | raise the arm, no pause              0   230   1,00s    1284
//  1 rise_pause  | raise the arm, signalman regrips     0   230   1,35s    1336
//  2 fall_smooth | lower the arm, taken back actively 230     0   1,04s     883
//  3 fall_bounce | lower the arm, bounces on the stop 230     0   1,90s    1024
//
// The last column is the highest step rate the curve asks for, at a TotalSteps of 700 and at the
// speed of the recordings. Note that this is more than the default StepDelay (1ms, thus 1000
// steps/s) allows: Curve therefore limits the speed of the steepest segments, unless StepDelay
// is lowered.
//
//******************************************************************************************************
#include <Arduino.h>
#include "curve_data.h"


// Raising the arm. Slow at the start, fastest at two thirds, and a small overshoot of 2 units
// (roughly 1% of the stroke) before the arm settles at its rest value.
const curvePoint_t rise_smooth[] = {
  {   0 ,   0 },
  {  10 ,   8 },
  {  18 ,  17 },
  {  30 ,  45 },
  {  45 ,  97 },
  {  68 , 194 },
  {  80 , 225 },
  {  86 , 232 },     // the overshoot
  {  97 , 230 },
  { 100 , 230 },     // at rest
  {   0 ,   0 },
};

// As rise_smooth, but with the pause halfway where the signalman regrips the lever.
const curvePoint_t rise_pause[] = {
  {   0 ,   0 },
  {  10 ,   8 },
  {  18 ,  17 },
  {  30 ,  45 },
  {  45 ,  97 },
  {  50 , 115 },     // the pause starts at half the stroke
  {  85 , 115 },     // and lasts 0,35s
  { 103 , 194 },
  { 115 , 225 },
  { 121 , 232 },     // the overshoot
  { 132 , 230 },
  { 135 , 230 },     // at rest
  {   0 ,   0 },
};

// Lowering the arm while it stays coupled to the drive: it is guided all the way down and comes
// to rest against the stop without bouncing.
const curvePoint_t fall_smooth[] = {
  {   0 , 230 },
  {  16 , 208 },
  {  34 , 172 },
  {  50 , 130 },
  {  70 ,  72 },
  {  86 ,  26 },
  {  96 ,   4 },
  { 104 ,   0 },     // at rest, against the stop
  {   0 ,   0 },
};

// Lowering the arm after the Signalfluegelkupplung released it: the arm falls by its own weight,
// hits the stop and bounces. The bounce reaches 12% of the stroke. The recordings show a second,
// much smaller bounce as well, but that one is hardly larger than the measuring error, and it
// would make the movement half a second longer. It is therefore left out.
const curvePoint_t fall_bounce[] = {
  {   0 , 230 },
  {  16 , 210 },
  {  33 , 176 },
  {  46 , 140 },
  {  68 ,  66 },
  {  86 ,  14 },
  {  94 ,   0 },     // first touch: the true mechanical stop
  { 110 ,  19 },
  { 128 ,  28 },     // top of the bounce
  { 148 ,  26 },
  { 170 ,   6 },
  { 180 ,   0 },     // touches the stop again
  { 190 ,   0 },     // at rest, against the stop
  {   0 ,   0 },
};


// -----------------------------------------------------------------------------------------------
// The array with (pointers to) the predefined curves. If the array below gets modified, don't
// forget to modify NUMBER_OF_LAST_CURVE and the curve indexes in curve_data.h as well.
const curvePoint_t *PredefinedCurves[] = {
  rise_smooth,   // 0
  rise_pause,    // 1
  fall_smooth,   // 2
  fall_bounce   // 3
};