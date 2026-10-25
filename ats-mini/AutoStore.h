#ifndef AUTOSTORE_H
#define AUTOSTORE_H

#include "Common.h"

// Seek through the current band from its lower edge and store every station
// found into free memory slots. Returns the number of stations stored.
// Works in FM and AM modes only. The encoder button aborts the run.
int autoStoreRun();

#endif // AUTOSTORE_H
