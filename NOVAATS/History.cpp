#include "Common.h"
#include "History.h"
#include "Memories.h"
#include "Menu.h"
#include "Utils.h"
#include <LittleFS.h>

#define HISTORY_PATH "/history.bin"
#define HISTORY_SLOTS 99
#define HISTORY_MAGIC 0x4F52  // "OR"

struct HourStat { uint16_t sum; uint8_t count; };   // Running sum of RSSI, capped sample count

static HourStat (*stats)[24] = nullptr;
static bool dirty = false;
static uint32_t lastSave = 0;

void historyInit()
{
  stats = static_cast<HourStat (*)[24]>(ps_calloc(HISTORY_SLOTS, sizeof(HourStat[24])));
  if(!stats) return;
  fs::File file = LittleFS.open(HISTORY_PATH, "r");
  if(!file) return;
  uint16_t magic = 0;
  if(file.read((uint8_t *)&magic, 2) == 2 && magic == HISTORY_MAGIC)
    file.read((uint8_t *)stats, HISTORY_SLOTS * sizeof(HourStat[24]));
  file.close();
}

void historySave()
{
  if(!stats || !dirty) return;
  fs::File file = LittleFS.open(HISTORY_PATH, "w");
  if(!file) return;
  uint16_t magic = HISTORY_MAGIC;
  file.write((const uint8_t *)&magic, 2);
  file.write((const uint8_t *)stats, HISTORY_SLOTS * sizeof(HourStat[24]));
  file.close();
  dirty = false;
  lastSave = millis();
}

// Slot changes are only tracked once the saved memories have been loaded
static bool tracking = false;
void historyTrack(bool on) { tracking = on; }

void historyClearSlot(int slot)
{
  if(!tracking || !stats || slot < 0 || slot >= HISTORY_SLOTS) return;
  memset(stats[slot], 0, sizeof(stats[slot]));
  dirty = true;
}

static int tunedSlot()
{
  for(int i=0 ; i<getTotalMemories() && i<HISTORY_SLOTS ; i++)
  {
    const Memory mem = getMemory(i);
    if(mem.freq == currentFrequency && mem.mode == currentMode && mem.band == bandIdx) return(i);
  }
  return(-1);
}

void historyTick()
{
  // Only sample while plainly listening: skip when a menu is open on a lit display
  if(!stats || !clockAvailable() || (!sleepOn() && currentCmd != CMD_NONE)) return;
  int slot = tunedSlot();
  if(slot < 0) return;

  time_t now = time(NULL) + getCurrentUTCOffset() * 15 * 60;
  int hour = (now % 86400) / 3600;
  HourStat &s = stats[slot][hour];

  // Exponential-ish: once full, replace the oldest-weighted sample
  if(s.count >= 60) { s.sum = s.sum - s.sum / s.count; s.count--; }
  s.sum += rssi;
  s.count++;
  dirty = true;
  if(millis() - lastSave > 600000) historySave();
}

bool historyBest(int slot, uint8_t *bestHour, uint8_t *avgRssi, uint8_t *nowAvg)
{
  if(!stats || slot < 0 || slot >= HISTORY_SLOTS) return(false);
  int best = -1, bestAvg = -1, samples = 0;
  for(int h=0 ; h<24 ; h++)
  {
    const HourStat &s = stats[slot][h];
    if(s.count < 3) continue;
    samples += s.count;
    int avg = s.sum / s.count;
    if(avg > bestAvg) { bestAvg = avg; best = h; }
  }
  if(best < 0 || samples < 10) return(false);
  if(bestHour) *bestHour = best;
  if(avgRssi) *avgRssi = bestAvg;
  if(nowAvg)
  {
    time_t now = time(NULL) + getCurrentUTCOffset() * 15 * 60;
    const HourStat &s = stats[slot][(now % 86400) / 3600];
    *nowAvg = s.count? s.sum / s.count : 0;
  }
  return(true);
}
