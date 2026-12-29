#ifndef REGION_H
#define REGION_H

#include "Common.h"

// Daylight saving rule sets used by the clock
#define DST_NONE   0  // No daylight saving
#define DST_AU     1  // First Sunday October 02:00 to first Sunday April 03:00 (local)
#define DST_NZ     2  // Last Sunday September 02:00 to first Sunday April 03:00 (local)
#define DST_EU     3  // Last Sunday March 01:00 UTC to last Sunday October 01:00 UTC
#define DST_US     4  // Second Sunday March 02:00 to first Sunday November 02:00 (local)

// A country or region profile. Applying it configures the FM and MW bands,
// FM de-emphasis, RDS style and the default time zone in one step.
typedef struct
{
  const char *name;       // Shown in the menu
  const char *shortName;  // Two or three letter code for the status line
  uint32_t fmMin;         // FM band lower edge in Hz
  uint32_t fmMax;         // FM band upper edge in Hz
  uint32_t fmDefault;     // FM frequency to start on in Hz
  int8_t   fmStepIdx;     // Index into the FM steps table (2 = 100 kHz, 3 = 200 kHz)
  uint32_t mwMin;         // MW band lower edge in Hz
  uint32_t mwMax;         // MW band upper edge in Hz
  uint32_t mwDefault;     // MW frequency to start on in Hz
  int8_t   mwStepIdx;     // Index into the AM steps table (2 = 9 kHz, 3 = 10 kHz)
  uint8_t  fmRegionIdx;   // De-emphasis: 0 = 50 us, 1 = 75 us
  uint8_t  rdsModeIdx;    // Index into the RDS modes table
  const char *utcDesc;    // Default time zone, matched against the UTC offsets table
} Region;

extern const Region regions[];
extern uint8_t regionIdx;

int getTotalRegions();
int regionFind(const char *name);   // Index by name, or -1

// Configure bands, de-emphasis, RDS and the clock for a region, re-tune if
// needed and save. With setDefaults, the FM/MW tuning, RDS mode and time zone
// are reset to the region's defaults as well.
void regionApply(uint8_t idx, bool setDefaults);

// Restore just the FM/MW band limits for the saved region at startup,
// before the receiver has been initialized.
void regionRestore();

// True on the first boot after a preferences reset until a region is chosen
extern bool regionSetupPending;

#endif // REGION_H
