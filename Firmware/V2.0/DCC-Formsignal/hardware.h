// *******************************************************************************************************
// File:      hardware.h
// Author:    Aiko Pras
// History:   2026/08/24 V1.0 - Initial version for the DCC-Formsignal decoder board (2025/07/19)
//
// Purpose:   DCC Formsignal decoder - Pin and EEPROM details for the ATtiny1616 board
//
// The pin assignment below was taken from the EasyEda schematic (SCH_DCC-Formsignal-decoder):
// PA2 (pin 1) : Button       (onboard programming button)
// PA3 (pin 2) : LED-DEC      (onboard red decoder LED, active high via R21)
// PA5 (pin 6) : DCC_IN       (DCC input, via 47k / schottky clamp)
// PA6 (pin 7) : ACK          (DCC ACK, drives Q61 which loads the DCC signal)
// PA7 (pin 8) : STEP2        (STEP for the second, external A4988 module)
// PB5 (pin 9) : DIR2         (DIR for the second, external A4988 module)
// PB4 (pin 10): ENABLE2      (ENABLE# for the second, external A4988 module)
// PB3 (pin 11): RxDmon       (Serial monitor RxD - default USART0 pin)
// PB2 (pin 12): TxDmon       (Serial monitor TxD - default USART0 pin)
// PB1 (pin 13): LED1         (drives Q1: LED / LAMP outputs, powered from VMAX)
// PC0 (pin 15): ENABLE       (ENABLE# of the onboard A4988)
// PC1 (pin 16): DIR          (DIR of the onboard A4988)
// PC2 (pin 17): STEP         (STEP of the onboard A4988)
//
// The A4988 MS1..MS3 pins are tied to GND: the driver operates in FULL STEP mode.
// The A4988 ENABLE# input is active LOW: a LOW signal enables the motor outputs.
// SLEEP# and RESET# are tied together and pulled up to 5V: the driver is always awake.
//
// Compile settings:
// =================
// The following settings are used (under the Tools section of the Arduino IDE):
// - Board: megaTinyCore - ATtiny3216/1616/1606/816/806/416/406
// - Chip: ATtiny1616
// - Clock: Default, which is 20 MHz (internal)
// - millis()/micros(): Default, which is TCD0 for the ATtiny1616.
// - Programmer: Serial UPDI (via the UPDI-Pogo-3 connector CON1)
// - Ensure that the RSBus library is modified to RSBUS_USES_SW (see below)
//
// The clock speed matters for more than just the speed of the code: the core sets the prescaler
// of TCA0 to /64 for every clock speed above 5 MHz, and stepGenerator runs TCB1 from that same
// prescaler. See tickTable.h, which turns that into the length of a single timer count.
//
// ******************************************************************************************************
#pragma once
#include <Arduino.h>

// The default setting for the RSBus library for the ATtiny processor is to use TCB1. Even though this
// software tells the RSBus library to not attach the TCB1, the RSBus library still claims the TCB1
// Interrupt vector, resulting into linker errors. To avoid these errors, edit the RSBusVariants.h file
// within the RSBus library, and uncomment the line #define RSBUS_USES_SW. This #define tells the RSBus
// library to not use any of the hardware timers, thus to not claim the TCB1 Interrupt Vector.
#include <RSbusVariants.h>
#if defined(RSBUS_USES_SW_TCB1) || defined(RSBUS_USES_HW_TCB1)
  #error "RSbus claims the TCB1 interrupt vector. Uncomment RSBUS_USES_SW in RSbusVariants.h"
#endif

// Number of stepper motors
// Stepper 0 is the onboard A4988; stepper 1 is an external A4988 module connected
// to the STEP2 / DIR2 / ENABLE2 solder pads.
#define NUMBER_OF_STEPPERS    2

// Pins for the two decoder core functions (passed to decoderHardware.init())
#define DCC_PIN               PIN_PA5
#define ACK_PIN               PIN_PA6
#define LED_PIN               PIN_PA3
#define BUTTON_PIN            PIN_PA2

// Pins for the onboard A4988 (stepper 0)
#define STEPPER0_STEP_PIN     PIN_PC2
#define STEPPER0_DIR_PIN      PIN_PC1
#define STEPPER0_ENABLE_PIN   PIN_PC0

// Pins for the external A4988 module (stepper 1)
#define STEPPER1_STEP_PIN     PIN_PA7
#define STEPPER1_DIR_PIN      PIN_PB5
#define STEPPER1_ENABLE_PIN   PIN_PB4

