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

// Station alarms: follow up to 8 schedule entries and get told when they come on air
#define FOLLOW_MAX 8
struct FollowEntry { uint16_t freq; char name[24]; };
extern FollowEntry follows[FOLLOW_MAX];
extern uint8_t followCount;
extern bool followAutoTune;          // Tune automatically instead of just notifying
bool followAddSelected();            // Follow the highlighted On Air entry
bool followRemove(int idx);
bool followTick();                   // Once a minute; true when the display needs a redraw
int followIsFollowed(uint16_t freq, const char *name);

// Discover: tune each on-air station for a few seconds in turn
bool discoverStart();                // Builds the list, tunes the first entry
void discoverStop();
bool discoverTick();                 // Advance on timer; true when retuned
void discoverNext(int16_t dir);
bool discoverActive();
int discoverIndex();
