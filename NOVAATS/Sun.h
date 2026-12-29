#ifndef SUN_H
#define SUN_H

#include "Common.h"

// Maidenhead locator (4 or 6 characters), empty when not set
extern char locator[8];
bool sunLocatorValid();
bool sunLocatorToLatLon(const char *loc, double *lat, double *lon);

// Sunrise and sunset for today at the locator, in minutes after 00:00 UTC.
// Returns false without a locator or clock, or in polar day/night.
bool sunTimesUTC(int *riseMin, int *setMin);

// True when the sun is below the horizon at the locator right now
bool sunIsNight();

// Minutes until the next sunrise or sunset (grey line), -1 if unknown
int sunMinutesToGreyLine(bool *towardsSunrise);

// Night theme: 0 = off, otherwise theme index + 1
extern uint8_t nightThemeIdx;
extern uint8_t dayThemeIdx;
void sunTick();   // Call once a minute: switches themes at sunrise/sunset

#endif // SUN_H
