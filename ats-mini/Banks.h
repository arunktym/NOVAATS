#ifndef BANKS_H
#define BANKS_H

#include "Common.h"

// Memory banks: the 99 memory slots can be swapped as a whole between
// three banks stored on the flash file system.
#define BANK_COUNT 3

extern uint8_t bankIdx;
extern char bankNames[BANK_COUNT][12];
const char *bankName(uint8_t idx);
int getTotalBanks();

// Save the current memories into the current bank, then load another one
bool bankSwitch(uint8_t idx);

#endif // BANKS_H
