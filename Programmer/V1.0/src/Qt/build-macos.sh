#!/bin/sh
# Programmer Formsignal-POM: build the program for macOS (December 2026)
# Start in Terminal: ./build-macos.sh (or: sh build-macos.sh). See README.md.
# Builds the program (Release, for Apple silicon and Intel), and makes the zip file with the application and the Qt
# frameworks in ../../Compiled-Applications/macOS. The directories build and deploy are first removed.
# Requires Xcode and Qt 6 for macOS (with Qt Serial Port and CMake).

set -e

# ---- Settings: adapt these two lines to the installed Qt version ---------------------------------------------------
# MACOS_MIN is the oldest macOS version that this Qt version supports: Qt 6.12: 14.4
QTDIR="$HOME/Qt/6.12.1/macos"
MACOS_MIN="14.4"
# --------------------------------------------------------------------------------------------------------------------

PROGRAM="Programmer Formsignal-POM"
ZIPDIR="../../Compiled-Applications/macOS"
CMAKE="$HOME/Qt/Tools/CMake/CMake.app/Contents/bin/cmake"

cd "$(dirname "$0")"

# The manual must be found relative to this directory (the complete repository must be unzipped)
if [ ! -f ../../Manual/Manual.md ]; then
  echo "ERROR: ../../Manual/Manual.md not found."
  echo "Unzip the complete repository and start this file in its directory src/Qt."
  exit 1
fi
if [ ! -x "$QTDIR/bin/macdeployqt" ]; then
  echo "ERROR: $QTDIR/bin/macdeployqt not found."
  echo "Install Qt for macOS, or change QTDIR at the top of this file."
  exit 1
fi
if [ ! -x "$CMAKE" ]; then
  echo "ERROR: $CMAKE not found."
  echo "Add CMake (Build Tools) with ~/Qt/MaintenanceTool.app."
  exit 1
fi
if ! xcrun --find clang > /dev/null 2>&1; then
  echo "ERROR: the compiler of Xcode is not found. Install Xcode and start it once."
  exit 1
fi

# Build the program
rm -rf build deploy
"$CMAKE" -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$QTDIR" \
         -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOS_MIN" "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64"
"$CMAKE" --build build --parallel

# Copy the program to deploy and add the Qt frameworks. After that it must be signed again (ad hoc). Attributes that
# macOS or iCloud added to the files are first removed, since codesign refuses these
mkdir deploy
cp -R "build/$PROGRAM.app" deploy/
"$QTDIR/bin/macdeployqt" "deploy/$PROGRAM.app"
xattr -cr "deploy/$PROGRAM.app"
codesign --force --deep --sign - "deploy/$PROGRAM.app"
codesign --verify --deep --strict "deploy/$PROGRAM.app"

# Make the zip file. ditto keeps the symbolic links of the Qt frameworks
mkdir -p "$ZIPDIR"
rm -f "$ZIPDIR/$PROGRAM.zip"
ditto -c -k --keepParent "deploy/$PROGRAM.app" "$ZIPDIR/$PROGRAM.zip"

echo
echo "Architectures: $(lipo -archs "deploy/$PROGRAM.app/Contents/MacOS/$PROGRAM")"
echo "Ready. The zip file is in Compiled-Applications/macOS, the program in src/Qt/deploy."
