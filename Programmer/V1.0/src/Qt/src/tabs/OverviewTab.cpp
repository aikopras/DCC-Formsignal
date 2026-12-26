//
//  OverviewTab.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 26-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  The OVERVIEW tab: all signals in the file with the saved settings (see SignalStore), sorted by DCC address.
//  A click on a line selects that signal; the line of the selected signal is bold.
//  Each line has a button to delete the saved settings of that signal. Nothing is sent to the decoder.
//

#include "OverviewTab.h"
#include "ui_overviewtab.h"
#include "MainWindow.h"
#include "DccDecoder.h"
#include "SignalStore.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>

enum Column {AddressColumn, PomColumn, MotorsColumn, LastSetColumn, DeleteColumn};

OverviewTab::OverviewTab(MainWindow *mainWindow) : DecoderTab(mainWindow), ui(new Ui::OverviewTab)
{
  ui->setupUi(this);
  ui->table->setHorizontalHeaderLabels({tr("DCC address"), tr("PoM address"), tr("Stepper motors"), tr("Last change"), QString()});
  ui->table->setColumnWidth(AddressColumn, 90);
  ui->table->setColumnWidth(PomColumn, 90);
  ui->table->setColumnWidth(MotorsColumn, 120);
  ui->table->setColumnWidth(LastSetColumn, 150);
  ui->table->horizontalHeader()->setStretchLastSection(true);              // The column with the buttons
  ui->table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
  ui->table->horizontalHeader()->setSectionsClickable(false);
  ui->table->verticalHeader()->hide();
  ui->table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  ui->table->setSelectionMode(QAbstractItemView::NoSelection);
  // Queued, since selecting a signal fills the table again
  connect(ui->table, &QTableWidget::cellClicked, this, [this](int row) {
    int switchAddress = ui->table->item(row, AddressColumn)->text().toInt();
    this->mainWindow->chooseDecoder((switchAddress - 1) / 4);
  }, Qt::QueuedConnection);
}

OverviewTab::~OverviewTab()
{
  delete ui;
}

void OverviewTab::showEvent(QShowEvent *event)
{
  // Another computer may have changed the file
  updateTab();
  DecoderTab::showEvent(event);
}

void OverviewTab::updateTab()
{
  const QList<int> addresses = SignalStore::storedAddresses();
  ui->table->setRowCount(addresses.size());
  for (int row = 0; row < addresses.size(); row++) {
    DccDecoder stored;
    stored.decoderAddress = addresses[row];
    SignalStore::load(&stored);
    QFont font = ui->table->font();
    font.setBold(stored.decoderAddress == decoder->decoderAddress);
    auto showText = [this, row, font](Column column, const QString &text) {
      QTableWidgetItem *item = new QTableWidgetItem(text);
      item->setTextAlignment(Qt::AlignCenter);
      item->setFont(font);
      ui->table->setItem(row, column, item);
    };
    showText(AddressColumn, QString::number(stored.firstOutput()));
    showText(PomColumn, QString::number(stored.pomAddress()));
    showText(MotorsColumn, QString::number((stored.signalType == TwoMotors) ? 2 : 1));
    showText(LastSetColumn, mainWindow->lastSetText(stored));
    QPushButton *button = new QPushButton(tr("Delete"));
    int address = stored.decoderAddress;
    // Queued, since the button itself is removed from the table
    connect(button, &QPushButton::clicked, this, [this, address]() {deletePushed(address);}, Qt::QueuedConnection);
    ui->table->setCellWidget(row, DeleteColumn, button);
  }
  ui->textDirectory->setText(SignalStore::isAvailable() ? QString() : tr("The directory with the saved settings is not available."));
}

void OverviewTab::deletePushed(int decoderAddress)
{
  if (QMessageBox::question(this, "Programmer Formsignal-POM",
      tr("Delete the saved settings of DCC address %1?").arg(decoderAddress * 4 + 1)) != QMessageBox::Yes) return;
  mainWindow->deleteStoredSettings(decoderAddress);
}
