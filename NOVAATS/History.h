#ifndef HISTORY_H
#define HISTORY_H

#include "Common.h"

// Listening history: average signal strength per memory slot and local hour,
// collected while a memory is tuned. Tells you when a station is best heard.

void historyInit();
void historyTick();                    // Call once a minute
bool historyBest(int slot, uint8_t *bestHour, uint8_t *avgRssi, uint8_t *nowAvg);
void historySave();                    // Persist if changed
void historyTrack(bool on);            // Start clearing a slot when its station changes
void historyClearSlot(int slot);

#endif // HISTORY_H
