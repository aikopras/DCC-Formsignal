// *****************************************************************************************************
//
// File:      DCC-Formsignal.ino
// Author:    Aiko Pras
// History:   2026/08/29 V1.0 - Initial version
//
// Purpose:   DCC Formsignal (semaphore) decoder. An ATtiny1616 controls an A4988 stepper driver,
//            which moves the arm of a Formsignal via a (AliExpress) mini stepper motor.
//            The board provides STEP2 / DIR2 / ENABLE2 pads for a second, external A4988 module.
//
// Processor:   ATtiny1616 (megaTinyCore)
// Programmer:  Serial UPDI (see hardware.h for compile settings)
// Decoder PCB: DCC-Formsignal-decoder V1.0 and V1.1 (https://github.com/aikopras/DCC-Hardware)
//
// This decoder uses the AP_DCC_Decoder_Core library, but without RS-Bus feedback.
// The board is not specified as part of the core library's boards.h definitions, nor is
// the decoder type known to the core library. Therefore all pins and decoder specific CVs
// are defined here, as part of this sketch. Note that hardware.h also holds the compile
// settings this decoder needs, including a modification to the RSbus library.
//
// Decoder address and outputs
// ===========================
// The decoder listens to a single decoder address, which has 4 outputs (turnouts):
// - output 1 selects between Hp0 and Hp1 (only the upper arm moves)
// - output 2 selects between Hp0 and Hp2 (both arms move)
// - output 3 controls the signal lamp (position 1 = on, see lamp.h)
// - output 4 performs a home operation: both arms drive against their mechanical stop
//
// This .ino sketch is the only part of the decoder that knows about DCC. It translates the 
// accessory commands into aspects, and tells the FormSignal object; what aspect it should show.
//
// How a command becomes an aspect
// ===============================
// A command station sends an aspect as one or two commands; in case of two, a few hundred
// milliseconds apart. Each command is repeated a number of times (Forward Error Correction).
// How many commands are sent, in what order they arrive, and when a repetition comes in, may
// vary.
//
// Each of those commands addresses output 1 or output 2, and tells it to go to position 0 or 1.
// The decoder therefore does not act on the last received command, but remembers the position
// of both outputs in the variable newAspect: bit 0 for output 1 (Hp1), bit 1 for output 2 (Hp2). 
// A command writes its own bit and leaves the other one alone, so an output that was not addressed 
// keeps its position, a repetition writes the bit it already held, and either order gives the same
// result. If both bits are set, the aspect will be interpreted as Hp2, both clear means Hp0.
//
// Once ASPECT_DELAY has passed without a new command, the variable newAspect tells what the
// signal should show. The arms start moving once possible previous movements have come to an end.
//
// Hp0, Hp1 and Hp2
// ================
// A real signal always goes from Hp0 to Hp1 or Hp2, or back; Hp1 to Hp2 directly is not something
// real signals can do. However, if the decoder receives such illegal command Hp1 <-> Hp2, the 
// decoder goes to Hp0 first, and the second movement follows once the first one has finished.
//
// Arm movements
// =============
// The shape and the timing of a movement were derived from video recordings of real semaphores
// (see curve_data.cpp). Which of those curves is used depends on the way the prototype of this
// signal is operated - by a local motor, or from a signal box - which the user selects as a
// scenario. See signal_CVs.h.
//
// A stepper is an open loop device, so the aspect the signal was showing is stored in EEPROM,
// in a circular buffer to reduce wear-out (see circular_buffer.h). After power-up the position
// of the arms is thus known again. If it is not - after step loss, or after an arm was moved by
// hand - output 4 or the handheld restores it.
//
// Configuration
// =============
// The speed of the movement, the Hp2 position, the scenario and the lamp brightness can be 
// configured via a handheld, using loco-address 7000 + decoder address. 
// For details, see configure.h.
//
// *****************************************************************************************************
#include <Arduino.h>                   // For general definitions
#include <AP_DCC_Decoder_Core.h>       // For hardware, dcc, accCmd, cvValues, ...
#include <AP_DccTimer.h>               // To wait until the commands have stopped coming in
#include "hardware.h"                  // The pin and EEPROM specific details
#include "Signal.h"                    // Moves the arms (Signal) of the signal
#include "signal_CVs.h"                // CVs specific for this decoder
#include "circular_buffer.h"           // Storage for the stepper positions in EEPROM
#include "lamp.h"                      // The signal's lamp
#include "configure.h"                 // Allows configuration via the handheld


// Define a new decoder type. Types starting with 1110 are user defined
#define DECODER_TYPE 0b11100001        // Formsignal (stepper) decoder 
#define SOFTWARE_VERSION 20

// The time (ms) the decoder waits after the last accessory command, before it moves the arms.
// It should be longer than the interval between the two commands that make up an aspect.
#define ASPECT_DELAY  500

// The bits of newAspect: one per output. Their values match Hp1 and Hp2 (see Signal.h)
#define OUTPUT1_BIT   0b01             // output 1 holds Hp1: only the upper arm is raised
#define OUTPUT2_BIT   0b10             // output 2 holds Hp2: both arms are raised

