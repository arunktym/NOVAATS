#ifndef WEATHER_H
#define WEATHER_H

#include "Common.h"

// Current weather and today's range for the locator, from Open-Meteo over Wi-Fi
struct Weather
{
  bool valid;
  float temp;        // Current temperature, C
  float tmax, tmin;  // Today's range
  uint8_t code;      // WMO weather code
  uint32_t fetchedAt;
};

extern Weather weather;
extern bool weatherOn;

bool weatherFetch();                 // Blocks for a few seconds
void weatherTick();                  // Once a minute: refresh hourly when connected
const char *weatherDescription(uint8_t code);
bool weatherLine(char *text, size_t size);   // One-line summary, false if unavailable

#endif // WEATHER_H
