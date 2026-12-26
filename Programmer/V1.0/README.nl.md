[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# Programmer Formsignal-POM
Software om mijn decoder voor armseinen in te bouwen en in te stellen.

Dit programma helpt bij het inbouwen van een armsein met één of twee armen, en stelt de [DCC-Formsignal-decoder](../../README.nl.md) in. Het geeft een nieuwe decoder zijn adres, zet de motor op het nulpunt zodat de draad vastgezet kan worden, stelt de arm af op 45° en bepaalt hoe het sein beweegt. Het programma is er in het Nederlands, Duits en Engels.

## Werking ##
Het programma stuurt PoM-berichten (Programming on the Main) en wisselcommando's naar de decoder, via een LENZ-centrale en de LAN/USB-interface (23151). Omdat de XpressNet-specificatie PoM-berichten alleen voor locdecoders kent, luistert de decoder als "truc" naar het locadres <I>decoderadres + 7000</I>.

De decoder heeft geen RS-Bus-terugmelding, dus zijn CV's kunnen niet gelezen worden. Het programma bewaart daarom per sein de waarden die het geschreven heeft, en toont die de volgende keer weer.

## Startscherm ##
De tabs van het programma worden uitgelegd in de [handleiding](Manual/Manual.nl.md).
![Hoofdscherm](Manual/Screenshots/Installation-1-nl.png)

## Download ##
| Versie | Draait op | Programma en installatie | Broncode en bouwen |
|---|---|---|---|
| macOS | macOS 14.4 of nieuwer, Apple silicon en Intel | [Compiled-Applications/macOS](Compiled-Applications/macOS/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Windows | Windows 10 / 11 (64 bit), Intel / AMD en ARM | [Compiled-Applications/Windows](Compiled-Applications/Windows/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |
| Linux | x86_64 | [Compiled-Applications/Linux](Compiled-Applications/Linux/README.md) | [src/Qt](src/Qt/README.md) (C++ / Qt 6) |

De wijzigingen per versie staan in de [Version history](Version_History.md) (Engels).
