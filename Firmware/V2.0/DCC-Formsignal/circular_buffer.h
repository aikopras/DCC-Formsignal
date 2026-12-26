//*****************************************************************************************************
//
// File:      circular_buffer.h
// Author:    Aiko Pras
// History:   2026/08/24 V1.0 - Taken from servo_position.h (AVR-Servo-3) and modified for aspects
//
// To store a single byte in EEPROM, in such a way that the wear-out gets reduced / EEPROM
// endurance gets improved. What that byte means is of no concern here; the main sketch uses it
// to remember the aspect the signal was showing before the power went off.
//
// EEPROM endurance for most AVR processors is specified to be 100.000. This number is guaranteed
// under all operational circumstances. Lower temperature, or lower voltage, increases this number.
// Wear-out is specified at byte level, and states how often an individual byte can be (re)written.
// If a value is stored in a circular buffer with a size of 128, the endurance is increased with a
// factor 128.
//
// This is exactly the idea that we follow here. The key question, however, is how to know which
// cell in the circular buffer holds the value (thus holds an index into the buffer).
//
// The core idea is to have a location in EEPROM, called numberOfBoots, that holds a pointer
// to the cell in the circular buffer that holds the latest value.
// Every time the decoder starts (resets, power-up), the numberOfBoots gets incremented by one.
// Once the decoder has started, the value is always written to the same byte in the circular
// buffer. The assumption is that the decoder is started only once a day, but that during that
// day the value changes many times.
//
// Below the basic algorithm in more detail.
// At start-up, as part of setup(), the value of numberOfBoots is read from EEPROM, as well as the
// contents of the circular buffer location that numberOfBoots points to.
// NumberOfBoots gets updated after the first EEPROM write, thus after the first accessory command. 
// The idea to update numberOfBoots after the first accessory command, and not as part of setup(), 
// is to avoid unnecessary EEPROM writes in case the decoder is powered on, but not being used.
//
// NumberOfBoots, and the circular buffer itself, will be stored at the end of the EEPROM space.
// The file "hardware.h" defines SIZE_CIRCULAR_BUFFER as well as EEPROM_BOOTS_INDEX.
//
// The value is stored at the index where the contents of EEPROM_BOOTS_INDEX points to.
//
// Once the end of the circular buffer is reached, we continue at the start of the circular buffer.
//
// An erased EEPROM byte holds 255. That value therefore means "nothing has been stored yet", and
// read() returns 0 instead. The caller should make sure that 0 is a safe value to start with.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>
#include "hardware.h"


class CircularBuffer {
  public:
    uint8_t init();                           // Should be called by setup() in the main sketch.
                                              // Returns the value that was stored before, or 0
    void save(uint8_t value);                 // Should be called after the value has changed

    void clear();                             // Can be called if the EEPROM gets (re)initialised
    void printEEPROM();                       // Only for testing

  //====================================================================================================
  private:
    void incrementNumberOfBoots();            // Will be called after the first save
    void writeValue();                        // Copy the current value to EEPROM

    bool firstCall;                           // The processor just got powered up / reset / reflashed
    uint8_t numberOfBoots;                    // 1 .. SIZE_CIRCULAR_BUFFER
    uint8_t currentValue;                     // The value as it stands in EEPROM
    uint16_t index;                           // Index into the circular buffer, to the stored value
};
