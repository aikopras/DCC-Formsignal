//
//  SignalStore.h
//  Programmer Formsignal-POM (Qt)
//
//  Created by Aiko Pras on 25-12-2026.
//  Copyright (c) 2026 by Aiko Pras. All rights reserved.
//
//  See SignalStore.cpp
//

#ifndef SIGNALSTORE_H
#define SIGNALSTORE_H

#include <QList>
#include <QString>

class DccDecoder;

class SignalStore
{
public:
  static QString fileNameFor(const QString &directory);   // Empty directory: the default directory
  static QString fileName();                              // With the directory of the preferences
  static bool isAvailable();                              // False if the directory does not exist (for example a NAS)
  static void load(DccDecoder *decoder);                  // Loads the values for decoder->decoderAddress
  static bool save(const DccDecoder *decoder);
  static bool remove(int decoderAddress);
  static QList<int> storedAddresses();                    // The decoder addresses in the file, in ascending order
  static bool changeDirectory(const QString &oldDirectory, const QString &newDirectory);
};

#endif // SIGNALSTORE_H
