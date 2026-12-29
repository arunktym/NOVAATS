#include "Common.h"
#include "Screens.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Draw.h"
#include "Region.h"
#include "Sun.h"
#include "Weather.h"

static const char *const weekdayNames[] = { "", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };
static const char *const monthNames[]   = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

//
// NOVAATS wordmark: a ring with a tuning dot, followed by the name
//
static void drawNovaatsMark(int x, int y, int r, uint16_t ring, uint16_t dot, uint16_t text)
{
  spr.drawCircle(x, y, r, ring);
  spr.drawCircle(x, y, r - 1, ring);
  spr.fillCircle(x + r * 0.62, y - r * 0.62, r / 4 + 1, dot);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(text);
  spr.drawString("NOVAATS", x + r + 10, y + 1, FONT_LARGE);
}

void drawNovaatsSplash()
{
  spr.fillSprite(TFT_BLACK);

  // Wordmark
  drawNovaatsMark((DISPLAY_WIDTH - 10 - spr.textWidth("NOVAATS", FONT_LARGE)) / 2, 70, 22, 0x4FDF, 0xFD20, TFT_WHITE);

  // Tagline and version
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(0xBDF7);
  spr.drawString("pocket receiver firmware", DISPLAY_WIDTH / 2, 112, FONT_SMALL);
  spr.setTextColor(0x7BEF);
  spr.drawString(getVersion(true), DISPLAY_WIDTH / 2, 150, FONT_SMALL);

  spr.pushSprite(0, 0);
}

//
// Clock screen
//
void drawClockScreen(bool force)
{
  static int lastMinute = -1;
  uint8_t hour = 0, minute = 0;
  bool haveClock = clockGetHM(&hour, &minute);
  int thisMinute = haveClock? hour * 60 + minute : -2;

  if(!force && thisMinute == lastMinute) return;
  lastMinute = thisMinute;

  spr.fillSprite(TH.bg);

  // Small branding and battery in the corners
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString("NOVAATS", 6, 4, FONT_SMALL);
  drawBattery(BATT_OFFSET_X, BATT_OFFSET_Y);

  if(!haveClock)
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TH.text);
    spr.drawString("--:--", DISPLAY_WIDTH / 2, 70, FONT_DIGITS);
    spr.setTextColor(TH.text_muted);
    spr.drawString("Clock not set", DISPLAY_WIDTH / 2, 118, FONT_SMALL);
    spr.drawString("Settings -> Date/Time, or enable RDS CT / Wi-Fi", DISPLAY_WIDTH / 2, 138, FONT_SMALL);
    spr.pushSprite(0, 0);
    return;
  }

  // Local time in large digits
  const char *local = clockGet();
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.freq_text);
  spr.drawString(local? local : "--:--", DISPLAY_WIDTH / 2, 64, FONT_DIGITS);

  // Zone name next to the time
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(getCurrentUTCOffsetName(), DISPLAY_WIDTH / 2 + 78, 50, FONT_SMALL);

  // Date
  uint16_t year; uint8_t month, day, weekday;
  char text[48];
  if(clockGetDate(&year, &month, &day, &weekday) && month <= 12 && weekday <= 7)
  {
    snprintf(text, sizeof(text), "%s %d %s %u", weekdayNames[weekday], day, monthNames[month], year);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TH.text);
    spr.drawString(text, DISPLAY_WIDTH / 2, 108, FONT_LARGE);
  }

  // UTC, sun times and what is playing
  int rise, set;
  if(sunTimesUTC(&rise, &set))
  {
    int off = getCurrentUTCOffset() * 15;
    rise = (rise + off + 1440) % 1440; set = (set + off + 1440) % 1440;
    snprintf(text, sizeof(text), "UTC %02u:%02u   Sunrise %02d:%02d   Sunset %02d:%02d", hour, minute, rise / 60, rise % 60, set / 60, set % 60);
  }
  else
    snprintf(text, sizeof(text), "UTC %02u:%02u", hour, minute);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(text, DISPLAY_WIDTH / 2, 136, FONT_SMALL);

  // Weather and the tuned station share the last line, taking turns each minute
  char wx[48];
  if(!(minute & 1) && weatherLine(wx, sizeof(wx)))
  {
    spr.setTextColor(TH.text);
    spr.drawString(wx, DISPLAY_WIDTH / 2, 156, FONT_SMALL);
    spr.setTextColor(TH.text_muted);
    spr.pushSprite(0, 0);
    return;
  }

  const char *station = getStationName();
  if(*station == 0xFF) station++;
  if(currentMode == FM)
    snprintf(text, sizeof(text), "%s %.2f MHz %s", bands[bandIdx].bandName, currentFrequency / 1000000.0, station);
  else
    snprintf(text, sizeof(text), "%s %lu kHz %s %s", bands[bandIdx].bandName, (unsigned long)(currentFrequency / 1000), bandModeDesc[currentMode], station);
  spr.drawString(text, DISPLAY_WIDTH / 2, 156, FONT_SMALL);

  spr.pushSprite(0, 0);
}

//
// Quick tour
//
uint8_t tourPage = 0;

static const char *const tourText[TOUR_PAGES][6] =
{
  {
    "Welcome to NOVAATS",
    "Rotate the knob to tune.",
    "Click it once to open the Menu.",
    "Press and hold for 2 seconds",
    "to turn the display off and on.",
    "",
  },
  {
    "Menus",
    "In a menu, rotate to move and",
    "click to choose. Menus close by",
    "themselves after a few seconds.",
    "Press (0.5 s) in tuning mode for",
    "a quick volume control.",
  },
  {
    "Finding stations",
    "Menu -> Seek jumps to the next",
    "station. Menu -> Auto Store",
    "fills your memories with every",
    "station on the band. Settings ->",
    "Stations loads your city's list.",
  },
  {
    "Make it yours",
    "Settings -> Menu Style: Simple",
    "hides the expert options.",
    "Settings -> Theme changes the",
    "colours. Repeat this tour any",
    "time from Settings -> Quick Tour.",
  },
};

void drawTour()
{
  if(tourPage >= TOUR_PAGES) tourPage = TOUR_PAGES - 1;
  const char *const *page = tourText[tourPage];

  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString("Quick Tour", 0, 0, FONT_LARGE);
  spr.setTextColor(TH.text);
  spr.drawString(page[0], 2, 30, FONT_LARGE);

  for(int i=1 ; i<6 ; i++)
    spr.drawString(page[i], 2, 62 + 16 * (i - 1), FONT_SMALL);

  // Page dots and hint
  for(int i=0 ; i<TOUR_PAGES ; i++)
    spr.fillCircle(DISPLAY_WIDTH - 60 + i * 14, 12, 4, i==tourPage? TH.freq_hl : TH.scale_line);

  spr.setTextDatum(BR_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(tourPage + 1 < TOUR_PAGES? "Click for next page" : "Click to finish", DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, FONT_SMALL);

  spr.pushSprite(0, 0);
}
