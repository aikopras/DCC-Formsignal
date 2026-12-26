//******************************************************************************************************
//
// File:      lamp.h
// Author:    Aiko Pras
// History:   2026/08/29 V1.0 - Initial version for the Formsignal decoder
//
// Purpose:   The signal lamp: switching it on and off, and adjusting its brightness.
//
// The lamp is switched by output 3 of the decoder address. It has two brightness values, each with
// its own CV: LampMaxHp0 (red) and LampMaxHp1 (green; Hp1 as well as Hp2). See signal_CVs.h why.
// Both can be adjusted with a handheld, using F5 and F6; see configure.h.
//
// show() tells the lamp for which aspect it is lit. The main loop calls it as often as possible,
// with the aspect that FormSignal::lampAspect() returns: during a movement that value changes
// halfway, which is when the other coloured window should be in front of the lamp.
//
// While the brightness is being adjusted the lamp is lit, whether output 3 had switched it on or
// not, since there is nothing to judge otherwise. No accessory command is processed while the
// decoder is in configuration mode, so the state the lamp should return to afterwards cannot
// change in the meantime; restoreBrightness() therefore simply puts it back.
//
// The brightness is only written to EEPROM after F0 is pushed. Between setBrightness() and
// saveBrightness() the value the lamp is lit with thus differs from the one in the CV, and
// restoreBrightness() is what brings the two together again - either by reading back the value
// that was saved, or by undoing what was not.
//
//******************************************************************************************************
#pragma once
#include <Arduino.h>


class Lamp {
  public:
    void init(uint8_t aspect);              // Sets the pin, and reads the brightness from the CVs
    void set(bool on);                      // Switches the lamp on or off (output 3)
    void show(uint8_t aspect);              // Selects the brightness that belongs to this aspect
    void setBrightness(uint8_t value);      // Brightness for the current aspect. Lights the lamp
    void saveBrightness();                  // Makes the current brightness permanent (F0)
    void restoreBrightness();               // Back to the stored values, and to the state of set()

  private:
    void update();                          // Lights the lamp, or switches it off

    uint8_t brightness[2];                  // 1..255 - [0] for Hp0 (red), [1] for Hp1 / Hp2 (green)
    uint8_t window;                         // Index of brightness: the window in front of the lamp
    bool isOn = true;                       // What output 3 asked for. The lamp starts lit
};
