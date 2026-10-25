#ifndef ONAIR_H
#define ONAIR_H

#include "Common.h"

// "Now on air": stations from the EiBi schedule that broadcast right now
// within the current band.

// Collect the list for the current band. Returns the number of entries, or -1
// when the schedule or the clock is not available.
int onAirCollect();
int onAirCount();
void onAirScroll(int16_t enc);
bool onAirTune();           // Tune to the selected entry, true on success
void drawOnAir();

#endif // ONAIR_H
