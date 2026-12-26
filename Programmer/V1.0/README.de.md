[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# Programmer Formsignal-POM
Software zum Einbauen und Einstellen meines Decoders für Formsignale.

Dieses Programm hilft beim Einbau eines Formsignals mit einem oder zwei Flügeln und stellt den [DCC-Formsignal-Decoder](../../README.de.md) ein. Es gibt einem neuen Decoder seine Adresse, fährt den Motor zum Nullpunkt, damit der Draht befestigt werden kann, stellt den Flügel auf 45° ein und bestimmt, wie sich das Signal bewegt. Das Programm gibt es auf Deutsch, Englisch und Niederländisch.

## Funktionsweise ##
Das Programm sendet PoM-Befehle (Programming on the Main) und Schaltbefehle an den Decoder, über eine LENZ-Zentrale und ihr LAN/USB-Interface (23151). Da die XpressNet-Spezifikation PoM-Befehle nur für Lokdecoder kennt, hört der Decoder als „Trick“ auf die Lokadresse <I>Decoderadresse + 7000</I>.

Der Decoder hat keine RS-Bus-Rückmeldung, seine CVs können deshalb nicht gelesen werden. Das Programm speichert daher für jedes Signal die geschriebenen Werte und zeigt diese beim nächsten Mal wieder an.

## Startfenster ##
Die Reiter des Programms werden in der [Anleitung](Manual/Manual.de.md) erklärt.
![Hauptfenster](Manual/Screenshots/Installation-1-de.png)

## Download ##
| Version | Läuft unter | Programm und Installation | Quellcode und Übersetzen |
|---|---|---|---|
| macOS | macOS 14.4 oder neuer, Apple Silicon und Intel | [Compiled-Applications/macOS](Compiled-Applications/macOS/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Windows | Windows 10 / 11 (64 Bit), Intel / AMD und ARM | [Compiled-Applications/Windows](Compiled-Applications/Windows/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Linux | x86_64 | [Compiled-Applications/Linux](Compiled-Applications/Linux/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |

Die Änderungen pro Version stehen in der [Version history](Version_History.md) (Englisch).
