# Programmer-Formsignal-POM for Linux (EN)
A description of the program itself is in the [main README](../../README.md). The source code and the build instructions are in [src/Qt](../../src/Qt/README.md).

## Installation ##
[Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip) contains the program, built on Ubuntu 24.04 (x86_64) with Qt 6.4.2. It uses the Qt 6 libraries of the system. On Ubuntu / Debian these are installed with:

    sudo apt install libqt6widgets6 libqt6network6 libqt6serialport6

Unzip it (`unzip "Programmer Formsignal-POM.zip"`) and start the program with `./"Programmer Formsignal-POM"`. If the program is not executable, use `chmod +x "Programmer Formsignal-POM"` first. On other distributions, or if the program does not start, build it from source (see [src/Qt](../../src/Qt/README.md)).

Enter the IP address of the Lenz interface via File → Preferences. It is stored in `~/.config/Programmer Formsignal-POM/Settings.conf` and is used the next time the program connects. The XpressNet library writes errors, warnings and connection messages to a logfile in `~/TMC-Logfiles`. What is logged, and the directory of the logfile, can be set via File → Preferences.

---

# Programmer-Formsignal-POM für Linux (DE)
Eine Beschreibung des Programms selbst steht in der [Haupt-README](../../README.md). Quellcode und Anleitung zum Übersetzen stehen in [src/Qt](../../src/Qt/README.md).

## Installation ##
[Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip) enthält das Programm, übersetzt unter Ubuntu 24.04 (x86_64) mit Qt 6.4.2. Es verwendet die Qt-6-Bibliotheken des Systems. Unter Ubuntu / Debian werden diese installiert mit:

    sudo apt install libqt6widgets6 libqt6network6 libqt6serialport6

Entpacken (`unzip "Programmer Formsignal-POM.zip"`) und das Programm mit `./"Programmer Formsignal-POM"` starten. Ist das Programm nicht ausführbar, zuerst `chmod +x "Programmer Formsignal-POM"` eingeben. Bei anderen Distributionen, oder wenn das Programm nicht startet, selbst übersetzen (siehe [src/Qt](../../src/Qt/README.md)).

Die IP-Adresse des Lenz-Interfaces über Datei → Einstellungen eingeben. Sie wird in `~/.config/Programmer Formsignal-POM/Settings.conf` gespeichert und beim nächsten Verbindungsaufbau verwendet. Die XpressNet-Bibliothek schreibt Fehler, Warnungen und Verbindungsmeldungen in eine Logdatei in `~/TMC-Logfiles`. Was protokolliert wird und das Verzeichnis der Logdatei lassen sich über Datei → Einstellungen einstellen.

---

# Programmer-Formsignal-POM voor Linux (NL)
Een beschrijving van het programma zelf staat in de [hoofd-README](../../README.md). De broncode en de bouwinstructies staan in [src/Qt](../../src/Qt/README.md).

## Installatie ##
[Programmer Formsignal-POM.zip](Programmer%20Formsignal-POM.zip) bevat het programma, gebouwd op Ubuntu 24.04 (x86_64) met Qt 6.4.2. Het gebruikt de Qt-6-libraries van het systeem. Op Ubuntu / Debian worden die geïnstalleerd met:

    sudo apt install libqt6widgets6 libqt6network6 libqt6serialport6

Pak het uit (`unzip "Programmer Formsignal-POM.zip"`) en start het programma met `./"Programmer Formsignal-POM"`. Is het programma niet uitvoerbaar, geef dan eerst `chmod +x "Programmer Formsignal-POM"`. Bouw het zelf (zie [src/Qt](../../src/Qt/README.md)) bij andere distributies, of als het programma niet start.

Voer het IP-adres van de Lenz-interface in via Bestand → Voorkeuren. Het wordt bewaard in `~/.config/Programmer Formsignal-POM/Settings.conf` en gebruikt bij de volgende verbinding. De XpressNet-library schrijft fouten, waarschuwingen en verbindingsmeldingen naar een logfile in `~/TMC-Logfiles`. Wat er gelogd wordt, en de directory van de logfile, stel je in via Bestand → Voorkeuren.
