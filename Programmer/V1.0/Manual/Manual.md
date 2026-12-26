[🇬🇧 English](Manual.md) | [🇩🇪 Deutsch](Manual.de.md) | [🇳🇱 Nederlands](Manual.nl.md)

# Programmer-Formsignal-POM – Manual

## Main window ##
- **Semaphore DCC address**: the first of the four switch addresses of the decoder (1, 5, 9, ...). If you enter one of the other three addresses, the program changes it into the first. Below it the addresses that follow from it are shown.
- **Last set with this program**: the decoder can not be read, so the tabs show the values that were written with this program. "Not yet set" means that the default values of the decoder are shown.
- **LED ON**: the LED of the decoder flashes fast, to find the decoder on the layout. **RESTART** restarts the decoder.

The outputs of the decoder: the first switch address is Hp1, the second Hp2, the third the lamp, and the fourth moves the motor(s) to the zero point.

**SET** writes all values of that tab into the decoder. A red SET button means: values changed, but not yet written. The arm first moves to Hp0; then the values are written and the decoder is restarted. This takes several seconds, in which the window can not be used.

## Installation ##
The steps to be done once, from top to bottom.

1. **DCC address**: for a new decoder only (the red LED flashes slowly). Connect only one new decoder at a time, since all decoders without address take this address. A decoder that already has an address keeps it.
2. **Fasten the wire**: first choose the type of signal. TO ZERO POINT moves the motor against the upper limiter. Put the arm horizontal by hand, and tighten the screw.
3. **Adjust to 45°**: move the slider a little, or use - and +, and press SET. The arm then moves up by itself. Repeat this until the arm is at 45°.
4. **Test**: shows the aspects.

![Installation](Screenshots/Installation-1-en.png)

A signal with two arms that are moved by one motor:
![Two coupled arms](Screenshots/Installation-2-en.png)

A signal with a motor for each arm:
![Two motors](Screenshots/Installation-3-en.png)

## Signal ##
- **Movement**: smooth, like a signal with its own motor; bouncing, like a signal that is operated by wire; or bouncing with a pause while raising, as if the signalman regrips the lever.
- **Speed**: 100% is as fast as a real semaphore.
- **Brightness red (Hp0)** and **Brightness green (Hp1/Hp2)**: the red and the green LED may differ in brightness, so each has its own setting.

The test buttons show the settings that are in the decoder, thus press SET first.
![Signal](Screenshots/Signal-en.png)

## Other ##
These settings normally need not be changed.
- **Extra steps against the stop**: the number of steps the motor makes too many when moving to Hp0, so that lost steps are corrected.
- **Shortest time between two steps**: limits the speed of the motor. If the motor loses steps, increase this value.
- **Motor power on before / off after movement**: extra time in which the motor is powered.
- **Keep motors powered between movements**: the motor then holds its position, but gets warm.
- **Interchange + and -**: for command stations that number the positions the other way around.

![Other](Screenshots/Other-en.png)

## Overview ##
All signals of which settings have been saved, sorted by DCC address: the DCC address (the first of the four), the PoM address, the number of stepper motors and the date of the last change. The number of motors follows from the type of signal on the Installation tab.

Click on a line to select that signal; its address is then shown at the left, and the other tabs show its settings. The line of the selected signal is bold.

**Delete** removes the saved settings of the signal on that line. The decoder itself does not change; the program then shows the default values for this address again.
![Overview](Screenshots/Overview-en.png)

## Preferences ##
macOS: Preferences in the application menu; Windows and Linux: File → Preferences.
- **IP address** of the Lenz LAN/USB interface.
- **Saved settings of the signals**: the directory of the file `Formsignals.ini`. Choose for example a directory on a NAS to use the same settings on several computers. If the new directory has no such file yet, the existing file is copied to it. Don't use the program on two computers at the same time for the same signal.
- **Logfile** of the XpressNet library.
- **Language**: at the first start the language of the computer is used.

![Preferences](Screenshots/Preferences-en.png)

The preferences are stored in:
- macOS: `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`
- Windows: the registry, `HKEY_CURRENT_USER\Software\Programmer Formsignal-POM\Settings`
- Linux: `~/.config/Programmer Formsignal-POM/Settings.conf`

## If something does not work ##
- **The decoder does not react**: check the IP address and the DCC address. For a check, press LED ON.
- **PoM messages are sent, but nothing changes**: the program can not see whether the decoder received them. Is F9 of the handheld on? The decoder is then in its configuration mode and ignores PoM messages.
- **Another program or handheld changed the settings**: the values on the tabs may differ from those in the decoder. Press SET on each tab to write them again.
- **Hp0 and Hp1 are interchanged**: check "Interchange + and -" on the Other tab.