// ******************************************************************************************************
FormSignal formSignal;                 // translates DCC commands into stepper movements
CircularBuffer storedAspect;           // saves the signal state (Hp0, Hp1, Hp2) into the circular buffer
Lamp signalLamp;                       // Object to switch and configure the signal's lamp
Configure handheldConfig;              // Object that takes care of configuration via the handheld

DccTimer aspectTimer;                  // Runs while accessory commands are still coming in
uint8_t newAspect;                     // The position of both outputs, as two bits
bool pendingAspect = false;            // newAspect has not been shown by the arms yet

//******************************************************************************************************
void setup() {
  // Step 1: Serial monitor (USART0: TxD = PB2 / TxDmon, RxD = PB3 / RxDmon)
  delay(100);
  Monitor.begin(115200);
  delay(200);
  //
  // Step 2: Store the number of steppers this board supports.
  // This CV allows an external CV reader to determine the number of supported steppers
  // It is for information only (read-only), modification doesn't change behaviour.
  cvValues.write(EEPROM_STEPPER_COUNT_INDEX, NUMBER_OF_STEPPERS);
  //
  // Step 3: Set the default CV values (1..63)
  // Decoder type (DecType) and software version are set using cvValues.init().
  // After init() is called, the decoder specific CV defaults are set below.
  // Updated values take effect after setDefaults() is called, either by a long push of the
  // onboard programming button, or by a CV-POM or CV-SM message to CV8 (VID).
  cvValues.init(DECODER_TYPE, SOFTWARE_VERSION);
  SetDefaultCVs();
  //
  // Step 4: initialise the dcc object and the common hardware (LED, button, ACK).
  // In case the EEPROM wasn't initialised yet, the CV values (1..63) get initialised as well.
  decoderHardware.dccPin = DCC_PIN;
  decoderHardware.ackPin = ACK_PIN;
  decoderHardware.ledPin = LED_PIN;
  decoderHardware.buttonPin = BUTTON_PIN;
  decoderHardware.rsBusRX = PIN_UNDEFINED;   // enforce that this decoder never uses RS-Bus
  decoderHardware.init();
  //
  // Step 5: For testing purposes it may be necessary to clear the circular buffer.
  // Note: this may also be necessary when the EEPROM previously held other data.
  // storedAspect.clear();   // Uncomment for testing
  //
  // Step 6: Initialise reading from the circular buffer. The main task is to read the previous
  // position values from EEPROM, which involves some extra steps in case the EEPROM was erased.
  // Note: init() of storedAspect (step 6) must be performed before that of signal (step 7)
  uint8_t lastAspect = storedAspect.init();
  //
  // Step 7: Initialise the Signal, which translates DCC signals into microstepper movements.
  // This is the central part of this specific decoder.
  // See Signal for details 
  formSignal.init(lastAspect);
  //
  // Step 8: The outputs start in the position that belongs to the aspect the arms are showing,
  // so that nothing moves until a command actually arrives. Note that setTime() also starts the
  // timer, which is why it is stopped right away.
  newAspect = formSignal.aspect();
  aspectTimer.setTime(ASPECT_DELAY);
  aspectTimer.stop();
  //
  // Step 9: Initialise the lamp
  signalLamp.init(formSignal.aspect());
  // 
  // For debugging, uncomment any of the following lines
  //printinfo();
  //storedAspect.printEEPROM();   // For debugging
}


//******************************************************************************************************
// Store the position of one of the two outputs that determine the aspect.
//
// output 1 holds Hp1 and output 2 holds Hp2; each command writes its own bit, and leaves the
// other one alone. A repeated command therefore writes the value that bit already held, and the
// order in which the two commands of an aspect arrive does not matter.
//
// The timer is only restarted if something actually changed. Without that test a command station
// that keeps repeating its commands would postpone the movement over and over again.
//
// The InvertDir CV reverses the meaning of both output positions, for the case that the command
// station or the PC program numbers them the other way around.
//******************************************************************************************************
void cmdToBits(uint8_t turnout, uint8_t position) {
  if (ReadCV(InvertDir)) position = !position;
  uint8_t previous = newAspect;
  uint8_t mask = (turnout == 1) ? OUTPUT1_BIT : OUTPUT2_BIT;
  if (position) newAspect |= mask;
    else newAspect &= ~mask;
  if (newAspect != previous) aspectTimer.restart();
}


//******************************************************************************************************
// The aspect that belongs to the position of both outputs. output 2 wins: it raises both arms,
// which includes what output 1 asks for.
//******************************************************************************************************
uint8_t bitsToAspect() {
  if (newAspect & OUTPUT2_BIT) return Hp2;
  if (newAspect & OUTPUT1_BIT) return Hp1;
  return Hp0;
}


