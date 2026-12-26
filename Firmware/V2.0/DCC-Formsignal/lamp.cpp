//******************************************************************************************************
//
// File:      lamp.cpp
// Author:    Aiko Pras
// History:   2026/08/29 V1.0 - Initial version for the Formsignal decoder
//
// The signal lamp. To get a high-level understanding of what this class does, see lamp.h.
//
//******************************************************************************************************
#include <Arduino.h>
#include "hardware.h"                       // For LAMP_PIN
#include "signal_CVs.h"                     // For ReadCV() and WriteCV()
#include "Signal.h"                         // For the aspects
#include "lamp.h"

#define RED    0                            // Index of brightness: Hp0
#define GREEN  1                            // Index of brightness: Hp1 and Hp2


void Lamp::init(uint8_t aspect) {
  pinMode(LAMP_PIN, OUTPUT);
  window = (aspect == Hp0) ? RED : GREEN;
  restoreBrightness();                      // Read the lamp CVs, and light the lamp
}


void Lamp::set(bool on) {
  isOn = on;
  update();
}


void Lamp::show(uint8_t aspect) {
  uint8_t newWindow = (aspect == Hp0) ? RED : GREEN;
  if (newWindow == window) return;          // Nothing changed
  window = newWindow;
  update();
}


void Lamp::setBrightness(uint8_t value) {
  // The lamp is lit unconditionally: a brightness that cannot be seen cannot be judged.
  brightness[window] = value;
  analogWrite(LAMP_PIN, value);
}


void Lamp::saveBrightness() {
  WriteCV(LampMaxHp0, brightness[RED]);
  WriteCV(LampMaxHp1, brightness[GREEN]);
}


void Lamp::restoreBrightness() {
  // Called when F5 or F6 is released, both after a save and after a cancel: reading the CVs back
  // gives the stored values in the first case, and undoes the change in the second.
  brightness[RED] = ReadCV(LampMaxHp0);
  brightness[GREEN] = ReadCV(LampMaxHp1);
  update();
}


void Lamp::update() {
  analogWrite(LAMP_PIN, isOn ? brightness[window] : 0);
}
