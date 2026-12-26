@echo off
rem Programmer Formsignal-POM: build the Windows version (December 2026)
rem Start with a double click, or from a command prompt in this directory. See README.md.
rem Builds the program (Release), and makes the zip file with the program and the Qt DLLs in
rem ..\..\Compiled-Applications\Windows. The directories build and deploy are first removed.
rem Requires Visual Studio (with "C++ CMake tools for Windows") and Qt 6 for MSVC (with Qt Serial Port).

setlocal

rem ---- Settings: adapt these three lines to the installed Visual Studio and Qt versions --------------------------
rem Visual Studio 2022: GENERATOR=Visual Studio 17 2022, VSVERSION=[17.0,18.0), Qt 6.8 or later with msvc2022_64
set "QTDIR=C:\Qt\6.7.3\msvc2019_64"
set "GENERATOR=Visual Studio 16 2019"
set "VSVERSION=[16.0,17.0)"
rem -------------------------------------------------------------------------------------------------------------

set "PROGRAM=Programmer Formsignal-POM"
set "ZIPDIR=..\..\Compiled-Applications\Windows"

cd /d "%~dp0"

rem The manual must be found relative to this directory (the complete repository must be unzipped)
if not exist "CMakeLists.txt" goto norepository
if not exist "..\..\Manual\Manual.md" goto norepository

rem Qt
if not exist "%QTDIR%\bin\windeployqt.exe" goto noqt

rem Visual Studio and its CMake, found with vswhere (installed together with Visual Studio)
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto novs
set "VSPATH="
"%VSWHERE%" -version "%VSVERSION%" -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath > "%TEMP%\formsignal-vspath.txt"
set /p VSPATH=<"%TEMP%\formsignal-vspath.txt"
del "%TEMP%\formsignal-vspath.txt"
if not defined VSPATH goto novs
set "CMAKE=%VSPATH%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if not exist "%CMAKE%" goto nocmake

echo Qt:            %QTDIR%
echo Visual Studio: %VSPATH%
echo.

rem Build the program
if exist build rmdir /s /q build
if exist deploy rmdir /s /q deploy
if exist deploy goto inuse
"%CMAKE%" -S . -B build -G "%GENERATOR%" -A x64 -DCMAKE_PREFIX_PATH="%QTDIR%"
if errorlevel 1 goto error
"%CMAKE%" --build build --config Release
if errorlevel 1 goto error

rem Copy the program to deploy, and add the Qt DLLs
mkdir "deploy\%PROGRAM%"
copy /y "build\Release\%PROGRAM%.exe" "deploy\%PROGRAM%" >nul
if errorlevel 1 goto error
"%QTDIR%\bin\windeployqt.exe" --release --no-translations --no-opengl-sw --no-system-d3d-compiler --no-compiler-runtime "deploy\%PROGRAM%\%PROGRAM%.exe"
if errorlevel 1 goto error
rem The DirectX shader compilers that windeployqt may add are not used by the program
if exist "deploy\%PROGRAM%\dxcompiler.dll" del "deploy\%PROGRAM%\dxcompiler.dll"
if exist "deploy\%PROGRAM%\dxil.dll" del "deploy\%PROGRAM%\dxil.dll"

rem Make the zip file
if not exist "%ZIPDIR%" mkdir "%ZIPDIR%"
if exist "%ZIPDIR%\%PROGRAM%.zip" del "%ZIPDIR%\%PROGRAM%.zip"
tar -a -c -f "%ZIPDIR%\%PROGRAM%.zip" -C deploy "%PROGRAM%"
if errorlevel 1 goto error

echo.
echo Ready. The zip file is in Compiled-Applications\Windows, the program with its Qt DLLs in src\Qt\deploy.
pause
exit /b 0

:norepository
echo ERROR: CMakeLists.txt or ..\..\Manual\Manual.md not found.
echo Unzip the complete repository and start this file in its directory src\Qt.
goto stop

:noqt
echo ERROR: %QTDIR%\bin\windeployqt.exe not found.
echo Install Qt for MSVC, or change QTDIR at the top of this file.
goto stop

:novs
echo ERROR: Visual Studio %VSVERSION% with C++ not found.
echo Install Visual Studio with the workload "Desktop development with C++",
echo or change GENERATOR and VSVERSION at the top of this file.
goto stop

:nocmake
echo ERROR: CMake not found in %VSPATH%.
echo Add the component "C++ CMake tools for Windows" with the Visual Studio Installer.
goto stop

:inuse
echo ERROR: the directory deploy can not be removed.
echo Close the program (and Explorer windows or command prompts in deploy) and try again.
goto stop

:error
echo.
echo ERROR: the build stopped, see the messages above.

:stop
pause
exit /b 1
