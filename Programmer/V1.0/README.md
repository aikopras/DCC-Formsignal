[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# Programmer Formsignal-POM
Software to install and set my decoder for semaphore signals (German: Formsignale).

This program helps to install a semaphore with one or two arms, and sets the [DCC-Formsignal decoder](../../README.md). It gives a new decoder its address, moves the motor to its zero point while the wire is fastened, adjusts the arm to 45°, and sets how the signal moves. The program is available in English, German and Dutch.

## How it works ##
The program sends PoM messages (Programming on the Main) and switch commands to the decoder, via a LENZ command station and its LAN/USB interface (23151). Since the XpressNet specification only knows PoM messages for loco decoders, the decoder listens to the loco address <I>decoder address + 7000</I> as a "trick".

The decoder has no RS-Bus feedback, so its CVs can not be read. The program therefore saves the values it has written for each signal, and shows these the next time.

## Start screen ##
The tabs of the program are explained in the [manual](Manual/Manual.md).
![Main screen](Manual/Screenshots/Installation-1-en.png)

## Download ##
| Version | Runs on | Program and installation | Source code and building |
|---|---|---|---|
| macOS | macOS 14.4 or later, Apple silicon and Intel | [Compiled-Applications/macOS](Compiled-Applications/macOS/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Windows | Windows 10 / 11 (64 bit), Intel / AMD and ARM | [Compiled-Applications/Windows](Compiled-Applications/Windows/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Linux | x86_64 | [Compiled-Applications/Linux](Compiled-Applications/Linux/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |

The changes per version are in the [Version history](Version_History.md).
