#ifndef AUTOSTORE_H
#define AUTOSTORE_H

#include "Common.h"

// Seek through the current band from its lower edge and store every station
// found into free memory slots. Returns the number of stations stored.
// Works in FM and AM modes only. The encoder button aborts the run.
int autoStoreRun();

#endif // AUTOSTORE_H

// ETM (easy tuning): scan the band once into a temporary list, then step
// through the stations found with the encoder.
int etmScan();                 // Returns the number of stations found
int etmCount();
int etmIndex();
bool etmStep(int16_t enc);     // Tune to the next/previous found station
