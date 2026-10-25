#include "Common.h"
#include "GreyLine.h"
#include "WorldMap.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Sun.h"
#include <math.h>
#include <time.h>

// Solar declination and the longitude where it is solar noon, from UTC time
static void sunPosition(time_t utc, double *decl, double *noonLon)
{
  struct tm tm;
  gmtime_r(&utc, &tm);
  double gamma = 2 * M_PI / 365.0 * (tm.tm_yday + (tm.tm_hour - 12) / 24.0);
  *decl = 0.006918 - 0.399912 * cos(gamma) + 0.070257 * sin(gamma) - 0.006758 * cos(2 * gamma)
          + 0.000907 * sin(2 * gamma) - 0.002697 * cos(3 * gamma) + 0.00148 * sin(3 * gamma);
  double eqtime = 229.18 * (0.000075 + 0.001868 * cos(gamma) - 0.032077 * sin(gamma)
                  - 0.014615 * cos(2 * gamma) - 0.040849 * sin(2 * gamma));
  double minutes = tm.tm_hour * 60 + tm.tm_min + tm.tm_sec / 60.0 + eqtime;
  *noonLon = 180.0 - minutes / 4.0;   // Longitude where the sun is highest
  while(*noonLon > 180) *noonLon -= 360;
  while(*noonLon < -180) *noonLon += 360;
}

static inline bool landAt(int x, int y)
{
  return(pgm_read_byte(&worldMap[y * (WORLDMAP_W / 8) + (x >> 3)]) & (0x80 >> (x & 7)));
}

static uint16_t dim(uint16_t c, uint8_t shift)
{
  uint16_t r = ((c >> 11) & 0x1F) >> shift, g = ((c >> 5) & 0x3F) >> shift, b = (c & 0x1F) >> shift;
  return((r << 11) | (g << 5) | b);
}

void drawGreyLine()
{
  const int top = 10;
  spr.fillSprite(TH.bg);

  bool haveClock = clockAvailable();
  double decl = 0, noonLon = 0;
  time_t now = time(NULL);
  if(haveClock) sunPosition(now, &decl, &noonLon);

  // Per-column hour angle cosine, per-row latitude sine/cosine
  static float cosHa[WORLDMAP_W];
  float sinDecl = sin(decl), cosDecl = cos(decl);
  for(int x=0 ; x<WORLDMAP_W ; x++)
  {
    double lon = x * 360.0 / WORLDMAP_W - 180.0 + 0.5;
    cosHa[x] = cos((lon - noonLon) * M_PI / 180.0);
  }

  const uint16_t sea = TH.bg, land = TH.scan_grid;
  const uint16_t seaNight = dim(TH.menu_hl_bg, 0), landNight = dim(land, 2);
  const uint16_t grey = TH.freq_hl_sel;

  for(int y=0 ; y<WORLDMAP_ROWS ; y++)
  {
    double lat = (90.0 - (y + 0.5) * 180.0 / WORLDMAP_ROWS) * M_PI / 180.0;
    float a = sin(lat) * sinDecl, b = cos(lat) * cosDecl;
    for(int x=0 ; x<WORLDMAP_W ; x++)
    {
      bool isLand = landAt(x, y);
      float sinAlt = haveClock? a + b * cosHa[x] : 1.0f;
      uint16_t c;
      if(haveClock && fabsf(sinAlt) < 0.06f) c = grey;             // Twilight band: the grey line
      else if(sinAlt < 0) c = isLand? landNight : seaNight;
      else c = isLand? land : sea;
      if(c != TH.bg) spr.drawPixel(x, top + y, c);
    }
  }

  // Your location
  double lat, lon;
  if(sunLocatorToLatLon(locator, &lat, &lon))
  {
    int px = (int)((lon + 180.0) / 360.0 * WORLDMAP_W), py = top + (int)((90.0 - lat) / 180.0 * WORLDMAP_ROWS);
    spr.drawCircle(px, py, 4, TH.text_warn);
    spr.fillCircle(px, py, 1, TH.text_warn);
  }

  // Sub-solar point
  if(haveClock)
  {
    int sx = (int)((noonLon + 180.0) / 360.0 * WORLDMAP_W), sy = top + (int)((90.0 - decl * 180.0 / M_PI) / 180.0 * WORLDMAP_ROWS);
    spr.fillCircle(sx, sy, 3, TH.freq_hl_sel);
  }

  // Captions
  char text[48];
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text);
  spr.drawString("Grey line", 2, 0, FONT_SMALL);
  spr.setTextDatum(TR_DATUM);
  uint8_t h, m;
  if(clockGetHM(&h, &m))
  {
    bool toRise;
    int mins = sunMinutesToGreyLine(&toRise);
    if(mins >= 0) snprintf(text, sizeof(text), "%02u:%02u UTC  %s in %dh%02dm", h, m, toRise? "sunrise" : "sunset", mins / 60, mins % 60);
    else snprintf(text, sizeof(text), "%02u:%02u UTC  set locator for your mark", h, m);
  }
  else strcpy(text, "Clock not set");
  spr.setTextColor(TH.text_muted);
  spr.drawString(text, DISPLAY_WIDTH - 2, 0, FONT_SMALL);
  spr.pushSprite(0, 0);
}