// The A4988 ENABLE# input is active LOW (board / driver dependent constant)
#define STEPPER_ENABLE_VALUE  0

// STEPPERx_DIR_VALUE provides the direction pin value. The two steppers have opposite direction
#define STEPPER0_DIR_VALUE    0
#define STEPPER1_DIR_VALUE    1

// Lamp specific settings
// The lamp output (Q1). A HIGH signal switches the LED / LAMP outputs on.
#define LAMP_PIN              PIN_PB1

// Serial monitor. The ATtiny1616 USART0 default pins are PB2 (TxD) and PB3 (RxD),
// which match the TxDmon / RxDmon nets on the board.
#define Monitor               Serial

// The number of steps the microstepper can take. 
// The tested steppers support 200 steps per mm, and have a maximum total travel distance of 8,7 mm,
// corresponding to 1740 steps maximum. Of these, in practice roughly 700 were used for the Viessmann
// semaphores. MAX_TOTAL_STEPS is therefore set to 800.
// Note: different microsteppers may require a different value. 
#define MIN_TOTAL_STEPS      200U           // Lower limit
#define MAX_TOTAL_STEPS      800U           // Upper limit

//*****************************************************************************************************
// EEPROM specific settings and usage - Do not edit below!
//*****************************************************************************************************
// The ATtiny1616 has 256 bytes of EEPROM. As opposed to the AVR-Servo decoder there is no room
// for curves in EEPROM; only the predefined curves in flash (curve_data.cpp) can be used.
//
//   0      1 .. 32        33 .. 43         44 .. 63     64     65      66 .. 255
// +---+--------------+---------------+---------------+-----+-------+--------------+
// | I | generic CVs  | decoder CVs   |     free      |  #  | Boots |    Buffer    |
// +---+--------------+---------------+---------------+-----+-------+--------------+
//  <----------- written by setDefaults() ------------> <---- survives a reset --->
//
// Contents of the EEPROM:
// - The first EEPROM byte indicates if the EEPROM has been initialised (the value 0b01010101)
// - Bytes 1..32 hold the generic CVs, as defined by the AP_DCC_Decoder_Core library
// - Bytes 33..43 hold the CVs of this decoder; see signal_CVs.h
// - Byte 64 holds the number of steppers that this board is able to support (a hardware fact)
// - Byte 65 holds the number of boots; see circular_buffer.h for details
// - The remaining bytes form the circular buffer, which stores the aspect (Hp0, Hp1 or Hp2) the
//   signal was showing. The goal of this buffer is to improve EEPROM endurance.
//
// Why this split at byte 63:
// The library writes the CV default values to EEPROM bytes 0..63 whenever setDefaults() is called,
// thus on a new decoder, after a long push of the programming button, or after writing 0x0D to CV8.
// By placing the decoder CVs below that boundary, they are restored to their defaults as well.
// The number of steppers, the boots counter and the circular buffer are placed above it, so they
// are NOT touched: the board constant cannot be overwritten, and the signal remembers its last
// position across a reset.
//
//*****************************************************************************************************
// On the tinyAVR series (megaTinyCore) the toolchain headers (iotn1616.h) already define
// EEPROM_SIZE (256U). On some cores EEPROM_SIZE may be absent, and is derived from E2END. 
// Therefore only define it if it does not yet exist.
#if !defined(EEPROM_SIZE)
  #define EEPROM_SIZE                  (E2END + 1)
#endif

#if (EEPROM_SIZE < 256)
  #error At least 256 bytes of EEPROM needed!
#endif

// The bytes that must stay above 63, so that setDefaults() leaves them untouched.
#define EEPROM_STEPPER_COUNT_INDEX     64
#define EEPROM_BOOTS_INDEX             65

#define TEMP_SIZE_CIRCULAR_BUFFER      (EEPROM_SIZE - EEPROM_BOOTS_INDEX - 1)

// The stored circular buffer indexes are 8 bit. Avoid Overflow. The value 255 must be avoided: 
// CircularBuffer::init() treats a boots counter of 255 as "EEPROM erased", so it can never be a valid buffer position.
#if (TEMP_SIZE_CIRCULAR_BUFFER > 254)
  #define SIZE_CIRCULAR_BUFFER         254    
#else
  #define SIZE_CIRCULAR_BUFFER         TEMP_SIZE_CIRCULAR_BUFFER
#endif