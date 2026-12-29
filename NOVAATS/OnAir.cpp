#include "Common.h"
#include "OnAir.h"
#include "EIBI.h"
#include "Menu.h"
#include "Themes.h"
#include "Utils.h"
#include "Draw.h"

#define ONAIR_MAX 400

struct OnAirEntry
{
  uint16_t freq;      // kHz
  char name[32];
};

static OnAirEntry *entries = nullptr;
static int count = 0;
static int selected = 0;

int onAirCount() { return(count); }

int onAirCollect()
{
  uint8_t hour, minute;
  count = selected = 0;
  if(currentMode == FM || !eibiAvailable() || !clockGetHM(&hour, &minute)) return(-1);

  if(!entries) entries = static_cast<OnAirEntry *>(ps_malloc(ONAIR_MAX * sizeof(OnAirEntry)));
  if(!entries) return(-1);

  const Band *band = getCurrentBand();
  uint16_t freq = band->minimumFreq / 1000;
  uint16_t maxFreq = band->maximumFreq / 1000;
  size_t offset = (size_t)-1;

  // Walk the schedule upwards from the band's lower edge
  while(count < ONAIR_MAX)
  {
    const StationSchedule *s = eibiNext(freq ? freq - 1 : 0, hour, minute, &offset);
    if(!s || s->freq > maxFreq) break;
    // eibiNext returns the first "on air" entry above freq; keep others at the same frequency
    entries[count].freq = s->freq;
    strncpy(entries[count].name, s->name, sizeof(entries[count].name) - 1);
    entries[count].name[sizeof(entries[count].name) - 1] = 0;
    count++;
    freq = s->freq + 1;
    // Collect the other stations on the same frequency. eibiNext returns a shared
    // buffer, so remember this frequency before calling it again, and search from
    // the entry after the one just taken.
    const uint16_t sameFreq = s->freq;
    while(count < ONAIR_MAX)
    {
      size_t probe = offset + sizeof(StationSchedule);
      const StationSchedule *t = eibiNext(sameFreq - 1, hour, minute, &probe);
      if(!t || t->freq != sameFreq) break;
      offset = probe;
      entries[count].freq = t->freq;
      strncpy(entries[count].name, t->name, sizeof(entries[count].name) - 1);
      entries[count].name[sizeof(entries[count].name) - 1] = 0;
      count++;
    }
  }

  // Start at the entry closest to the current frequency
  uint16_t cur = currentFrequency / 1000;
  for(int i=0 ; i<count ; i++) if(entries[i].freq >= cur) { selected = i; break; }
  return(count);
}

void onAirScroll(int16_t enc)
{
  if(!count) return;
  selected = (selected + enc) % count;
  if(selected < 0) selected += count;
}

bool onAirTune()
{
  if(!count) return(false);
  return(updateFrequency((uint32_t)entries[selected].freq * 1000, false));
}

void drawOnAir()
{
  char text[48];
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString("Now on air", 0, 0, FONT_LARGE);

  uint8_t hour, minute;
  if(clockGetHM(&hour, &minute))
  {
    snprintf(text, sizeof(text), "%s  %02u:%02u UTC", getCurrentBand()->bandName, hour, minute);
    spr.setTextDatum(TR_DATUM);
    spr.drawString(text, DISPLAY_WIDTH - 2, 6, FONT_SMALL);
  }

  if(count <= 0)
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TH.text);
    if(currentMode == FM)
      spr.drawString("Available on AM and shortwave bands", DISPLAY_WIDTH / 2, 80, FONT_SMALL);
    else if(!eibiAvailable())
    {
      spr.drawString("No schedule loaded.", DISPLAY_WIDTH / 2, 72, FONT_SMALL);
      spr.drawString("Settings -> Load EiBi (needs Wi-Fi)", DISPLAY_WIDTH / 2, 90, FONT_SMALL);
    }
    else if(!clockAvailable())
      spr.drawString("Clock not set: Settings -> Date/Time", DISPLAY_WIDTH / 2, 80, FONT_SMALL);
    else
      spr.drawString("Nothing scheduled on this band now", DISPLAY_WIDTH / 2, 80, FONT_SMALL);
    spr.setTextColor(TH.text_muted);
    spr.drawString("Click to close", DISPLAY_WIDTH / 2, 150, FONT_SMALL);
    spr.pushSprite(0, 0);
    return;
  }

  // Seven rows, selection kept in the middle when possible
  const int rows = 7;
  int first = selected - rows / 2;
  if(first > count - rows) first = count - rows;
  if(first < 0) first = 0;

  for(int r=0 ; r<rows && first + r < count ; r++)
  {
    int i = first + r;
    int y = 30 + r * 18;
    if(i == selected)
    {
      spr.fillRoundRect(0, y - 1, DISPLAY_WIDTH, 18, 3, TH.menu_hl_bg);
      spr.setTextColor(TH.menu_hl_text);
    }
    else spr.setTextColor(TH.text);

    snprintf(text, sizeof(text), "%5u", entries[i].freq);
    spr.setTextDatum(TL_DATUM);
    spr.drawString(text, 4, y, FONT_SMALL);
    spr.drawString(entries[i].name, 56, y, FONT_SMALL);
  }

  // Scroll bar
  if(count > rows)
  {
    int h = rows * 18, bar = max(6, h * rows / count);
    int top = 30 + (h - bar) * first / (count - rows);
    spr.fillRoundRect(DISPLAY_WIDTH - 4, top, 3, bar, 1, TH.menu_border);
  }

  snprintf(text, sizeof(text), "%d/%d  Rotate, click to tune", selected + 1, count);
  spr.setTextDatum(BR_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(text, DISPLAY_WIDTH - 8, DISPLAY_HEIGHT - 1, FONT_SMALL);
  spr.pushSprite(0, 0);
}

