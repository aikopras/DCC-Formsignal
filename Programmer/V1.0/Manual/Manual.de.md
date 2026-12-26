[🇬🇧 English](Manual.md) | [🇩🇪 Deutsch](Manual.de.md) | [🇳🇱 Nederlands](Manual.nl.md)

# Programmer-Formsignal-POM – Anleitung

## Hauptfenster ##
- **DCC-Adresse Formsignal**: die erste der vier Weichenadressen des Decoders (1, 5, 9, ...). Wird eine der anderen drei Adressen eingegeben, macht das Programm daraus die erste. Darunter stehen die Adressen, die sich daraus ergeben.
- **Zuletzt eingestellt**: Der Decoder kann nicht gelesen werden, die Reiter zeigen deshalb die Werte, die mit diesem Programm geschrieben wurden. „Noch nicht eingestellt“ bedeutet, dass die Standardwerte des Decoders angezeigt werden.
- **LED EIN**: Die LED des Decoders blinkt schnell, um den Decoder auf der Anlage zu finden. **NEUSTART** startet den Decoder neu.

Die Ausgänge des Decoders: Die erste Weichenadresse ist Hp1, die zweite Hp2, die dritte die Lampe, und die vierte fährt den Motor (oder die Motoren) zum Nullpunkt.

**SETZEN** schreibt alle Werte dieses Reiters in den Decoder. Eine rote Taste SETZEN bedeutet: Werte geändert, aber noch nicht geschrieben. Der Flügel geht zuerst auf Hp0; danach werden die Werte geschrieben, und der Decoder wird neu gestartet. Das dauert einige Sekunden, in denen das Fenster nicht bedient werden kann.

## Einbau ##
Die Schritte, die einmal ausgeführt werden, von oben nach unten.

1. **DCC-Adresse**: nur für einen neuen Decoder (die rote LED blinkt langsam). Immer nur einen neuen Decoder anschließen, da alle Decoder ohne Adresse diese Adresse übernehmen. Ein Decoder, der bereits eine Adresse hat, behält diese.
2. **Draht befestigen**: zuerst die Art des Signals wählen. ZUM NULLPUNKT fährt den Motor gegen den oberen Begrenzer. Den Flügel von Hand waagerecht stellen und die Schraube festziehen.
3. **Auf 45° einstellen**: den Schieber etwas verschieben oder - und + verwenden, und SETZEN drücken. Der Flügel geht danach von selbst nach oben. Wiederholen, bis der Flügel auf 45° steht.
4. **Testen**: zeigt die Signalbilder.

![Einbau](Screenshots/Installation-1-de.png)

Ein Signal mit zwei Flügeln, die von einem Motor bewegt werden:
![Zwei gekoppelte Flügel](Screenshots/Installation-2-de.png)

Ein Signal mit einem Motor pro Flügel:
![Zwei Motoren](Screenshots/Installation-3-de.png)

## Signal ##
- **Bewegung**: gleichmäßig, wie ein Signal mit eigenem Motor; mit Nachwippen, wie ein über Drahtzug gestelltes Signal; oder mit Nachwippen und einer Pause beim Ziehen, als ob der Wärter den Hebel neu greift.
- **Geschwindigkeit**: 100% ist so schnell wie ein echtes Formsignal.
- **Helligkeit rot (Hp0)** und **Helligkeit grün (Hp1/Hp2)**: Die rote und die grüne LED können unterschiedlich hell sein und haben deshalb jeweils eine eigene Einstellung.

Die Testtasten zeigen die Einstellungen, die im Decoder stehen; deshalb zuerst SETZEN drücken.
![Signal](Screenshots/Signal-de.png)

## Weitere ##
Diese Einstellungen müssen normalerweise nicht geändert werden.
- **Zusätzliche Schritte am Anschlag**: die Anzahl der Schritte, die der Motor auf dem Weg zu Hp0 zu viel macht, damit verlorene Schritte ausgeglichen werden.
- **Kürzeste Zeit zwischen zwei Schritten**: begrenzt die Geschwindigkeit des Motors. Verliert der Motor Schritte, diesen Wert erhöhen.
- **Motorstrom ein vor / aus nach der Bewegung**: zusätzliche Zeit, in der der Motor eingeschaltet ist.
- **Motoren zwischen den Bewegungen eingeschaltet lassen**: Der Motor hält dann seine Stellung, wird aber warm.
- **+ und - vertauschen**: für Zentralen, die die Stellungen umgekehrt nummerieren.

![Weitere](Screenshots/Other-de.png)

## Übersicht ##
Alle Signale, für die Einstellungen gespeichert sind, sortiert nach DCC-Adresse: die DCC-Adresse (die erste der vier), die PoM-Adresse, die Anzahl der Schrittmotoren und das Datum der letzten Änderung. Die Anzahl der Motoren ergibt sich aus der Art des Signals auf dem Reiter Einbau.

Ein Klick auf eine Zeile wählt dieses Signal aus; links steht dann seine Adresse, und die anderen Reiter zeigen seine Einstellungen. Die Zeile des ausgewählten Signals ist fett.

**Löschen** entfernt die gespeicherten Einstellungen des Signals in dieser Zeile. Der Decoder selbst ändert sich nicht; das Programm zeigt für diese Adresse danach wieder die Standardwerte.
![Übersicht](Screenshots/Overview-de.png)

## Einstellungen ##
macOS: Einstellungen im Programmmenü; Windows und Linux: Datei → Einstellungen.
- **IP-Adresse** des Lenz LAN/USB-Interfaces.
- **Gespeicherte Einstellungen der Signale**: das Verzeichnis der Datei `Formsignals.ini`. Zum Beispiel ein Verzeichnis auf einem NAS wählen, um dieselben Einstellungen auf mehreren Computern zu verwenden. Enthält das neue Verzeichnis noch keine solche Datei, wird die vorhandene dorthin kopiert. Das Programm nicht gleichzeitig auf zwei Computern für dasselbe Signal verwenden.
- **Logdatei** der XpressNet-Bibliothek.
- **Sprache**: Beim ersten Start wird die Sprache des Computers verwendet.

![Einstellungen](Screenshots/Preferences-de.png)

Die Einstellungen werden gespeichert in:
- macOS: `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`
- Windows: der Registry, `HKEY_CURRENT_USER\Software\Programmer Formsignal-POM\Settings`
- Linux: `~/.config/Programmer Formsignal-POM/Settings.conf`

## Wenn etwas nicht funktioniert ##
- **Der Decoder reagiert nicht**: IP-Adresse und DCC-Adresse prüfen. Zur Kontrolle LED EIN drücken.
- **PoM-Befehle werden gesendet, aber nichts ändert sich**: Das Programm kann nicht sehen, ob der Decoder sie empfangen hat. Ist F9 am Handregler eingeschaltet? Der Decoder ist dann im Konfigurationsmodus und ignoriert PoM-Befehle.
- **Ein anderes Programm oder ein Handregler hat die Einstellungen geändert**: Die Werte auf den Reitern können von denen im Decoder abweichen. Auf jedem Reiter SETZEN drücken, um sie erneut zu schreiben.
- **Hp0 und Hp1 sind vertauscht**: „+ und - vertauschen“ auf dem Reiter Weitere ankreuzen.