//******************************************************************************************************
// Show what the outputs ask for, once the commands have stopped coming in and the arms have come
// to rest. Called from the main loop, as often as possible.
//
// pendingAspect keeps standing until the arms really show the aspect. A movement is therefore
// never disturbed, and a command that arrived during one is not lost: it is performed as soon as
// the arms are ready. That also takes care of Hp1 <-> Hp2, which the prototype can only do via
// Hp0: the first movement brings the signal to Hp0, and since pendingAspect keeps standing, the
// next iteration performs the second one.
//******************************************************************************************************
void updateSignal() {
  if (aspectTimer.expired()) pendingAspect = true;    // expired() returns true only once
  if (!pendingAspect) return;                         // Nothing was asked for
  if (!formSignal.isReady()) return;                  // The arms are still moving
  //
  uint8_t wanted = bitsToAspect();
  if (wanted == formSignal.aspect()) {                // The arms are already where they should be
    pendingAspect = false;
    return;
  }
  if ((wanted != Hp0) && (formSignal.aspect() != Hp0)) {
    formSignal.set(Hp0);                              // Hp1 <-> Hp2 goes via Hp0. The wish keeps
  }                                                   // standing, so we return here once ready
  else {
    formSignal.set(wanted);
    pendingAspect = false;
  }
  storedAspect.save(formSignal.aspect());             // Save what the signal really shows
}


//******************************************************************************************************
void loop() {
  uint8_t turnout;                                     // The turnout output (1..4)
  // Step 1: Check if we are in normal mode or configuration mode
  if (handheldConfig.inactive()) {                     // We are in normal mode for signal operation
    if (dcc.input()) {                                 // Any DCC command received?
      switch (dcc.cmdType) {

        case Dcc::MyAccessoryCmd:
          // printAccessoryDetails();                  // for debugging
          if (accCmd.activate) {                       // the deactivate should be ignored
            // To what "output" is the Accessory Command directed?
            turnout = accCmd.turnout;                  // turnout = 1..4
            if (turnout <= 2)                          // the outputs for the signals
              cmdToBits(turnout, accCmd.position);
            else if (turnout == 3) {                   // Switch Lamp / LED on and off
              signalLamp.set(accCmd.position);
            }
            else if (turnout == 4) {                   // Perform a homing operation
              formSignal.home();
              newAspect = Hp0;                         // Homing leaves the arms against their stop,
              pendingAspect = false;                   // so no movement should follow
              storedAspect.save(formSignal.aspect());  // Save what the signal really shows
            }
            onBoardLed.activity();                     // Flash the LED once
          }
        break;

        case Dcc::MyPomCmd:
          cvProgramming.processMessage(Dcc::MyPomCmd);
        break;

        case Dcc::SmCmd:
          cvProgramming.processMessage(Dcc::SmCmd);
        break;

        case Dcc::MyLocoF9F12Cmd:
          // Check if F9 is pushed and we need to switch to configuration mode
          handheldConfig.checkStart(locoCmd.F9F12);
        break;

        default:
          // nothing
        break;
      };                             // end switch
    };                               // end of DCC input
    //
    // Move the arms, if the switches ask for an aspect the signal is not showing yet
    updateSignal();
  }                                  // end of normal mode
  else {                             // This is the mode to configure stepper speed and position
    if (dcc.input()) {               // Any DCC command received?
      switch (dcc.cmdType) {
        case Dcc::MyLocoSpeedCmd:  handheldConfig.setSpeed(locoCmd.speed, locoCmd.forward); break;
        case Dcc::MyLocoF0F4Cmd:   handheldConfig.setF0F4(locoCmd.F0F4); break;
        case Dcc::MyLocoF5F8Cmd:   handheldConfig.setF5F8(locoCmd.F5F8); break;
        case Dcc::MyLocoF9F12Cmd:  handheldConfig.setF9F12(locoCmd.F9F12); break;
        default: break;              // Nothing
      };
    };                               // end of DCC input
    handheldConfig.checkConfig();    // Should be called as frequent as possible
  };                                 // end of config mode
  //  
  // The brightness of the lamp may differ between red and green, and thus change during a movement
  signalLamp.show(formSignal.lampAspect());
  //
  // As frequent as possible check if the programming button is pushed, and if the status
  // of the onboard LED should be changed.
  decoderHardware.update();
};


//******************************************************************************************************
// Some print routines for debugging
//******************************************************************************************************
void printinfo() {
  Monitor.println("");
  Monitor.println();
  Monitor.println("Formsignal Decoder");
  Monitor.print("Software version: "); Monitor.println(SOFTWARE_VERSION);
  if (cvValues.addressNotSet()) {Monitor.println("Address not set");}
    else {Monitor.print("Decoder Address: "); Monitor.println(cvValues.storedAddress());}
  Monitor.print("Number of steppers: "); Monitor.println(NUMBER_OF_STEPPERS);
  Monitor.println("");
}

void printAccessoryDetails() {
  Monitor.println("");
  Monitor.print("Output address: ");
  Monitor.print(accCmd.outputAddress);
  Monitor.print(", Position: ");
  if (accCmd.position == 1) Monitor.println("+ (1)");
  else Monitor.println("- (0)");
};