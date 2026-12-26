//
//  SignalStore.cpp
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  Stores the CV values that have been written into the decoders, since the decoders can not be read.
//  All signals are stored in a single text file, that can be read with every text editor:
//
//    [Address197]
//    CV33_TotalStepsLow=188
//    ...
//    LastSet=2026-12-25T15:35:00
//
//  The address is the first of the four switch addresses of the decoder. Only CVs that have been written are stored.
//  The directory of the file is set via the preferences, so that several computers may use the same file.
//

#include "SignalStore.h"
#include "DccDecoder.h"
#include "CvNames.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <algorithm>

static const char *FILE_NAME = "Formsignals.ini";

static QString cvKey(int number)
{
  switch (number) {
    case CV::TotalStepsLow:  return "CV33_TotalStepsLow";
    case CV::TotalStepsHigh: return "CV34_TotalStepsHigh";
    case CV::Speed:          return "CV35_Speed";
    case CV::Scenario:       return "CV36_Scenario";
    case CV::InvertDir:      return "CV37_InvertDir";
    case CV::ExtraSteps:     return "CV38_ExtraSteps";
    case CV::PowerWhenIdle:  return "CV39_PowerWhenIdle";
    case CV::PowerOnBefore:  return "CV40_PowerOnBefore";
    case CV::PowerOffAfter:  return "CV41_PowerOffAfter";
    case CV::StepDelay:      return "CV42_StepDelay";
    case CV::LampMaxHp0:     return "CV43_LampMaxHp0";
    case CV::LampMaxHp1:     return "CV44_LampMaxHp1";
    default:                 return QString("CV%1").arg(number);
  }
}

static QString groupFor(int decoderAddress)
{
  return QString("Address%1").arg(decoderAddress * 4 + 1);
}

static QString defaultDirectory()
{
  return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

QString SignalStore::fileNameFor(const QString &directory)
{
  QString path = QDir::fromNativeSeparators(directory.trimmed());
  if (path.isEmpty()) path = defaultDirectory();
  return QDir(path).filePath(FILE_NAME);
}

QString SignalStore::fileName()
{
  QSettings settings("Programmer Formsignal-POM", "Settings");
  return fileNameFor(settings.value("DataDirectory").toString());
}

bool SignalStore::isAvailable()
{
  // The default directory is created if it does not exist. A directory that was chosen by the user is not: if it does
  // not exist, it is probably on a disk or NAS that is not connected
  QString directory = QFileInfo(fileName()).absolutePath();
  if (directory == QDir(defaultDirectory()).absolutePath()) return QDir().mkpath(directory);
  return QDir(directory).exists();
}

void SignalStore::load(DccDecoder *decoder)
{
  decoder->initialise();
  if (!decoder->hasAddress() || !isAvailable()) return;
  QSettings file(fileName(), QSettings::IniFormat);
  file.beginGroup(groupFor(decoder->decoderAddress));
  for (int number : DccDecoder::signalCvs()) {
    if (!file.contains(cvKey(number))) continue;
    uint8_t value = qBound(0, file.value(cvKey(number)).toInt(), 255);
    decoder->setCv(number, value);
    decoder->setWrittenCv(number, value);
  }
  decoder->signalType = qBound(0, file.value("SignalType", 0).toInt(), 2);
  decoder->lastSet = QDateTime::fromString(file.value("LastSet").toString(), Qt::ISODate);
}

bool SignalStore::save(const DccDecoder *decoder)
{
  if (!decoder->hasAddress() || !isAvailable()) return false;
  QSettings file(fileName(), QSettings::IniFormat);
  file.beginGroup(groupFor(decoder->decoderAddress));
  for (int number : DccDecoder::signalCvs())
    if (decoder->isWritten(number)) file.setValue(cvKey(number), decoder->getWrittenCv(number));
  file.setValue("SignalType", decoder->signalType);
  if (decoder->lastSet.isValid()) file.setValue("LastSet", decoder->lastSet.toString(Qt::ISODate));
  file.sync();
  return file.status() == QSettings::NoError;
}

bool SignalStore::remove(int decoderAddress)
{
  if (!isAvailable()) return false;
  QSettings file(fileName(), QSettings::IniFormat);
  file.remove(groupFor(decoderAddress));
  file.sync();
  return file.status() == QSettings::NoError;
}

QList<int> SignalStore::storedAddresses()
{
  QList<int> addresses;
  if (!isAvailable()) return addresses;
  QSettings file(fileName(), QSettings::IniFormat);
  const QStringList groups = file.childGroups();
  for (const QString &group : groups) {
    int decoderAddress = (group.mid(QString("Address").length()).toInt() - 1) / 4;
    if (group == groupFor(decoderAddress)) addresses.append(decoderAddress);   // Skips groups that are not ours
  }
  std::sort(addresses.begin(), addresses.end());
  return addresses;
}

bool SignalStore::changeDirectory(const QString &oldDirectory, const QString &newDirectory)
{
  // Take the existing file along to the new directory. A file that is already there (for example since another computer
  // uses the same directory) is not overwritten. The old file is kept.
  QString oldFile = fileNameFor(oldDirectory);
  QString newFile = fileNameFor(newDirectory);
  if (QFile::exists(newFile) || !QFile::exists(oldFile)) return true;
  return QFile::copy(oldFile, newFile);
}
