[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# DCC Formsignal Decoder

<img src="Firmware/V2.0/extras/figures/Signal-Hp0-Hp1.jpg" align="right" width="220" hspace="30" alt="Formsignal at Hp0 and at Hp1">

DCC accessory decoder for a Formsignal (semaphore signal), for boards with the ATtiny1616 processor. The arms are moved by (AliExpress) mini stepper motors, driven via A4988 stepper drivers.

The arm movements follow curves derived from video recordings of real semaphores (see this [discussion on the Stummiforum](https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019), in German). These curves describe the position of the arm as a function of time, including the overshoot at the end of the movement and the subsequent bounce against the mechanical stop. Three pairs of curves are included: one for a local motor, one for a signal operated remotely from a signal box by wire, and one for the same arrangement with a regrip. Which pair is used is determined by a CV and can be easily configured (see below).

## Basic operation

The decoder listens to a single accessory decoder address, and supports four outputs:

| Output | Function |
|---|---|
| 1 | The upper arm |
| 2 | Both arms |
| 3 | The signal lamp, on or off |
| 4 | Homing: both arms are driven against their mechanical stop |

Outputs 1 and 2 together determine which aspect is shown:

| Aspect | Output 1 | Output 2 |
|---|---|---|
| Hp0 | 0 | 0 |
| Hp1 | 1 | 0 |
| Hp2 | 0 or 1 | 1 |

A command station may send an aspect as one or two commands; the order in which these commands arrive is irrelevant. The arms start moving 500 ms after the last command was received. If a movement is still in progress at the moment new commands are received, the decoder waits until the movement has completed.

Real semaphores always moves between Hp0 and Hp1 or Hp2; direct movements between Hp1 and Hp2 will not happen. However, if the decoder receives the request to move directly from Hp1 to Hp2, the movement is performed as two movements, via Hp0.

The aspect the signal is showing is stored in EEPROM, in a circular buffer to reduce wear-out.

A stepper motor has no position sensor: the decoder knows how many steps it has sent, but not the actual position of the arms. Steps can be lost if an arm is blocked or moved by hand, and the position is also lost if power fails halfway through a movement.

Small position errors correct themselves because every movement to Hp0 ends with some extra steps (defined by CV38) against the mechanical stop. Larger errors can be corrected using the homing function (output 4): both arms are driven down over the full stroke (plus the extra steps), until they reach the mechanical stop. The signal is then in the Hp0 position.

## Setting the decoder address

The accessory address to which the decoder responds can be set using the onboard button. The onboard LED is lit while the button is pressed. After the button is released the LED flashes fast, and the decoder uses the first accessory address it receives as its own address. The LED switches off once the address has been stored.

As long as no address has been set, the onboard LED flashes slowly: half a second on, half a second off.

Holding the button for 5 seconds resets all CVs to their initial values and deletes the decoder address. The stored aspect is not affected.


## Configuration

The speed of the arm movement, the Hp2 position of the arms, the scenario and the lamp brightness can be configured in three different ways:
- With the [Programmer Formsignal-POM](Programmer/V1.0/README.md) program, for macOS, Windows and Linux. This program also helps to install a signal: it sets the decoder address, and moves the motor to the position in which the wire should be fastened. It requires a Lenz LAN/USB interface (23151).
- With a handheld, such as the multiMOUSE or LH100.
- With Configuration Variables (CVs).

<details>
<summary><strong>Handheld configuration</strong></summary>

<br>

Configuration mode is entered by selecting loco address 7000 + the decoder address, and pushing F9
five times (3 x on, 2 x off) within three seconds. The onboard LED is switched on for as long as the
decoder is in configuration mode. Switching F9 off leaves configuration mode.

In configuration mode each of the functions F1..F6 selects what is being adjusted:

| Function | Adjusts |
|---|---|
| F1 | The speed of the movement |
| F2 | Drives the arms against their mechanical stop |
| F3 | The Hp2 position, thus the stroke |
| F4 | The scenario |
| F5 | The brightness of the lamp for Hp0 (red) |
| F6 | The brightness of the lamp for Hp1 and Hp2 (green) |
| F0 | Saves the setting of the function that is active |

Only one of the functions F1..F6 is active at a time: the first one that is switched on. If a second function is switched on while the first one is still active, it takes over once the first one is switched off. In every state, the locomotive speed is used to set the value.

The speed setting must first be returned to zero before it takes effect. This also applies when a function becomes active, and after F0 has been used to save the current value.

<p align="center">
  <img src="Firmware/V2.0/extras/StateMachine.png" alt="Configuration states" width="600">
</p>

**F2 - against the mechanical stop.** Both arms are driven against their mechanical stops and remain there. This is the position in which the wire of each arm should be clamped, making this the first step when mounting a signal. The higher the locomotive speed setting, the faster the arms move. Nothing is saved: the stop position is determined by the mechanical construction, not by a decoder setting.

**F3 - the Hp2 position.** The arms are raised and remain there. With the locomotive set to forward, both arms move slightly further up; with the locomotive set to reverse, they move slightly down. The higher the locomotive speed, the faster the arms move. The arms are adjusted together: what is set is the stroke, and the same stroke is applied to both arms. The stroke is correct when both arms are parallel, at approximately 45 degrees.

**F4 - the scenario.** The locomotive speed selects one of the three scenarios described below. Set the locomotive speed to 1, 2 or 3 to select scenario 1, 2 or 3 respectively. The signal continuously moves between Hp0 and Hp2, allowing the movement to be observed.

**F1 - the speed of the movement.** The signal continuously moves between Hp0 and Hp2. The locomotive speed does not directly set the movement speed, but the difference from the stored speed: at zero, the signal moves at the stored speed; the further the locomotive speed is set from zero, the larger the difference. Forward makes the movement faster, reverse makes it slower. A change takes effect on the next movement, not the current one.

**F5 and F6 - the brightness of the lamp.** F5 sets the brightness for Hp0 (red), F6 for Hp1 and Hp2 (green); with F6 the signal therefore moves to Hp1. Each of the 28 speed steps gives a fixed brightness: 1 is the darkest, 28 the brightest. The direction has no meaning, and at speed 0 the brightness does not change. Press F0 to save while the speed is still set: the brightness you see is the one that gets saved. The lamp is lit while it is being adjusted, regardless of the position of output 3.

**F0 - saving.** Saving is performed when F0 is switched on, storing the current setting in its corresponding CV. The signal does not move while F0 is on. Without F0, changes are temporary: switching a function key off restores the previously saved value.

</details>

<details>
<summary><strong>Configuration Variables</strong></summary>

<br>

CV 1..32 are the generic CVs of the AP_DCC_Decoder_Core library. The CVs below are specific for this
decoder, and can be read and written via Service Mode. Via PoM they can only be written, since the decoder has no RS-Bus feedback.

| CV | Name | Default | Range | Meaning |
|---|---|---|---|---|
| 33 | TotalStepsLow | 188 | - | The stroke of the movement, low byte |
| 34 | TotalStepsHigh | 2 | - | The stroke, high byte |
| 35 | Speed | 100 | 40..250 | Speed in hundredths; 100 is the speed of the recorded semaphores |
| 36 | Scenario | 2 | 1..3 | See the scenarios below |
| 37 | InvertDir | 0 | 0/1 | 1 = the two switch positions are interpreted the other way around |
| 38 | ExtraSteps | 10 | 0..255 | Steps driven against the mechanical stop, to compensate step loss |
| 39 | PowerWhenIdle | 0 | 0/1 | 0 = the A4988s are disabled between movements |
| 40 | PowerOnBefore | 0 | 0..210 | In ms, the A4988s are enabled before the first step |
| 41 | PowerOffAfter | 0 | 0..210 | In ms, the A4988s stay enabled after the last step |
| 42 | StepDelay | 10 | 0..255 | In 100us units, the minimum time between two steps |
| 43 | LampMaxHp0 | 128 | 1..255 | The brightness of the lamp when the signal shows Hp0 (red) |
| 44 | LampMaxHp1 | 128 | 1..255 | The brightness of the lamp when the signal shows Hp1 or Hp2 (green) |

**TotalSteps** is stored in two CVs and calculated as CV34 × 256 + CV33. The value is limited to a range of 200 to 800 steps. The default value of 700 corresponds to a stroke of 3.5 mm for a Viessmann semaphore driven by a microstepper with 200 steps/mm.

**Speed** is expressed as a percentage of the measured reference speed: 200 means twice as fast as the measured reference speed, while 50 means half as fast. The maximum speed is limited by StepDelay, not by this CV.

**PowerWhenIdle** determines whether the stepper drivers are enabled or disabled between movements. Since the microsteppers retain their position between movements, the default setting is disabled (0).

**StepDelay** is a property of the stepper motor. If a segment of a curve requires a higher step rate than the motor can handle, that segment is limited accordingly, and the movement takes slightly longer than prescribed by the curve.

</details>

## Scenarios

Mechanical semaphore signals can be operated in several ways. A motor may be mounted directly on the signal, resulting in a smooth movement from Hp0 to Hp1/Hp2. Alternatively, the signal may be wire-operated from a signal box by a signalman. In that case, a short bounce is often visible when the arm reaches its mechanical stop. A variation of this is where the signalman has to change his grip on the lever halfway through the movement, resulting in a brief pause.

| CV36 | Scenario | Movement |
|---|---|---|
| 1 | A local motor | A smooth movement in both directions |
| 2 | Wire-operated from a remote signal box | The arm falls back and bounces on its stop |
| 3 | As 2, with a regrip | A short pause while the arm is raised, where the signalman regrips the lever |

![Curves](Firmware/V2.0/extras/figures/formsignal-curves.png)

## Versions

| Part | Version | Remarks |
|---|---|---|
| [Firmware](Firmware/V2.0) | V2.0 | CV7 = 20 |
| [Programmer Formsignal-POM](Programmer/V1.0/README.md) | V1.0 | Uses the CV numbers of firmware V2.0 |
| [Board](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) | V1.1 | V1.0 boards use the same firmware |

## Software

The sketch itself is in the folder [Firmware/V2.0/DCC-Formsignal](Firmware/V2.0/DCC-Formsignal). It is written for the Arduino IDE with the
[megaTinyCore](https://github.com/SpenceKonde/megaTinyCore) board definitions, and requires the
[AP_DCC_Decoder_Core](https://github.com/aikopras/AP_DCC_Decoder_Core) library. RS-Bus feedback is not used.

| Setting | Value |
|---|---|
| Board | megaTinyCore - ATtiny3216/1616/1606/816/806/416/406 |
| Chip | ATtiny1616 |
| Clock | Default (20 MHz, internal) |
| millis()/micros() | Default (TCD0) |
| Programmer | Serial UPDI |

##### RSbus library #####

This decoder needs the TCB1 timer for its step generation. The RS-Bus library, which is automatically included by the core library on which this decoder relies, *claims* the TCB1 interrupt vector when used with an ATtiny1616, even though the decoder explicitly configures the RS-Bus pins as undefined, thereby instructing the library to not *use* the TCB1 timer itself.

To instruct the RS-Bus library to also release its *claim* on the TCB1 interrupt vector, uncomment the line `#define RSBUS_USES_SW` in the file `RSbusVariants.h` in the RS-Bus library directory. Without this change, compilation stops with an error message.

##### UPDI #####
The software can be flashed via UPDI. The PCB is designed for a 3-Pin Pogo-connector, providing the UPDI signal, GND and 5V (to allow flashing without external power). For flashing via UPDI, see the
[instructions on the megaTinyCore website](https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md).
![UPDI Pogo Pin](Firmware/V2.0/extras/figures/UPDI-Programmer.png)


## Hardware

The software runs on the DCC-Formsignal [decoder board](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) (V1.0 and V1.1), which uses an ATtiny1616 processor. The board includes an A4988 stepper driver for the upper arm. It also provides STEP2, DIR2 and ENABLE2 solder pads for connecting a second, external A4988 module to optionally drive a lower arm.

![PCB - both sides](https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/PCB-ready.jpg)

The motors are the mini stepper motors that are sold by AliExpress and others. The holder and the slider for these motors can be 3D printed; the files are in the [hardware repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal/3D-print) and on [Printables](https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1).

The decoder, the motor and its holder are mounted directly below the signal:

<img src="https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/Signal-with-decoder.jpg" width="450" alt="Decoder and motor below the signal">

[<img src="https://img.youtube.com/vi/WzQ2PCh7Bec/hqdefault.jpg" width="320" alt="Video: micro stepper in action">](https://www.youtube.com/watch?v=WzQ2PCh7Bec)

The signal lamp should be connected to the LED / LAMP solder pads, and is driven by a PWM signal. The red and the green LED of the Viessmann signals are in series, so both are always lit; the coloured window determines which one is seen. Since both may differ in brightness, the decoder uses a separate brightness for Hp0 (red) and for Hp1 / Hp2 (green). It switches between both halfway the movement of the arm.

The design of this board (schematic, PCB, production files and 3D files) is open source, and available in the [DCC-Hardware repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal).

## License
The software in this repository is licensed under the [GNU General Public License v3](LICENSE). The hardware has its own licenses; see the hardware repository.

## External links
- Implementation details of this decoder: [implementation.md](Firmware/V2.0/extras/implementation.md)
- AP_DCC_Decoder_Core library: https://github.com/aikopras/AP_DCC_Decoder_Core
- megaTinyCore board definitions: https://github.com/SpenceKonde/megaTinyCore
- UPDI programming: https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md
- A4988 datasheet: https://www.allegromicro.com/-/media/files/datasheets/a4988-datasheet.pdf
- Printed Circuit Board and 3D files: https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal
- Holder for the micro stepper on Printables: https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1
- Program to install and set the decoder: [Programmer Formsignal-POM](Programmer/V1.0/README.md)
- Discussion of this DCC Formsignal Decoder on the Beneluxspoor forum: https://forum.beneluxspoor.net/index.php?topic=108775.0 (in Dutch)
- My layout "Grenzbahnhof Gibtsnicht" on the Stummiforum: https://www.stummiforum.de/t209897f15-Grenzbahnhof-Gibtsnicht.html (in German)
- Discussion on how the arms of a real semaphore move: https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019 (in German)
- Video of a micro stepper in action: https://www.youtube.com/watch?v=WzQ2PCh7Bec
