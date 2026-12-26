[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# DCC Formsignal Decoder

<img src="Firmware/V2.0/extras/figures/Signal-Hp0-Hp1.jpg" align="right" width="220" hspace="30" alt="Formsignal in Hp0 und in Hp1">

DCC-Zubehördecoder für ein Formsignal Decoder für den ATtiny1616-Prozessor. Die Signalflügel werden von (AliExpress-)Mini-Schrittmotoren bewegt, die über A4988-Schrittmotortreiber angesteuert werden.

Die Bewegungen der Signalflügel folgen Zeit-Ortskurven, die aus Videoaufnahmen realer Formsignale abgeleitet wurden (siehe diese [Diskussion im Stummiforum](https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019)). Diese Kurven beschreiben die Position des Signalflügels als Funktion der Zeit, einschließlich des Überschwingens am Ende der Bewegung und des anschließenden Nachwippen am mechanischen Anschlag. Drei Paare solcher Kurven sind enthalten: eines für einen direkt am Signal montierten Motor, eines für ein vom Stellwerk aus über Drahtzug fernbedientes Signal und eines für die gleiche Anordnung mit einem Umgreifen des Stellwerkers. Welches Kurvenpaar verwendet wird, wird durch einen CV festgelegt und kann einfach konfiguriert werden (siehe unten).

## Grundlegende Funktion

Der Decoder reagiert auf eine einzelne Zubehördecoderadresse und unterstützt vier Ausgänge:

| Ausgang | Funktion                                                                            |
| ------- | ----------------------------------------------------------------------------------- |
| 1       | Oberer Signalflügel                                                                 |
| 2       | Beide Signalflügel                                                                  |
| 3       | Signallampe, ein oder aus                                                           |
| 4       | Referenzfahrt: beide Signalflügel werden gegen ihren mechanischen Anschlag gefahren |

Die Ausgänge 1 und 2 bestimmen gemeinsam das angezeigte Signalbild:

| Signalbild | Ausgang 1 | Ausgang 2 |
| ---------- | --------- | --------- |
| Hp0        | 0         | 0         |
| Hp1        | 1         | 0         |
| Hp2        | 0 oder 1  | 1         |

Eine Digitalzentrale kann ein Signalbild mit einem oder zwei Zubehörbefehlen senden; die Reihenfolge, in der diese Befehle eintreffen, ist unerheblich. Die Signalflügel beginnen 500 ms nach Empfang des letzten Befehls mit der Bewegung. Wenn beim Eintreffen neuer Befehle noch eine Bewegung läuft, wartet der Decoder, bis diese abgeschlossen ist.

Echte Formsignale bewegen sich immer zwischen Hp0 und Hp1 bzw. Hp2; direkte Bewegungen zwischen Hp1 und Hp2 kommen nicht vor. Wenn der Decoder jedoch den Befehl erhält, direkt von Hp1 nach Hp2 zu wechseln, wird die Bewegung als zwei Bewegungen über Hp0 ausgeführt.

Das vom Signal angezeigte Signalbild wird im EEPROM in einem Ringpuffer gespeichert, um den Verschleiß des EEPROMs zu reduzieren.

Ein Schrittmotor besitzt keinen Positionssensor: Der Decoder weiß, wie viele Schritte er ausgegeben hat, aber nicht, wo sich die Signalflügel tatsächlich befinden. Schritte können verloren gehen, wenn ein Flügel blockiert oder von Hand bewegt wird. Die Position geht auch verloren, wenn die Stromversorgung während einer Bewegung ausfällt.

Kleine Positionsfehler korrigieren sich von selbst, da jede Bewegung nach Hp0 mit einigen zusätzlichen Schritten (CV38) gegen den mechanischen Anschlag endet. Größere Abweichungen können mit der Referenzfahrt (Ausgang 4) korrigiert werden: Beide Signalflügel werden über den gesamten Stellweg (zuzüglich der zusätzlichen Schritte) nach unten gefahren, bis sie den mechanischen Anschlag erreichen. Das Signal befindet sich danach in der Hp0-Position.

## Einstellen der Decoderadresse

Die Zubehöradresse, auf die der Decoder reagiert, kann über die Taste auf der Platine eingestellt werden. Die LED auf der Platine leuchtet, solange die Taste gedrückt ist. Nach dem Loslassen blinkt die LED schnell, und der Decoder verwendet die erste empfangene Zubehöradresse als eigene Adresse. Sobald die Adresse gespeichert wurde, erlischt die LED.

Solange keine Adresse eingestellt wurde, blinkt die LED auf der Platine langsam: eine halbe Sekunde ein, eine halbe Sekunde aus.

Wird die Taste 5 Sekunden lang gedrückt, werden alle CVs auf ihre Anfangswerte zurückgesetzt und die Decoderadresse gelöscht. Das gespeicherte Signalbild bleibt erhalten.

## Konfiguration

Die Geschwindigkeit der Signalflügelbewegung, die Hp2-Position der Signalflügel, das Szenario und die Helligkeit der Signallampe können auf drei verschiedene Arten konfiguriert werden:
- Mit dem Programm [Programmer Formsignal-POM](Programmer/V1.0/README.de.md), für macOS, Windows und Linux. Dieses Programm hilft auch beim Einbau eines Signals: Es stellt die Decoderadresse ein und fährt den Motor in die Position, in der der Draht befestigt werden soll. Es benötigt ein Lenz LAN/USB-Interface (23151).
- Mit einem Handregler, beispielsweise der Roco multiMOUSE oder Lenz LH100.
- Mit Configuration Variables (CVs).

<details>
<summary><strong>Konfiguration mit einem Handregler</strong></summary>

<br>

Der Konfigurationsmodus wird aktiviert, indem die Lokadresse 7000 + Decoderadresse ausgewählt und F9 innerhalb von drei Sekunden fünfmal gedrückt wird (3 × ein, 2 × aus). Die LED auf der Platine leuchtet, solange sich der Decoder im Konfigurationsmodus befindet. Durch Ausschalten von F9 wird der Konfigurationsmodus verlassen.

Im Konfigurationsmodus legt jede der Funktionen F1..F6 fest, was eingestellt wird:

| Funktion | Einstellung                                            |
| -------- | ------------------------------------------------------ |
| F1       | Geschwindigkeit der Bewegung                           |
| F2       | Fährt die Signalflügel gegen den mechanischen Anschlag |
| F3       | Hp2-Position und damit der Stellweg                    |
| F4       | Szenario                                               |
| F5       | Helligkeit der Signallampe bei Hp0 (rot)               |
| F6       | Helligkeit der Signallampe bei Hp1 und Hp2 (grün)      |
| F0       | Speichert die Einstellung der aktuell aktiven Funktion |

Es ist immer nur eine der Funktionen F1..F6 aktiv: die zuerst eingeschaltete. Wird eine zweite Funktion eingeschaltet, während die erste noch aktiv ist, übernimmt sie, sobald die erste ausgeschaltet wird. In jedem Zustand wird die Lokgeschwindigkeit zur Einstellung des jeweiligen Wertes verwendet.

Die Geschwindigkeitseinstellung muss zunächst auf null zurückgestellt werden, bevor sie wirksam wird. Dies gilt auch, wenn eine Funktion aktiviert wird, sowie nachdem F0 zum Speichern des aktuellen Wertes verwendet wurde.

<p align="center">
  <img src="Firmware/V2.0/extras/StateMachine.png" alt="Konfigurationszustände" width="600">
</p>

**F2 - gegen den mechanischen Anschlag.** Beide Signalflügel werden gegen ihre mechanischen Anschläge gefahren und bleiben dort. Dies ist die Position, in der der Draht jedes Signalflügels festgeklemmt werden sollte, und somit der erste Schritt bei der Montage eines Signals. Je höher die eingestellte Lokgeschwindigkeit, desto schneller bewegen sich die Signalflügel. Es wird nichts gespeichert: Die Position des Anschlags wird durch die Mechanik bestimmt und nicht durch eine Decodereinstellung.

**F3 - die Hp2-Position.** Die Signalflügel werden in die entgegengesetzte Richtung gefahren und bleiben dort. Bei Vorwärtsfahrt der Lok bewegen sich beide Signalflügel ein kleines Stück weiter nach oben; bei Rückwärtsfahrt bewegen sie sich ein kleines Stück nach unten. Je höher die Lokgeschwindigkeit, desto schneller bewegen sich die Signalflügel. Beide Signalflügel werden gemeinsam eingestellt: Eingestellt wird der Stellweg, und für beide Signalflügel wird derselbe Stellweg verwendet. Der Stellweg ist korrekt eingestellt, wenn beide Signalflügel parallel stehen, bei ungefähr 45 Grad.

**F4 - das Szenario.** Die Lokgeschwindigkeit wählt eines der drei unten beschriebenen Szenarien aus. Stelle die Lokgeschwindigkeit auf 1, 2 oder 3, um jeweils Szenario 1, 2 oder 3 auszuwählen. Das Signal bewegt sich kontinuierlich zwischen Hp0 und Hp2, sodass die Bewegung beobachtet werden kann.

**F1 - die Geschwindigkeit der Bewegung.** Das Signal bewegt sich kontinuierlich zwischen Hp0 und Hp2. Die Lokgeschwindigkeit legt nicht direkt die Bewegungsgeschwindigkeit fest, sondern die Abweichung von der gespeicherten Geschwindigkeit: Bei null bewegt sich das Signal mit der gespeicherten Geschwindigkeit; je weiter die Lokgeschwindigkeit von null entfernt ist, desto größer ist die Abweichung. Vorwärts macht die Bewegung schneller, rückwärts langsamer. Eine Änderung wird bei der nächsten Bewegung wirksam, nicht bei der aktuellen.

**F5 und F6 - die Helligkeit der Lampe.** F5 stellt die Helligkeit für Hp0 (rot) ein, F6 für Hp1 und Hp2 (grün); bei F6 geht das Signal deshalb auf Hp1. Jede der 28 Fahrstufen ergibt eine feste Helligkeit: 1 ist am dunkelsten, 28 am hellsten. Die Fahrtrichtung hat keine Bedeutung, und bei Fahrstufe 0 ändert sich die Helligkeit nicht. Zum Speichern F0 drücken, während die Fahrstufe noch eingestellt ist: Die sichtbare Helligkeit wird gespeichert. Während der Einstellung leuchtet die Lampe unabhängig von der Stellung des Ausgangs 3.

**F0 - Speichern.** Beim Einschalten von F0 wird die aktuelle Einstellung in den zugehörigen CV gespeichert. Das Signal bewegt sich nicht, solange F0 aktiv ist. Ohne F0 sind Änderungen nur vorübergehend: Beim Ausschalten einer Funktionstaste wird der zuvor gespeicherte Wert wiederhergestellt.

</details>

<details>
<summary><strong>Configuration Variables</strong></summary>

<br>

Die CVs 1..32 sind die allgemeinen CVs der AP_DCC_Decoder_Core-Bibliothek. Die folgenden CVs sind spezifisch für diesen Decoder und können im Service Mode gelesen und geschrieben werden. Über PoM können sie nur geschrieben werden, da der Decoder keine RS-Bus-Rückmeldung hat.

| CV | Name           | Standard | Bereich | Bedeutung                                                                                         |
| -- | -------------- | -------- | ------- | ------------------------------------------------------------------------------------------------- |
| 33 | TotalStepsLow  | 188      | -       | Stellweg der Bewegung, Low-Byte                                                                   |
| 34 | TotalStepsHigh | 2        | -       | Stellweg, High-Byte                                                                               |
| 35 | Speed          | 100      | 40..250 | Geschwindigkeit in Hundertsteln; 100 entspricht der Geschwindigkeit der aufgenommenen Formsignale |
| 36 | Scenario       | 2        | 1..3    | Siehe Szenarien unten                                                                             |
| 37 | InvertDir      | 0        | 0/1     | 1 = Die beiden Fahrtrichtungen werden umgekehrt interpretiert                                     |
| 38 | ExtraSteps     | 10       | 0..255  | Gegen den mechanischen Anschlag ausgeführte Schritte zum Ausgleich von Schrittverlusten           |
| 39 | PowerWhenIdle  | 0        | 0/1     | 0 = Die A4988 werden zwischen den Bewegungen deaktiviert                                          |
| 40 | PowerOnBefore  | 0        | 0..210  | In ms: Zeit, während der die A4988 vor dem ersten Schritt aktiviert werden                        |
| 41 | PowerOffAfter  | 0        | 0..210  | In ms: Zeit, während der die A4988 nach dem letzten Schritt aktiviert bleiben                     |
| 42 | StepDelay      | 10       | 0..255  | In Einheiten von 100 µs: Mindestzeit zwischen zwei Schritten                                      |
| 43 | LampMaxHp0     | 128      | 1..255  | Helligkeit der Lampe, wenn das Signal Hp0 zeigt (rot)                                             |
| 44 | LampMaxHp1     | 128      | 1..255  | Helligkeit der Lampe, wenn das Signal Hp1 oder Hp2 zeigt (grün)                                   |

**TotalSteps** wird in zwei CVs gespeichert und als CV34 × 256 + CV33 berechnet. Der Wert ist auf einen Bereich von 200 bis 800 Schritten begrenzt. Der Standardwert 700 entspricht bei einem Viessmann-Formsignal mit einem von einem Microstepper mit 200 Schritten/mm angetriebenen Stellweg 3,5 mm.

**Speed** wird als Prozentsatz der gemessenen Referenzgeschwindigkeit angegeben: 200 bedeutet doppelt so schnell wie die gemessene Referenzgeschwindigkeit, 50 entsprechend halb so schnell. Die maximale Geschwindigkeit wird durch StepDelay begrenzt, nicht durch diesen CV.

**PowerWhenIdle** legt fest, ob die Schrittmotortreiber zwischen den Bewegungen aktiviert oder deaktiviert sind. Da die Microstepper ihre Position im Stillstand beibehalten, ist die Standardeinstellung deaktiviert (0).

**StepDelay** ist eine Eigenschaft des Schrittmotors. Wenn ein Abschnitt einer Kurve eine höhere Schrittfrequenz erfordert, als der Motor verarbeiten kann, wird dieser Abschnitt entsprechend begrenzt und die Bewegung dauert etwas länger als von der Kurve vorgegeben.

</details>

## Szenarien

Mechanische Formsignale können auf verschiedene Weise bedient werden. Ein Motor kann direkt am Signalfuss montiert sein, was zu einer gleichmäßigen Bewegung von Hp0 nach Hp1/Hp2 führt. Alternativ kann das Signal von einem Stellwerk aus über einen Drahtzug durch einen Stellwerker bedient werden. In diesem Fall ist häufig ein kurzes Zurückfedern sichtbar, wenn der Signalflügel seinen mechanischen Anschlag erreicht. Eine Variante davon ist, dass der Stellwerker während der Bewegung seinen Griff am Hebel wechseln muss, wodurch eine kurze Pause entsteht.

| CV36 | Szenario                                             | Bewegung                                                                                   |
| ---- | ---------------------------------------------------- | ------------------------------------------------------------------------------------------ |
| 1    | Motor am Signal                                      | Gleichmäßige Bewegung in beide Richtungen                                                  |
| 2    | Über Drahtzug von einem entfernten Stellwerk bedient | Der Signalflügel federt zurück und prallt am Anschlag ab                                   |
| 3    | Wie 2, mit Umgreifen                                 | Eine kurze Pause beim Anheben des Signalflügels, während der Stellwerker am Hebel umgreift |

![Kurven](Firmware/V2.0/extras/figures/formsignal-curves.png)

## Versionen

| Teil | Version | Bemerkungen |
|---|---|---|
| [Firmware](Firmware/V2.0) | V2.0 | CV7 = 20 |
| [Programmer Formsignal-POM](Programmer/V1.0/README.de.md) | V1.0 | Verwendet die CV-Nummern der Firmware V2.0 |
| [Platine](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) | V1.1 | V1.0-Platinen verwenden dieselbe Firmware |

## Software

Der Sketch selbst steht im Ordner [Firmware/V2.0/DCC-Formsignal](Firmware/V2.0/DCC-Formsignal). Die Software wurde für die Arduino IDE mit den [megaTinyCore](https://github.com/SpenceKonde/megaTinyCore) Board-Definitionen entwickelt und benötigt die [AP_DCC_Decoder_Core](https://github.com/aikopras/AP_DCC_Decoder_Core)-Bibliothek. RS-Bus-Rückmeldung wird dabei nicht verwendet.

| Einstellung       | Wert                                                |
| ----------------- | --------------------------------------------------- |
| Board             | megaTinyCore - ATtiny3216/1616/1606/816/806/416/406 |
| Chip              | ATtiny1616                                          |
| Clock             | Default (20 MHz, intern)                            |
| millis()/micros() | Default (TCD0)                                      |
| Programmer        | Serial UPDI                                         |

##### RSbus library

Dieser Decoder benötigt den TCB1-Timer für die Schrittgenerierung. Die RS-Bus-Bibliothek, die automatisch von der Core-Bibliothek eingebunden wird, auf der dieser Decoder basiert, *beansprucht* den TCB1-Interrupt-Vektor bei Verwendung eines ATtiny1616, obwohl der Decoder die RS-Bus-Pins ausdrücklich als nicht definiert konfiguriert und die Bibliothek dadurch anweist, den TCB1-Timer selbst nicht zu *verwenden*.

Um die RS-Bus-Bibliothek anzuweisen, auch ihren *Anspruch* auf den TCB1-Interrupt-Vektor freizugeben, muss die Zeile `#define RSBUS_USES_SW` in der Datei `RSbusVariants.h` im Verzeichnis der RS-Bus-Bibliothek aktiviert werden (Kommentarzeichen `//` entfernen). Ohne diese Änderung bricht die Kompilierung mit einer Fehlermeldung ab.

##### UPDI

Die Software kann über UPDI programmiert werden. Die Platine ist für einen 3-poligen Pogo-Stecker ausgelegt, der das UPDI-Signal, GND und 5 V bereitstellt, sodass die Programmierung ohne externe Stromversorgung möglich ist. Informationen zur Programmierung über UPDI finden sich in den [Anweisungen auf der megaTinyCore-Website](https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md).

![UPDI Pogo Pin](Firmware/V2.0/extras/figures/UPDI-Programmer.png)

## Hardware

Die Software läuft auf der [DCC-Formsignal-Decoderplatine](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) (V1.0 und V1.1), die einen ATtiny1616 verwendet. Die Platine enthält einen A4988-Schrittmotortreiber für den oberen Signalflügel. Außerdem sind STEP2-, DIR2- und ENABLE2-Lötpads vorhanden, an die optional ein zweites, externes A4988-Modul für den Antrieb des unteren Signalflügels angeschlossen werden kann.

![PCB - beide Seiten](https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/PCB-ready.jpg)

Die Motoren sind Mini-Schrittmotoren, die von AliExpress und anderen Anbietern verkauft werden. Der Halter und der Schieber für diese Motoren können mit einem 3D-Drucker hergestellt werden; die Dateien stehen im [Hardware-Repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal/3D-print) und auf [Printables](https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1).

Der Decoder, der Motor und der Halter sitzen direkt unter dem Signal:

<img src="https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/Signal-with-decoder.jpg" width="450" alt="Decoder und Motor unter dem Signal">

[<img src="https://img.youtube.com/vi/WzQ2PCh7Bec/hqdefault.jpg" width="320" alt="Video: Microstepper in Aktion">](https://www.youtube.com/watch?v=WzQ2PCh7Bec)

Die Signallampe sollte an die LED-/LAMP-Lötpads angeschlossen werden und wird mit einem PWM-Signal angesteuert. Die rote und die grüne LED der Viessmann-Signale sind in Reihe geschaltet und leuchten deshalb immer beide; das farbige Fenster bestimmt, welche man sieht. Da beide unterschiedlich hell sein können, verwendet der Decoder eine eigene Helligkeit für Hp0 (rot) und für Hp1 / Hp2 (grün). Auf halbem Weg der Flügelbewegung schaltet er um.

Das Design dieser Platine (Schaltplan, Platine, Fertigungsdaten und 3D-Dateien) ist Open Source und im [DCC-Hardware-Repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) verfügbar.

## Lizenz

Die Software in diesem Repository steht unter der [GNU General Public License v3](LICENSE). Für die Hardware gelten eigene Lizenzen; siehe das Hardware-Repository.

## Externe Links

* Details zur Implementierung dieses Decoders: [implementation.md](Firmware/V2.0/extras/implementation.md)
* AP_DCC_Decoder_Core-Bibliothek: https://github.com/aikopras/AP_DCC_Decoder_Core
* megaTinyCore Board-Definitionen: https://github.com/SpenceKonde/megaTinyCore
* UPDI-Programmierung: https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md
* A4988-Datenblatt: https://www.allegromicro.com/-/media/files/datasheets/a4988-datasheet.pdf
* Leiterplatte und 3D-Dateien: https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal
* Halter für den Microstepper auf Printables: https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1
* Programm zum Einbauen und Einstellen des Decoders: [Programmer Formsignal-POM](Programmer/V1.0/README.de.md)
* Diskussion über diesen DCC Formsignal Decoder im Beneluxspoor-Forum: https://forum.beneluxspoor.net/index.php?topic=108775.0 (auf Niederländisch)
* Meine Anlage „Grenzbahnhof Gibtsnicht“ im Stummiforum: https://www.stummiforum.de/t209897f15-Grenzbahnhof-Gibtsnicht.html
* Diskussion darüber, wie sich die Flügel eines echten Formsignals bewegen: https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019
* Video eines Microsteppers in Aktion: https://www.youtube.com/watch?v=WzQ2PCh7Bec
