#ifndef SCREENS_H
#define SCREENS_H

#include "Common.h"

// Full-screen clock shown while the display "sleeps" in Clock mode
void drawClockScreen(bool force = false);

// Built-in NOVAATS splash screen, used when no custom PNG is installed
void drawNovaatsSplash();

// Quick tour pages shown after the first-boot setup or from Settings
#define TOUR_PAGES 4
extern uint8_t tourPage;
void drawTour();

#endif // SCREENS_H
