# Source code of the macOS, Windows and Linux versions (EN)
The C++ / Qt 6 source code; the same code is used for macOS, Windows and Linux. The compiled programs and the installation instructions are in [Compiled-Applications/macOS](../../Compiled-Applications/macOS/README.md), [Compiled-Applications/Windows](../../Compiled-Applications/Windows/README.md) and [Compiled-Applications/Linux](../../Compiled-Applications/Linux/README.md).

| Directory | Contents |
|---|---|
| `src` | Main window (`MainWindow`), PoM messages and switch commands (`PomConnection`), CV store (`DccDecoder`), file with the saved settings (`SignalStore`), CV names (`CvNames.h`), preferences and help |
| `src/tabs` | One class per tab |
| `ui` | The screens (Qt Designer files) |
| `i18n` | The German and Dutch texts (Qt Linguist files). The texts in the source code and the screens are in English |
| `resources` | Icon of the program, and the pictures of the Installation tab |
| `XpressNetQt` | Copy of the XpressNetQt library of [XpressNet](https://github.com/aikopras/XpressNet) |

The help window shows the manual, in the directory `Manual` of this repository. The complete repository is therefore needed to build the program.

### Changing texts ###
After changing or adding a text in the source code or a screen, update the translation files from the directory `src/Qt`, and add the translations with Qt Linguist (part of Qt) or a text editor:

    lupdate src ui -locations none -ts i18n/formsignal_de.ts i18n/formsignal_nl.ts

## Building on Windows ##
Needed: Visual Studio 2019 and Qt 6.7 for MSVC 2019. Qt 6.8 and later only have packages for MSVC 2022; with Visual Studio 2022 Qt 6.8 or later can be used in the same way (with `msvc2022_64` instead of `msvc2019_64`). Visual Studio 2019 also runs (under emulation) on Windows 11 on ARM; the result is the same x64 program.

### 1. Visual Studio 2019 ###
In the Visual Studio Installer, choose Modify for Visual Studio 2019 and check:
- Workload "Desktop development with C++".
- Component "C++ CMake tools for Windows" (tab Individual components, or in the details of the workload).

### 2. Qt ###
1. Download the Qt Online Installer for Windows x64 from [qt.io/download-qt-installer-oss](https://www.qt.io/download-qt-installer-oss). The installer asks for a (free) Qt account.
2. Choose "Custom installation". Select "Archive" (menu Show, right of the search field) to see the older Qt versions; loading may take several minutes. Click "None" to deselect everything.
3. Under Qt for Development → Qt → Qt 6.7.3 check only:
   - MSVC 2019 64-bit
   - Additional Libraries → Qt Serial Port
4. Install to the default folder `C:\Qt` (about 2 GB). The commands below assume `C:\Qt\6.7.3\msvc2019_64`; adjust them if you choose another folder or version.

### All in one: build-windows.bat ###
After steps 1 and 2, double click [build-windows.bat](build-windows.bat) in `src\Qt`. It does steps 3 and 4: it builds the program and makes the ZIP file in `Compiled-Applications\Windows`. The directories `build` and `deploy` are first removed, so close the program before you start. For other versions of Visual Studio or Qt, change the three settings at the top of the file. The separate commands are:

### 3. Build ###
Open "x64 Native Tools Command Prompt for VS 2019" (Start menu → Visual Studio 2019) and go to the directory `src\Qt` of this repository:

    cmake -S . -B build -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH=C:\Qt\6.7.3\msvc2019_64
    cmake --build build --config Release

The program is `build\Release\Programmer Formsignal-POM.exe`. After a change of a source or .ui file, only the second command is needed.

### 4. Deploy ###
The program needs the Qt DLLs. `windeployqt` copies these next to the program, in the folder `deploy\Programmer Formsignal-POM`. Then delete the DirectX shader compilers that windeployqt may add; the program does not use them:

    mkdir "deploy\Programmer Formsignal-POM"
    copy /y "build\Release\Programmer Formsignal-POM.exe" "deploy\Programmer Formsignal-POM"
    C:\Qt\6.7.3\msvc2019_64\bin\windeployqt.exe --release --no-translations --no-opengl-sw --no-system-d3d-compiler --no-compiler-runtime "deploy\Programmer Formsignal-POM\Programmer Formsignal-POM.exe"
    del "deploy\Programmer Formsignal-POM\dxcompiler.dll" "deploy\Programmer Formsignal-POM\dxil.dll"

Test the program in `deploy\Programmer Formsignal-POM`. Create the ZIP file for [Compiled-Applications/Windows](../../Compiled-Applications/Windows) with the `tar` program of Windows:

    tar -a -c -f "..\..\Compiled-Applications\Windows\Programmer Formsignal-POM.zip" -C deploy "Programmer Formsignal-POM"

### Editing and debugging in Visual Studio ###
After step 3, open `build\ProgrammerFormsignalPoM.sln` in Visual Studio 2019. The program is the startup project, and while debugging the Qt DLLs are found automatically. After adding or removing a source file, add it to `CMakeLists.txt`; after adding a screenshot to the manual, run the first cmake command of step 3 again. The screens (`ui/*.ui`) can be edited with Qt Designer (`C:\Qt\6.7.3\msvc2019_64\bin\designer.exe`); keep the names (objectName) of the widgets, since the code uses them.

## Building on macOS ##
With Qt 6.12 the program runs on macOS 14.4 or later (Apple silicon and Intel).

Needed: Xcode (start it once after installing), and Qt 6 with the components macOS, Additional Libraries → Qt Serial Port, and Build Tools → CMake, installed in the default folder `~/Qt`. In Terminal, in the directory `src/Qt` of this repository:

    ./build-macos.sh

The script builds the program and makes the ZIP file (with the Qt frameworks) in `Compiled-Applications/macOS`. The program itself is also in the directory `deploy`. The directories `build` and `deploy` are first removed. For another Qt version, change the two settings at the top of the file. If "permission denied" is reported, use `sh build-macos.sh`.

The preferences are stored in `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`, the logfile in `~/Library/Logs/TMC-Logfiles`. Allow the access to the local network when macOS asks for it.

## Building on Linux ##
Needed: CMake (3.16 or later), a C++17 compiler and Qt 6 (Widgets, Network, SerialPort and LinguistTools). On Ubuntu / Debian:

    sudo apt install cmake g++ qt6-base-dev libqt6serialport6-dev qt6-tools-dev qt6-l10n-tools

From the directory `src/Qt` of this repository:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build

The program is `build/Programmer Formsignal-POM`.

---

# Quellcode der macOS-, Windows- und Linux-Versionen (DE)
Der C++-/Qt-6-Quellcode; derselbe Code wird für macOS, Windows und Linux verwendet. Die übersetzten Programme und die Installationsanleitungen stehen in [Compiled-Applications/macOS](../../Compiled-Applications/macOS/README.md), [Compiled-Applications/Windows](../../Compiled-Applications/Windows/README.md) und [Compiled-Applications/Linux](../../Compiled-Applications/Linux/README.md). Die Tabelle oben (EN) beschreibt die Verzeichnisse.

Das Hilfefenster zeigt die Anleitung aus dem Verzeichnis `Manual` dieses Repositorys. Zum Übersetzen des Programms wird deshalb das ganze Repository benötigt.

### Texte ändern ###
Nach dem Ändern oder Hinzufügen eines Textes im Quellcode oder in einem Fenster die Sprachdateien im Verzeichnis `src/Qt` aktualisieren (Befehl `lupdate`, siehe oben) und die Texte mit Qt Linguist (Teil von Qt) oder einem Texteditor eintragen.

## Übersetzen unter Windows ##
Benötigt: Visual Studio 2019 und Qt 6.7 für MSVC 2019. Ab Qt 6.8 gibt es nur Pakete für MSVC 2022; mit Visual Studio 2022 kann Qt 6.8 oder neuer auf dieselbe Weise verwendet werden (mit `msvc2022_64` statt `msvc2019_64`). Visual Studio 2019 läuft (mit Emulation) auch unter Windows 11 auf ARM; das Ergebnis ist dasselbe x64-Programm.

### 1. Visual Studio 2019 ###
Im Visual Studio Installer bei Visual Studio 2019 „Ändern“ wählen und ankreuzen (englische Bezeichnungen; in einer deutschen Installation entsprechend übersetzt):
- Workload „Desktop development with C++“.
- Komponente „C++ CMake tools for Windows“ (Reiter Individual components, oder in den Details des Workloads).

### 2. Qt ###
1. Den Qt Online Installer für Windows x64 von [qt.io/download-qt-installer-oss](https://www.qt.io/download-qt-installer-oss) herunterladen. Der Installer fragt nach einem (kostenlosen) Qt-Konto.
2. „Custom installation“ wählen. „Archive“ wählen (Menü Show, rechts neben dem Suchfeld), um die älteren Qt-Versionen zu sehen; das Laden kann einige Minuten dauern. Auf „None“ klicken, um alles abzuwählen.
3. Unter Qt for Development → Qt → Qt 6.7.3 nur ankreuzen:
   - MSVC 2019 64-bit
   - Additional Libraries → Qt Serial Port
4. In den Standardordner `C:\Qt` installieren (etwa 2 GB). Die Befehle unten gehen von `C:\Qt\6.7.3\msvc2019_64` aus; bei einem anderen Ordner oder einer anderen Version anpassen.

### Alles in einem: build-windows.bat ###
Nach den Schritten 1 und 2 auf [build-windows.bat](build-windows.bat) in `src\Qt` doppelklicken. Die Datei führt die Schritte 3 und 4 aus: Sie übersetzt das Programm und erstellt die ZIP-Datei in `Compiled-Applications\Windows`. Die Verzeichnisse `build` und `deploy` werden zuerst gelöscht; das Programm deshalb vorher schließen. Für andere Versionen von Visual Studio oder Qt die drei Einstellungen oben in der Datei anpassen. Die einzelnen Befehle sind:

### 3. Übersetzen ###
„x64 Native Tools Command Prompt for VS 2019“ öffnen (Startmenü → Visual Studio 2019) und in das Verzeichnis `src\Qt` dieses Repositorys wechseln:

    cmake -S . -B build -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH=C:\Qt\6.7.3\msvc2019_64
    cmake --build build --config Release

Das Programm ist `build\Release\Programmer Formsignal-POM.exe`. Nach einer Änderung einer Quell- oder .ui-Datei genügt der zweite Befehl.

### 4. Weitergeben ###
Das Programm braucht die Qt-DLLs. `windeployqt` kopiert diese neben das Programm, in den Ordner `deploy\Programmer Formsignal-POM`. Danach die DirectX-Shader-Compiler löschen, die windeployqt eventuell hinzufügt; das Programm verwendet sie nicht:

    mkdir "deploy\Programmer Formsignal-POM"
    copy /y "build\Release\Programmer Formsignal-POM.exe" "deploy\Programmer Formsignal-POM"
    C:\Qt\6.7.3\msvc2019_64\bin\windeployqt.exe --release --no-translations --no-opengl-sw --no-system-d3d-compiler --no-compiler-runtime "deploy\Programmer Formsignal-POM\Programmer Formsignal-POM.exe"
    del "deploy\Programmer Formsignal-POM\dxcompiler.dll" "deploy\Programmer Formsignal-POM\dxil.dll"

Das Programm in `deploy\Programmer Formsignal-POM` testen. Die ZIP-Datei für [Compiled-Applications/Windows](../../Compiled-Applications/Windows) mit dem Programm `tar` von Windows erstellen:

    tar -a -c -f "..\..\Compiled-Applications\Windows\Programmer Formsignal-POM.zip" -C deploy "Programmer Formsignal-POM"

### Bearbeiten und Debuggen in Visual Studio ###
Nach Schritt 3 `build\ProgrammerFormsignalPoM.sln` in Visual Studio 2019 öffnen. Das Programm ist das Startprojekt, und beim Debuggen werden die Qt-DLLs automatisch gefunden. Nach dem Hinzufügen oder Entfernen einer Quelldatei diese in `CMakeLists.txt` eintragen; nach dem Hinzufügen eines Bildes zur Anleitung den ersten cmake-Befehl aus Schritt 3 erneut ausführen. Die Fenster (`ui/*.ui`) können mit Qt Designer bearbeitet werden (`C:\Qt\6.7.3\msvc2019_64\bin\designer.exe`); die Namen (objectName) der Widgets beibehalten, da der Code sie verwendet.

## Übersetzen unter macOS ##
Mit Qt 6.12 läuft das Programm unter macOS 14.4 oder neuer (Apple Silicon und Intel).

Benötigt: Xcode (nach der Installation einmal starten) und Qt 6 mit den Komponenten macOS, Additional Libraries → Qt Serial Port und Build Tools → CMake, installiert im Standardordner `~/Qt`. Im Terminal, im Verzeichnis `src/Qt` dieses Repositorys:

    ./build-macos.sh

Das Skript übersetzt das Programm und erstellt die ZIP-Datei (mit den Qt-Frameworks) in `Compiled-Applications/macOS`. Das Programm selbst steht auch im Verzeichnis `deploy`. Die Verzeichnisse `build` und `deploy` werden zuerst gelöscht. Für eine andere Qt-Version die zwei Einstellungen oben in der Datei anpassen. Wird „permission denied“ gemeldet, `sh build-macos.sh` verwenden.

Die Einstellungen stehen in `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`, die Logdatei in `~/Library/Logs/TMC-Logfiles`. Den Zugriff auf das lokale Netzwerk erlauben, wenn macOS danach fragt.

## Übersetzen unter Linux ##
Benötigt: CMake (3.16 oder neuer), ein C++17-Compiler und Qt 6 (Widgets, Network, SerialPort und LinguistTools). Unter Ubuntu / Debian:

    sudo apt install cmake g++ qt6-base-dev libqt6serialport6-dev qt6-tools-dev qt6-l10n-tools

Im Verzeichnis `src/Qt` dieses Repositorys:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build

Das Programm ist `build/Programmer Formsignal-POM`.

---

# Broncode van de macOS-, Windows- en Linux-versies (NL)
De C++-/Qt-6-broncode; voor macOS, Windows en Linux wordt dezelfde code gebruikt. De gecompileerde programma's en de installatie-instructies staan in [Compiled-Applications/macOS](../../Compiled-Applications/macOS/README.md), [Compiled-Applications/Windows](../../Compiled-Applications/Windows/README.md) en [Compiled-Applications/Linux](../../Compiled-Applications/Linux/README.md). De tabel hierboven (EN) beschrijft de directories.

Het helpvenster toont de handleiding uit de directory `Manual` van deze repository. Om te bouwen is daarom de hele repository nodig.

### Teksten wijzigen ###
Werk na het wijzigen of toevoegen van een tekst in de broncode of in een venster de taalbestanden bij vanuit de directory `src/Qt` (commando `lupdate`, zie hierboven), en vul de vertalingen in met Qt Linguist (onderdeel van Qt) of een teksteditor.

## Bouwen op Windows ##
Nodig: Visual Studio 2019 en Qt 6.7 voor MSVC 2019. Vanaf Qt 6.8 zijn er alleen pakketten voor MSVC 2022; met Visual Studio 2022 kan Qt 6.8 of nieuwer op dezelfde manier gebruikt worden (met `msvc2022_64` in plaats van `msvc2019_64`). Visual Studio 2019 draait (onder emulatie) ook op Windows 11 op ARM; het resultaat is hetzelfde x64-programma.

### 1. Visual Studio 2019 ###
Kies in de Visual Studio Installer bij Visual Studio 2019 "Wijzigen" en vink aan (Engelse namen; in een Nederlandse installatie vertaald):
- Workload "Desktop development with C++".
- Onderdeel "C++ CMake tools for Windows" (tab Individual components, of in de details van de workload).

### 2. Qt ###
1. Download de Qt Online Installer voor Windows x64 van [qt.io/download-qt-installer-oss](https://www.qt.io/download-qt-installer-oss). De installer vraagt om een (gratis) Qt-account.
2. Kies "Custom installation". Kies "Archive" (menu Show, rechts naast het zoekveld) om de oudere Qt-versies te zien; het laden kan enkele minuten duren. Klik op "None" om alles uit te vinken.
3. Vink onder Qt for Development → Qt → Qt 6.7.3 alleen aan:
   - MSVC 2019 64-bit
   - Additional Libraries → Qt Serial Port
4. Installeer in de standaardmap `C:\Qt` (ongeveer 2 GB). De commando's hieronder gaan uit van `C:\Qt\6.7.3\msvc2019_64`; pas ze aan bij een andere map of versie.

### Alles in één: build-windows.bat ###
Dubbelklik na stap 1 en 2 op [build-windows.bat](build-windows.bat) in `src\Qt`. Die doet stap 3 en 4: het programma bouwen en het ZIP-bestand maken in `Compiled-Applications\Windows`. De directories `build` en `deploy` worden eerst verwijderd; sluit het programma dus voordat je begint. Pas voor andere versies van Visual Studio of Qt de drie instellingen bovenin het bestand aan. De losse commando's zijn:

### 3. Bouwen ###
Open "x64 Native Tools Command Prompt for VS 2019" (Startmenu → Visual Studio 2019) en ga naar de directory `src\Qt` van deze repository:

    cmake -S . -B build -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH=C:\Qt\6.7.3\msvc2019_64
    cmake --build build --config Release

Het programma is `build\Release\Programmer Formsignal-POM.exe`. Na een wijziging van een bron- of .ui-bestand is alleen het tweede commando nodig.

### 4. Verspreiden ###
Het programma heeft de Qt-DLL's nodig. `windeployqt` kopieert die naast het programma, in de map `deploy\Programmer Formsignal-POM`. Verwijder daarna de DirectX-shadercompilers die windeployqt mogelijk toevoegt; het programma gebruikt ze niet:

    mkdir "deploy\Programmer Formsignal-POM"
    copy /y "build\Release\Programmer Formsignal-POM.exe" "deploy\Programmer Formsignal-POM"
    C:\Qt\6.7.3\msvc2019_64\bin\windeployqt.exe --release --no-translations --no-opengl-sw --no-system-d3d-compiler --no-compiler-runtime "deploy\Programmer Formsignal-POM\Programmer Formsignal-POM.exe"
    del "deploy\Programmer Formsignal-POM\dxcompiler.dll" "deploy\Programmer Formsignal-POM\dxil.dll"

Test het programma in `deploy\Programmer Formsignal-POM`. Maak het ZIP-bestand voor [Compiled-Applications/Windows](../../Compiled-Applications/Windows) met het programma `tar` van Windows:

    tar -a -c -f "..\..\Compiled-Applications\Windows\Programmer Formsignal-POM.zip" -C deploy "Programmer Formsignal-POM"

### Bewerken en debuggen in Visual Studio ###
Open na stap 3 `build\ProgrammerFormsignalPoM.sln` in Visual Studio 2019. Het programma is het opstartproject, en tijdens het debuggen worden de Qt-DLL's automatisch gevonden. Voeg na het toevoegen of verwijderen van een bronbestand dat toe in `CMakeLists.txt`; voer na het toevoegen van een afbeelding aan de handleiding het eerste cmake-commando van stap 3 opnieuw uit. De schermen (`ui/*.ui`) kunnen bewerkt worden met Qt Designer (`C:\Qt\6.7.3\msvc2019_64\bin\designer.exe`); houd de namen (objectName) van de widgets gelijk, want de code gebruikt die.

## Bouwen op macOS ##
Met Qt 6.12 draait het programma op macOS 14.4 of nieuwer (Apple silicon en Intel).

Nodig: Xcode (na het installeren één keer starten) en Qt 6 met de onderdelen macOS, Additional Libraries → Qt Serial Port en Build Tools → CMake, geïnstalleerd in de standaardmap `~/Qt`. In Terminal, in de directory `src/Qt` van deze repository:

    ./build-macos.sh

Het script bouwt het programma en maakt het ZIP-bestand (met de Qt-frameworks) in `Compiled-Applications/macOS`. Het programma zelf staat ook in de directory `deploy`. De directories `build` en `deploy` worden eerst verwijderd. Pas voor een andere Qt-versie de twee instellingen bovenin het bestand aan. Komt er een melding "permission denied", gebruik dan `sh build-macos.sh`.

De voorkeuren staan in `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`, de logfile in `~/Library/Logs/TMC-Logfiles`. Sta toegang tot het lokale netwerk toe als macOS daarom vraagt.

## Bouwen op Linux ##
Nodig: CMake (3.16 of nieuwer), een C++17-compiler en Qt 6 (Widgets, Network, SerialPort en LinguistTools). Op Ubuntu / Debian:

    sudo apt install cmake g++ qt6-base-dev libqt6serialport6-dev qt6-tools-dev qt6-l10n-tools

Vanuit de directory `src/Qt` van deze repository:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build

Het programma is `build/Programmer Formsignal-POM`.