//
// Station alarms
//
#include "Storage.h"
FollowEntry follows[FOLLOW_MAX];
uint8_t followCount = 0;
bool followAutoTune = false;
static uint8_t followOnAirMask = 0;

int followIsFollowed(uint16_t freq, const char *name)
{
  for(int i=0 ; i<followCount ; i++)
    if(follows[i].freq == freq && !strncmp(follows[i].name, name, sizeof(follows[i].name) - 1)) return(i);
  return(-1);
}

bool followAddSelected()
{
  if(!count || followCount >= FOLLOW_MAX) return(false);
  if(followIsFollowed(entries[selected].freq, entries[selected].name) >= 0) return(false);
  follows[followCount].freq = entries[selected].freq;
  strncpy(follows[followCount].name, entries[selected].name, sizeof(follows[0].name) - 1);
  follows[followCount].name[sizeof(follows[0].name) - 1] = 0;
  followOnAirMask |= 1 << followCount;   // Already on air now: do not alert immediately
  followCount++;
  prefsRequestSave(SAVE_SETTINGS);
  return(true);
}

bool followRemove(int idx)
{
  if(idx < 0 || idx >= followCount) return(false);
  for(int i=idx ; i<followCount-1 ; i++) follows[i] = follows[i+1];
  // Keep each station's "already on air" flag with its entry
  uint8_t low = followOnAirMask & ((1 << idx) - 1);
  followOnAirMask = low | ((followOnAirMask >> (idx + 1)) << idx);
  followCount--;
  prefsRequestSave(SAVE_SETTINGS);
  return(true);
}

bool followTick()
{
  uint8_t hour, minute;
  if(!followCount || !eibiAvailable() || !clockGetHM(&hour, &minute)) return(false);
  bool redraw = false;
  for(int i=0 ; i<followCount ; i++)
  {
    // On air now if the schedule has this station at this frequency at this time
    size_t offset = (size_t)-1;
    const StationSchedule *s = eibiLookup(follows[i].freq, hour, minute, &offset);
    bool onAir = false;
    for(int guard=0 ; s && guard<40 ; guard++)
    {
      if(!strncmp(s->name, follows[i].name, sizeof(follows[i].name) - 1)) { onAir = true; break; }
      s = eibiAtSameFreq(hour, minute, &offset, false);
    }
    bool was = followOnAirMask & (1 << i);
    if(onAir && !was)
    {
      char text[40];
      snprintf(text, sizeof(text), "%u kHz  %s", follows[i].freq, follows[i].name);
      if(followAutoTune && currentMode != FM && currentCmd == CMD_NONE)
      {
        updateFrequency((uint32_t)follows[i].freq * 1000, false);
        clearStationInfo();
        identifyFrequency(currentFrequency);
        statusShow("Now on air, tuned", text, 15000);
      }
      else statusShow("Now on air", text, 30000);
      if(sleepOn()) sleepOn(false);
      redraw = true;
    }
    if(onAir) followOnAirMask |= 1 << i; else followOnAirMask &= ~(1 << i);
  }
  return(redraw);
}

//
// Discover mode
//
static bool discovering = false;
static uint32_t discoverSince = 0;
#define DISCOVER_DWELL 10000

bool discoverActive() { return(discovering); }
int discoverIndex() { return(selected); }

bool discoverStart()
{
  if(onAirCollect() <= 0) { discovering = false; return(false); }
  selected = 0;
  discovering = true;
  discoverSince = millis();
  onAirTune();
  clearStationInfo();
  identifyFrequency(currentFrequency);
  return(true);
}

void discoverStop() { discovering = false; }

void discoverNext(int16_t dir)
{
  if(!discovering || !count) return;
  onAirScroll(dir);
  onAirTune();
  clearStationInfo();
  identifyFrequency(currentFrequency);
  discoverSince = millis();
}

bool discoverTick()
{
  if(!discovering) return(false);
  if(millis() - discoverSince < DISCOVER_DWELL) return(false);
  discoverNext(1);
  return(true);
}
