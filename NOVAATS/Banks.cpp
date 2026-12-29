#include "Common.h"
#include "Banks.h"
#include "Memories.h"
#include "Storage.h"
#include <LittleFS.h>

uint8_t bankIdx = 0;
char bankNames[BANK_COUNT][12] = { "", "", "" };

const char *bankName(uint8_t idx)
{
  static char text[12];
  if(idx < BANK_COUNT && bankNames[idx][0]) return(bankNames[idx]);
  snprintf(text, sizeof(text), "Bank %u", idx + 1);
  return(text);
}

int getTotalBanks() { return(BANK_COUNT); }

static void bankPath(uint8_t idx, char *path, size_t size)
{
  snprintf(path, size, "/bank%u.bin", idx);
}

static bool bankSave(uint8_t idx)
{
  char path[16];
  bankPath(idx, path, sizeof(path));
  fs::File file = LittleFS.open(path, "w");
  if(!file) return(false);
  for(int i=0 ; i<getTotalMemories() ; i++)
  {
    Memory m = getMemory(i);
    file.write((const uint8_t *)&m, sizeof(m));
  }
  file.close();
  return(true);
}

static void bankLoad(uint8_t idx)
{
  char path[16];
  bankPath(idx, path, sizeof(path));
  fs::File file = LittleFS.open(path, "r");
  for(int i=0 ; i<getTotalMemories() ; i++)
  {
    Memory m = {};
    if(file) file.read((uint8_t *)&m, sizeof(m));
    setMemory(i, m);
  }
  if(file) file.close();
}

bool bankSwitch(uint8_t idx)
{
  if(idx >= BANK_COUNT || idx == bankIdx) return(false);
  if(!bankSave(bankIdx)) return(false);
  bankIdx = idx;
  bankLoad(idx);
  prefsRequestSave(SAVE_SETTINGS | SAVE_MEMORIES, true);
  return(true);
}
