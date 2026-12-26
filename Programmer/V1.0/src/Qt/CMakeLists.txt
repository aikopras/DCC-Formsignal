# Programmer Formsignal-POM (version 1.0, December 2026)
# Runs on Windows, Linux and macOS. Requires Qt 6 (Widgets, Network, SerialPort, LinguistTools) and C++17.
# Build: see README.md in this directory
# The XpressNetQt library (in XpressNetQt) is a copy of the library in https://github.com/aikopras/XpressNet
# The help window shows the manual (../../Manual).

cmake_minimum_required(VERSION 3.16)
project(ProgrammerFormsignalPoM VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)

find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools)

# Visual Studio: the source files are UTF-8
if(MSVC)
  add_compile_options(/utf-8)
endif()

add_subdirectory(XpressNetQt)

add_executable(ProgrammerFormsignalPoM WIN32 MACOSX_BUNDLE
  src/main.cpp
  src/CvNames.h
  src/FontSizes.h
  src/DccDecoder.h
  src/DccDecoder.cpp
  src/SignalStore.h
  src/SignalStore.cpp
  src/PomConnection.h
  src/PomConnection.cpp
  src/MainWindow.h
  src/MainWindow.cpp
  src/PreferencesDialog.h
  src/PreferencesDialog.cpp
  src/HelpWindow.h
  src/HelpWindow.cpp
  src/tabs/DecoderTab.h
  src/tabs/DecoderTab.cpp
  src/tabs/InstallTab.h
  src/tabs/InstallTab.cpp
  src/tabs/SignalTab.h
  src/tabs/SignalTab.cpp
  src/tabs/OtherTab.h
  src/tabs/OtherTab.cpp
  src/tabs/OverviewTab.h
  src/tabs/OverviewTab.cpp
  ui/mainwindow.ui
  ui/preferencesdialog.ui
  ui/installtab.ui
  ui/signaltab.ui
  ui/othertab.ui
  ui/overviewtab.ui
  resources/resources.qrc
)

# Windows: the icon of the program
if(WIN32)
  target_sources(ProgrammerFormsignalPoM PRIVATE resources/Programmer-Formsignal-POM.rc)
endif()

# macOS: the icon of the program and the properties of the application bundle
if(APPLE)
  set(ICON_FILE ${CMAKE_CURRENT_SOURCE_DIR}/resources/PoM-Formsignal-icon.icns)
  target_sources(ProgrammerFormsignalPoM PRIVATE ${ICON_FILE})
  set_source_files_properties(${ICON_FILE} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
  set_target_properties(ProgrammerFormsignalPoM PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/resources/Info.plist.in
    MACOSX_BUNDLE_ICON_FILE PoM-Formsignal-icon.icns
    MACOSX_BUNDLE_GUI_IDENTIFIER AikoPras.Programmer-Formsignal-POM-Qt
    MACOSX_BUNDLE_BUNDLE_NAME "Programmer Formsignal-POM"
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_COPYRIGHT "Copyright © 2026 Aiko Pras. GNU Public License v3."
  )
endif()

# Visual Studio: this program is the startup project, and while debugging the Qt DLLs are found via PATH
if(MSVC)
  set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ProgrammerFormsignalPoM)
  set_target_properties(ProgrammerFormsignalPoM PROPERTIES VS_DEBUGGER_ENVIRONMENT "PATH=$<TARGET_FILE_DIR:Qt6::Core>;%PATH%")
endif()

# The German and Dutch texts, as resources with prefix /i18n. The .ts files are edited with Qt Linguist
qt_add_translation(QM_FILES i18n/formsignal_de.ts i18n/formsignal_nl.ts)
qt_add_resources(ProgrammerFormsignalPoM "translations" PREFIX "/i18n" BASE ${CMAKE_CURRENT_BINARY_DIR} FILES ${QM_FILES})

# The manual with its screenshots, as resources with prefix /help
set(MANUAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../Manual)
file(GLOB MANUAL_FILES CONFIGURE_DEPENDS ${MANUAL_DIR}/*.md ${MANUAL_DIR}/Screenshots/*.png)
qt_add_resources(ProgrammerFormsignalPoM "help" PREFIX "/help" BASE ${MANUAL_DIR} FILES ${MANUAL_FILES})

target_include_directories(ProgrammerFormsignalPoM PRIVATE src src/tabs)
target_link_libraries(ProgrammerFormsignalPoM PRIVATE Qt6::Widgets XpressNetQt)
target_compile_definitions(ProgrammerFormsignalPoM PRIVATE APP_VERSION="${PROJECT_VERSION}")
# The name of the program
set_target_properties(ProgrammerFormsignalPoM PROPERTIES OUTPUT_NAME "Programmer Formsignal-POM")
