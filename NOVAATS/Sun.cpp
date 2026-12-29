#include "Common.h"
#include "Sun.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Storage.h"
#include <math.h>
#include <time.h>

char locator[8] = "";
uint8_t nightThemeIdx = 0;
uint8_t dayThemeIdx = 0;

bool sunLocatorToLatLon(const char *loc, double *lat, double *lon)
{
  size_t n = strlen(loc);
  if(n != 4 && n != 6) return(false);
  char a = toupper(loc[0]), b = toupper(loc[1]);
  if(a < 'A' || a > 'R' || b < 'A' || b > 'R') return(false);
  if(!isdigit(loc[2]) || !isdigit(loc[3])) return(false);
  double lo = (a - 'A') * 20.0 - 180.0 + (loc[2] - '0') * 2.0;
  double la = (b - 'A') * 10.0 - 90.0 + (loc[3] - '0') * 1.0;
  if(n == 6)
  {
    char c = toupper(loc[4]), d = toupper(loc[5]);
    if(c < 'A' || c > 'X' || d < 'A' || d > 'X') return(false);
    lo += (c - 'A') * (2.0 / 24) + (1.0 / 24);
    la += (d - 'A') * (1.0 / 24) + (0.5 / 24);
  }
  else { lo += 1.0; la += 0.5; }
  if(lat) *lat = la;
  if(lon) *lon = lo;
  return(true);
}

bool sunLocatorValid() { return(sunLocatorToLatLon(locator, nullptr, nullptr)); }

// NOAA-style sunrise/sunset approximation (civil twilight not included)
static bool sunCalc(double lat, double lon, int dayOfYear, int year, int *riseMin, int *setMin)
{
  const double rad = M_PI / 180.0;
  double gamma = 2 * M_PI / 365.0 * (dayOfYear - 1 + 0.5);
  double eqtime = 229.18 * (0.000075 + 0.001868 * cos(gamma) - 0.032077 * sin(gamma)
                  - 0.014615 * cos(2 * gamma) - 0.040849 * sin(2 * gamma));
  double decl = 0.006918 - 0.399912 * cos(gamma) + 0.070257 * sin(gamma) - 0.006758 * cos(2 * gamma)
                + 0.000907 * sin(2 * gamma) - 0.002697 * cos(3 * gamma) + 0.00148 * sin(3 * gamma);
  double zenith = 90.833 * rad;
  double cosHa = cos(zenith) / (cos(lat * rad) * cos(decl)) - tan(lat * rad) * tan(decl);
  if(cosHa > 1 || cosHa < -1) return(false);
  double ha = acos(cosHa) / rad;   // degrees
  double rise = 720 - 4 * (lon + ha) - eqtime;
  double set  = 720 - 4 * (lon - ha) - eqtime;
  while(rise < 0) rise += 1440; while(rise >= 1440) rise -= 1440;
  while(set < 0) set += 1440;   while(set >= 1440) set -= 1440;
  // Rounding can reach 24:00; wrap it to 00:00
  if(riseMin) *riseMin = (int)(rise + 0.5) % 1440;
  if(setMin) *setMin = (int)(set + 0.5) % 1440;
  return(true);
}

bool sunTimesUTC(int *riseMin, int *setMin)
{
  double lat, lon;
  if(!clockAvailable() || !sunLocatorToLatLon(locator, &lat, &lon)) return(false);
  time_t now = time(NULL);
  struct tm tm;
  gmtime_r(&now, &tm);
  return(sunCalc(lat, lon, tm.tm_yday + 1, tm.tm_year + 1900, riseMin, setMin));
}

bool sunIsNight()
{
  int rise, set;
  if(!sunTimesUTC(&rise, &set)) return(false);
  time_t now = time(NULL);
  int nowMin = (now % 86400) / 60;
  if(rise < set) return(nowMin < rise || nowMin >= set);
  return(nowMin >= set && nowMin < rise);   // Day spans midnight UTC
}

int sunMinutesToGreyLine(bool *towardsSunrise)
{
  int rise, set;
  if(!sunTimesUTC(&rise, &set)) return(-1);
  time_t now = time(NULL);
  int nowMin = (now % 86400) / 60;
  int toRise = (rise - nowMin + 1440) % 1440;
  int toSet  = (set - nowMin + 1440) % 1440;
  if(towardsSunrise) *towardsSunrise = toRise < toSet;
  return(min(toRise, toSet));
}

void sunTick()
{
  if(!nightThemeIdx || !sunLocatorValid() || !clockAvailable()) return;
  uint8_t night = nightThemeIdx - 1;
  if(night >= getTotalThemes()) return;

  if(sunIsNight())
  {
    if(themeIdx != night)
    {
      dayThemeIdx = themeIdx;
      themeIdx = night;
      dayBrt = currentBrt;
      currentBrt = nightBrt;
      ledcWrite(PIN_LCD_BL, currentBrt);
      prefsRequestSave(SAVE_SETTINGS);
    }
  }
  else if(themeIdx == night && dayThemeIdx != night)
  {
    themeIdx = dayThemeIdx;
    if(dayBrt) { currentBrt = dayBrt; ledcWrite(PIN_LCD_BL, currentBrt); }
    prefsRequestSave(SAVE_SETTINGS);
  }
}
