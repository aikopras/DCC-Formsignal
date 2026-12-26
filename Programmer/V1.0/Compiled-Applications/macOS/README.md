# Programmer-Formsignal-POM for macOS (EN)
A description of the program itself is in the [main README](../../README.md). The source code and the build instructions are in [src/Qt](../../src/Qt/README.md).

## Requirements ##
- macOS 14.4 (Sonoma) or later.
- Universal binary: runs natively on Apple silicon Macs and on Intel Macs.
- A Lenz LAN/USB interface (23151).

## Installation ##
1. Download [Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip), unzip it and move the application to the Applications folder.
2. The application is not notarized by Apple, so macOS blocks it the first time it is opened. To allow it, open System Settings → Privacy & Security and click "Open Anyway".
3. On recent macOS versions the system may ask whether the application may access devices on the local network. Allow this; otherwise the TCP connection to the Lenz interface fails.

## Connection to the Lenz interface ##
When the program starts, it connects to the Lenz interface. If the interface does not respond within 5 seconds (for example because it is switched off), the program stops trying and shows this in the status line. The connection is made again as soon as the address of a signal is entered (followed by Return) or a button is pressed that sends something to the decoder; if the connection already exists, nothing changes.

The XpressNet library writes errors, warnings and connection messages to a logfile in `~/Library/Logs/TMC-Logfiles`. What is logged, and the directory of the logfile, can be set via the preferences.

---

# Programmer-Formsignal-POM für macOS (DE)
Eine Beschreibung des Programms selbst steht in der [Haupt-README](../../README.md). Quellcode und Anleitung zum Übersetzen stehen in [src/Qt](../../src/Qt/README.md).

## Voraussetzungen ##
- macOS 14.4 (Sonoma) oder neuer.
- Universal Binary: läuft nativ auf Macs mit Apple Silicon und auf Intel-Macs.
- Ein Lenz LAN/USB-Interface (23151).

## Installation ##
1. [Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip) herunterladen, entpacken und das Programm in den Ordner Programme verschieben.
2. Das Programm ist nicht von Apple notarisiert; macOS blockiert es deshalb beim ersten Öffnen. Zum Zulassen in Systemeinstellungen → Datenschutz & Sicherheit auf „Dennoch öffnen“ klicken.
3. Neuere macOS-Versionen fragen eventuell, ob das Programm auf Geräte im lokalen Netzwerk zugreifen darf. Dies erlauben, sonst scheitert die TCP-Verbindung zum Lenz-Interface.

## Verbindung zum Lenz-Interface ##
Beim Start verbindet sich das Programm mit dem Lenz-Interface. Antwortet das Interface nicht innerhalb von 5 Sekunden (zum Beispiel weil es ausgeschaltet ist), gibt das Programm auf und zeigt dies in der Statuszeile. Die Verbindung wird erneut aufgebaut, sobald die Adresse eines Signals eingegeben (mit Return) oder eine Taste gedrückt wird, die etwas an den Decoder sendet; besteht die Verbindung bereits, ändert sich nichts.

Die XpressNet-Bibliothek schreibt Fehler, Warnungen und Verbindungsmeldungen in eine Logdatei in `~/Library/Logs/TMC-Logfiles`. Was protokolliert wird und das Verzeichnis der Logdatei lassen sich in den Einstellungen wählen.

---

# Programmer-Formsignal-POM voor macOS (NL)
Een beschrijving van het programma zelf staat in de [hoofd-README](../../README.md). De broncode en de bouwinstructies staan in [src/Qt](../../src/Qt/README.md).

## Vereisten ##
- macOS 14.4 (Sonoma) of nieuwer.
- Universal binary: draait native op Macs met Apple silicon en op Intel-Macs.
- Een Lenz LAN/USB-interface (23151).

## Installatie ##
1. Download [Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip), pak het uit en zet het programma in de map Apps (Programma's).
2. Het programma is niet door Apple genotariseerd; macOS blokkeert het daarom de eerste keer dat het geopend wordt. Om het toe te staan: open Systeeminstellingen → Privacy en beveiliging en klik op "Toch openen".
3. Op recente macOS-versies kan het systeem vragen of het programma apparaten in het lokale netwerk mag benaderen. Sta dit toe, anders mislukt de TCP-verbinding met de Lenz-interface.

## Verbinding met de Lenz-interface ##
Bij het starten maakt het programma verbinding met de Lenz-interface. Reageert de interface niet binnen 5 seconden (bijvoorbeeld omdat die uit staat), dan stopt het programma met proberen en toont dit in de statusregel. De verbinding wordt opnieuw gemaakt zodra het adres van een sein is ingevoerd (gevolgd door Return) of een knop is ingedrukt die iets naar de decoder stuurt; als de verbinding al bestaat, verandert er niets.

De XpressNet-library schrijft fouten, waarschuwingen en verbindingsmeldingen naar een logfile in `~/Library/Logs/TMC-Logfiles`. Wat er gelogd wordt, en de directory van de logfile, stel je in via de voorkeuren.
