//*****************************************************************************************************
//
// File:      circular_buffer.cpp
// Author:    Aiko Pras / Claude
// History:   2026/08/24 V1.0 - Taken from servo_position.cpp (AVR-Servo-3); used to store aspects
//
// To get a high-level understanding of what this code is supposed to do, see circular_buffer.h.
//
// incrementNumberOfBoots() is called only once, when the first accessory command takes place.
//
// Note: for the servo decoder an extra 10ms delay was needed after EEPROM writes, since
// spurious incorrect writes were observed, probably due to power issues while the motor moves.
// These delays are included as comments, in case problems are observed sometime in the future.
//
//******************************************************************************************************
#include "circular_buffer.h"
#include <EEPROM.h>

//******************************************************************************************************
//                                           Public methods
//******************************************************************************************************
uint8_t CircularBuffer::init() {                        // Called once from setup() in the .ino
  firstCall = true;
  // Step 1: Determine the numberOfBoots value
  numberOfBoots = EEPROM.read(EEPROM_BOOTS_INDEX);      // 1 .. SIZE_CIRCULAR_BUFFER
  // Check the validity of the obtained value. A possible case is that the EEPROM is erased or new.
  // In addition, we protect against values outside the valid range.
  if (numberOfBoots == 0 || numberOfBoots == 255 || numberOfBoots > SIZE_CIRCULAR_BUFFER) {
    numberOfBoots = 1;
  }
  // Step 2: Determine the index into the cyclic buffer that holds the value
  index = EEPROM_BOOTS_INDEX + numberOfBoots;           // EEPROM location for this decoder
  // Step 3: Read the value that was stored before, and hand it to the caller. An erased byte
  // holds 255, which means that nothing has been stored yet.
  currentValue = EEPROM.read(index);
  if (currentValue == 255) currentValue = 0;
  return currentValue;
};


void CircularBuffer::save(uint8_t value) {
  currentValue = value;
  if (firstCall) incrementNumberOfBoots();              // this also stores the value
  else writeValue();
}


void CircularBuffer::clear() {
  uint16_t i = EEPROM_BOOTS_INDEX;
  while (i < EEPROM_SIZE) {
    EEPROM.update(i, 255);
    i++;
  };
  firstCall = true;
  numberOfBoots = 1;                                    // the EEPROM is new, and nothing is stored yet.
  index = EEPROM_BOOTS_INDEX + numberOfBoots;
  currentValue = 0;
}


//******************************************************************************************************
//                                           Private methods
//******************************************************************************************************
void CircularBuffer::incrementNumberOfBoots() {         // Will be called after first save
  firstCall = false;                                    // make sure we are only called once!
  // Move the buffer index one place to the right
  if (numberOfBoots == SIZE_CIRCULAR_BUFFER)            // Overflow??
    numberOfBoots = 1;                                  // then wrap around
    else numberOfBoots++;                               // else move the buffer index one byte further
  index = EEPROM_BOOTS_INDEX + numberOfBoots;           // EEPROM location for this decoder
  // Fill the new cell before numberOfBoots points to it, so a power failure in between
  // leaves the previous cell valid instead of an empty one
  writeValue();
  EEPROM.update(EEPROM_BOOTS_INDEX, numberOfBoots);     // Save the new numberOfBoots
  // delay(10);                                         // Safety: to make EEPROM write reliable
};


void CircularBuffer::writeValue() {
  EEPROM.update(index, currentValue);
  // delay(10);                                         // Safety: to make EEPROM write reliable
  // The line below is for debugging only
  // Monitor.print(" CircularBuffer::writeValue: "); Monitor.println(currentValue);
};


//******************************************************************************************************
//                                                 For debugging
//******************************************************************************************************
void CircularBuffer::printEEPROM() {
  Monitor.print("EEPROM_SIZE: ");
  Monitor.println(EEPROM_SIZE);
  Monitor.print("EEPROM Boots index: ");
  Monitor.println(EEPROM_BOOTS_INDEX);
  Monitor.print("Number of Boots: ");
  Monitor.println(numberOfBoots);
  Monitor.print("Index position: ");
  Monitor.println(index);
  Monitor.print("Stored value: ");
  Monitor.println(EEPROM.read(index));
};