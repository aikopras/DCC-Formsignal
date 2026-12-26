//
//  HelpWindow.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Shows the manual, in the language of the program. These are the same files as on GitHub (Manual/Manual.md,
//  Manual.de.md and Manual.nl.md); CMakeLists.txt puts them, with the screenshots, as resources (:/help) in the program.
//  Links to web sites are shown in the web browser.
//

#include "HelpWindow.h"
#include "PreferencesDialog.h"
#include <QTextBrowser>
#include <QTextDocument>
#include <QVBoxLayout>

HelpWindow::HelpWindow(QWidget *parent) : QWidget(parent, Qt::Window)
{
  setWindowTitle(tr("Programmer Formsignal-POM Help"));
  resize(920, 700);
  QTextBrowser *browser = new QTextBrowser(this);
  browser->setOpenExternalLinks(true);
  QString language = PreferencesDialog::language();
  QString fileName = (language == "en") ? "Manual.md" : "Manual." + language + ".md";
  browser->setSource(QUrl("qrc:/help/" + fileName), QTextDocument::MarkdownResource);
  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->addWidget(browser);
}
