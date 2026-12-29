#include "Common.h"
#include "DxLog.h"
#include "Menu.h"
#include "Utils.h"
#include <LittleFS.h>

#define DXLOG_MAX_BYTES (256 * 1024)
static const char dxLogHeader[] = "utc,frequency,unit,mode,band,rssi_dbuv,snr_db,station\n";

static void dxLogCsvField(fs::File &file, const char *text)
{
  // Quote the field and double any quotes inside it
  file.write('"');
  for( ; *text ; text++)
  {
    if(*text == '"') file.write('"');
    if((uint8_t)*text >= ' ') file.write(*text);
  }
  file.write('"');
}

// Counting reads the whole file, so remember the result
static int cachedCount = -1;

bool dxLogAdd()
{
  bool fresh = !LittleFS.exists(DXLOG_PATH);
  fs::File file = LittleFS.open(DXLOG_PATH, fresh? "w" : "a");
  if(!file) return(false);
  if(!fresh && file.size() > DXLOG_MAX_BYTES) { file.close(); return(false); }
  if(fresh) file.print(dxLogHeader);

  // Timestamp
  char text[64];
  time_t now = time(NULL);
  struct tm tm;
  gmtime_r(&now, &tm);
  if(clockAvailable())
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M", &tm);
  else
    snprintf(text, sizeof(text), "unknown (+%lus)", (unsigned long)(millis() / 1000));
  file.print(text);

  // Frequency with unit
  if(currentMode == FM) snprintf(text, sizeof(text), ",%.2f,MHz", currentFrequency / 1000000.0);
  else snprintf(text, sizeof(text), ",%.3f,kHz", currentFrequency / 1000.0);
  file.print(text);

  snprintf(text, sizeof(text), ",%s,%s,%u,%u,", bandModeDesc[currentMode], bands[bandIdx].bandName, rssi, snr);
  file.print(text);

  const char *station = getStationName();
  if(*station == 0xFF) station++;
  dxLogCsvField(file, station);
  file.print("\n");
  file.close();
  cachedCount = -1;
  return(true);
}

int dxLogCount()
{
  if(cachedCount >= 0) return(cachedCount);
  fs::File file = LittleFS.open(DXLOG_PATH, "r");
  if(!file) return(0);
  int lines = 0;
  while(file.available()) if(file.read() == '\n') lines++;
  file.close();
  cachedCount = lines > 0? lines - 1 : 0;
  return(cachedCount);
}

void dxLogClear()
{
  LittleFS.remove(DXLOG_PATH);
  cachedCount = 0;
}
