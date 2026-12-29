#ifndef PRESETS_H
#define PRESETS_H

#include "Common.h"

// A broadcast station in a preset list
typedef struct
{
  uint32_t freq;      // Frequency in Hz
  uint8_t mode;       // FM or AM
  const char *name;   // Up to 9 characters
} PresetStation;

// A city or region with its preset stations
typedef struct
{
  const char *name;               // City name shown in the menu
  uint8_t region;                 // Index into the regions table this city belongs to
  const PresetStation *stations;  // Station list
  uint8_t count;                  // Number of stations
} PresetCity;

extern const PresetCity presetCities[];
extern uint8_t presetCityIdx;

int getTotalPresetCities();
const char *presetCityName(int cityIdx);

// Station lists can be replaced by a newer file downloaded over Wi-Fi.
// presetsInit() loads a downloaded file, if there is one, at startup.
// presetsDownload() fetches the current file; it returns the number of city
// lists, or -1 when there is no connection or the file is not usable.
void presetsInit();
int presetsDownload();

// Cities shown for the current region ("World" shows every city)
int presetVisibleCount();
int presetVisibleIndex(int n);   // n-th visible city -> index into presetCities

// Load a city's stations into the memory slots, starting at slot 0, or after
// the last used slot when append is set. Returns the number of memories written.
int presetLoad(uint8_t cityIdx, bool append = false);

// Index of a preset list by name, or -1
int presetFind(const char *name);

#endif // PRESETS_H
