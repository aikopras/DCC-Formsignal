//
//  main.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Installs and sets the Formsignal decoder, for Windows, Linux and macOS
//

#include "MainWindow.h"
#include "FontSizes.h"
#include "PreferencesDialog.h"
#include <QApplication>
#include <QIcon>
#include <QPalette>
#include <QStyleFactory>
#include <QTranslator>

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  app.setApplicationName("Programmer Formsignal-POM");
  app.setApplicationVersion(APP_VERSION);
  app.setWindowIcon(QIcon(":/PoM-Formsignal-icon.png"));
  // The texts in the source code and the .ui files are in English. See the directory i18n for the translations
  QTranslator translator;
  if (translator.load(":/i18n/formsignal_" + PreferencesDialog::language())) app.installTranslator(&translator);
  // The screens have fixed positions and sizes. The Fusion style looks the same on Windows, Linux and macOS
  app.setStyle(QStyleFactory::create("Fusion"));
  // Disabled buttons, labels and fields: lighter text
  QPalette palette = app.palette();
  for (QPalette::ColorRole role : {QPalette::ButtonText, QPalette::WindowText, QPalette::Text})
    palette.setColor(QPalette::Disabled, role, QColor(175, 175, 175));
  app.setPalette(palette);
  app.setStyleSheet("QTabWidget::tab-bar {alignment: center;}");
  // The standard font of macOS is 13 pixels; 10 points is 13.3 pixels (Windows and Linux)
  // To be set after the style sheet: on macOS setStyleSheet restores the fonts of the system
  QFont font = app.font();
  font.setPointSizeF(10 * FONT_SCALE);                   // macOS: see FontSizes.h
  app.setFont(font);
  MainWindow window;
  window.show();
  return app.exec();
}
