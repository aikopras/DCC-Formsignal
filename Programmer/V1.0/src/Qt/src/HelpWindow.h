//
//  HelpWindow.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See HelpWindow.cpp
//

#ifndef HELPWINDOW_H
#define HELPWINDOW_H

#include <QWidget>

class HelpWindow : public QWidget
{
  Q_OBJECT

public:
  explicit HelpWindow(QWidget *parent = nullptr);
};

#endif // HELPWINDOW_H
