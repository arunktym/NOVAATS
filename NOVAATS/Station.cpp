#include "Common.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Memories.h"
#include "EIBI.h"
#include <time.h>
#include "Remote.h"

// CB frequency range in Hz
#define MIN_CB_FREQUENCY 26060000
#define MAX_CB_FREQUENCY 27995000

//
// Named frequencies in Hz, sorted by increasing frequency!
// Includes Australian Bureau of Meteorology HF voice (VMC Charleville,
// VMW Wiluna), their WeFax outlets, and the WWV/WWVH time signals.
//
static const NamedFreq namedFrequencies[] =
{
  {  1840000, "FT8"       }, {  2056000, "VMW Wx"    }, {  2201000, "VMC Wx"    }, {  2500000, "WWV/WWVH"  },
  {  2628000, "VMC Fax"   }, {  3573000, "FT8"       }, {  4149000, "VMW Wx"    }, {  4426000, "VMC Wx"    },
  {  5000000, "WWV/WWVH"  }, {  5100000, "VMC Fax"   }, {  5357000, "FT8"       }, {  5755000, "VMW Fax"   },
  {  6230000, "VMW Wx"    }, {  6507000, "VMC Wx"    }, {  7074000, "FT8"       }, {  7165000, "SSTV"      },
  {  7171000, "SSTV"      }, {  7535000, "VMW Fax"   }, {  8113000, "VMW Wx"    }, {  8176000, "VMC Wx"    },
  { 10000000, "WWV/WWVH"  }, { 10136000, "FT8"       }, { 10555000, "VMW Fax"   }, { 11030000, "VMC Fax"   },
  { 12362000, "VMW Wx"    }, { 12365000, "VMC Wx"    }, { 13920000, "VMC Fax"   }, { 14074000, "FT8"       },
  { 14230000, "SSTV"      }, { 15000000, "WWV/WWVH"  }, { 15615000, "VMW Fax"   }, { 16528000, "VMW Wx"    },
  { 16546000, "VMC Wx"    }, { 18060000, "VMW Fax"   }, { 18100000, "FT8"       }, { 20469000, "VMC Fax"   },
  { 21074000, "FT8"       }, { 24915000, "FT8"       }, { 27700000, "SSTV"      }, { 28074000, "FT8"       },
  { 28680000, "SSTV"      },
};

//
// CB channel mappings
//
static const char *cbChannelNumber[] =
{
  "1",  "2",  "3",  "41",
  "4",  "5",  "6",  "7",  "42",
  "8",  "9",  "10", "11", "43",
  "12", "13", "14", "15", "44",
  "16", "17", "18", "19", "45",
  "20", "21", "22", "23",
  "24", "25", "26", "27",
  "28", "29", "30", "31",
  "32", "33", "34", "35",
  "36", "37", "38", "39",
  "40",
};

//
// RDS program types
//
const char *rdsProgramTypes[32] =
{
  0, "News", "Current Affairs", "Information",
  "Sport", "Education", "Drama", "Culture",
  "Science", "Varied", "Pop Music", "Rock Music",
  "Easy Listening", "Light Classical", "Serious Classical", "Other Music",
  "Weather", "Finance", "Children's Program", "Social Affairs",
  "Religion", "Phone-In", "Travel", "Leisure",
  "Jazz Music", "Country Music", "National Music", "Oldies Music",
  "Folk Music", "Documentary", "TEST", "! ALERT !"
};

const char *rbdsProgramTypes[32] =
{
  0, "News", "Information", "Sports",
  "Talk", "Rock", "Classic Rock", "Adult Hits",
  "Soft Rock", "Top 40", "Country", "Oldies",
  "Soft Music", "Nostalgia", "Jazz", "Classical",
  "R & B", "Soft R & B", "Foreign Language", "Religious Music",
  "Religious Talk", "Personality", "Public", "College",
  "Spanish Talk", "Spanish Music", "Hip Hop", 0,
  0, "Weather", "TEST", "! ALERT !"
};

static char bufStationName[50]  = "";
static char bufRadioText[100]   = "";
static char bufProgramInfo[100] = "";
static uint16_t piCode = 0x0000;

const char *getStationName()
{
  if(switchThemeEditor())
    return("*STATION*");

  const char *station = currentMode!=FM || (getRDSMode() & RDS_PS)? bufStationName : "";
  // Live FM identification takes precedence over a saved name.
  if(currentMode==FM && station[strspn(station, " ")]) return(station);

  static char memoryName[10];
  if(findMemoryName(currentFrequency, currentMode, bandIdx, memoryIdx, memoryName))
    return(memoryName);

  return(station);
}

const char *getRadioText()
{
  return(getRDSMode() & RDS_RT? bufRadioText : "");
}

const char *getProgramInfo()
{
  return(getRDSMode() & RDS_RT? bufProgramInfo : "");
}

uint16_t getRdsPiCode()
{
  return(getRDSMode() & RDS_PI? piCode : 0x0000);
}

void clearStationInfo()
{
  rdsAfReset();
  bufStationName[0] = '\0';
  bufProgramInfo[0] = '\0';
  bufRadioText[0]   = '\0'; // Multiline!
  bufRadioText[1]   = '\0';
  piCode = 0x0000;
}

static bool showStationName(const char *stationName, bool isLong = false)
{
  if(stationName && strcmp((isLong && bufStationName[0] == 0xFF) ? bufStationName + 1 : bufStationName, stationName))
  {
    // If the name is explicitly marked as long, add 0xFF in front of it
    // This is done to display the EiBi names differently
    if(isLong)
    {
      bufStationName[0] = 0xFF;
      strcpy(bufStationName + 1, stationName);
    }
    else
      strcpy(bufStationName, stationName);
    return(true);
  }

  return(false);
}

static bool showRadioText(const char *radioText, uint8_t width = 32)
{
  bool changed = false;
  int i, j, out = 0;
  char c;

  // Must have text
  if(!radioText) return(false);

  // Skip leading whitespace
  for(i=0 ; (i<64) && radioText[i] && (radioText[i]<=' ') ; i++);

  // Terminate at 0x0D, split into lines by 0x0A
  for(j=0 ; (i<64) && radioText[i] && (radioText[i]!=0x0D) ; i++)
  {
    if((radioText[i]==0x0A) || ((radioText[i]==' ') && (j>=width)))
    {
      c = '\0';
      j = 0;
    }
    else
    {
      c = radioText[i];
      j++;
    }

    changed |= c!=bufRadioText[out];
    bufRadioText[out++] = c;
  }

  // Skip trailing whitespace
  while((out>0) && (bufRadioText[out-1]<=' ')) out--;

  // Check the end of the buffer for changes
  changed |= bufRadioText[out] || bufRadioText[out+1];

  // Terminate multitline text with two zeros
  bufRadioText[out++] = '\0';
  bufRadioText[out] = '\0';

  // Done
  return(changed);
}

static bool showProgramInfo(const char *programInfo)
{
  if(programInfo && strcmp(bufProgramInfo, programInfo))
  {
    strcpy(bufProgramInfo, programInfo);
    return(true);
  }

  return(false);
}

static bool showRdsProgramType(uint8_t pgmType, bool useRBDS = false)
{
  // Use US-based RBDS system if requested
  const char *text =
    useRBDS?
      (pgmType<ITEM_COUNT(rbdsProgramTypes)? rbdsProgramTypes[pgmType] : 0)
    : (pgmType<ITEM_COUNT(rdsProgramTypes)? rdsProgramTypes[pgmType] : 0);

  // Filter out invalid or non-existant RDS program types
  return(showProgramInfo(text? text:""));
}

static bool showRdsPiCode(uint16_t rdsPiCode)
{
  if(rdsPiCode!=piCode)
  {
    piCode = rdsPiCode;
    return(true);
  }

  return(false);
}

static bool showRdsTime()
{
  // If NTP time is available or the clock is already set, do not use RDS time
  if(ntpIsAvailable() || clockAvailable()) return(false);

  uint32_t epoch;
  return(rx.getRdsUTCEpoch(&epoch) && clockSetEpoch(epoch));
}

//
// RDS alternative frequencies (group 0A) for the station being received
//
#define AF_MAX 24
static uint8_t afList[AF_MAX];
static uint8_t afCount = 0;
static uint16_t afPi = 0;
static uint32_t afWeakSince = 0;
static uint32_t afLastTry = 0;
bool rdsAfFollow = false;

void rdsAfReset()
{
  afCount = 0;
  afPi = 0;
  afWeakSince = 0;
}

static void rdsAfCollect()
{
  uint8_t a, b;
  if(!rx.getRdsAlternativeFrequencies(&a, &b)) return;
  uint16_t pi = rx.getRdsPI();
  if(pi != afPi) { afCount = 0; afPi = pi; }
  uint8_t codes[2] = { a, b };
  for(int i=0 ; i<2 ; i++)
  {
    uint8_t code = codes[i];
    if(code < 1 || code > 204) continue;                 // Fillers and "number of AFs" markers
    uint32_t freq = 87500000UL + (uint32_t)(code - 1) * 100000UL;
    if(freq == currentFrequency) continue;
    bool known = false;
    for(int k=0 ; k<afCount ; k++) if(afList[k] == code) { known = true; break; }
    if(!known && afCount < AF_MAX) afList[afCount++] = code;
  }
}

// Try the alternative frequencies when the current one has been weak for a while.
// Returns true if the frequency changed.
bool rdsAfTick()
{
  if(!rdsAfFollow || currentMode != FM || !afCount || !afPi) return(false);
  uint32_t now = millis();

  if(rssi >= 12) { afWeakSince = 0; return(false); }
  if(!afWeakSince) { afWeakSince = now; return(false); }
  if(now - afWeakSince < 6000 || now - afLastTry < 20000) return(false);
  afLastTry = now;

  uint32_t home = currentFrequency;
  uint8_t homeRssi = rssi;
  uint16_t pi = afPi;
  uint32_t bestFreq = 0;
  uint8_t bestRssi = homeRssi + 6;   // Only move for a clear improvement

  muteOn(MUTE_TEMP, true);
  for(int i=0 ; i<afCount ; i++)
  {
    uint32_t freq = 87500000UL + (uint32_t)(afList[i] - 1) * 100000UL;
    if(!isFreqInBand(getCurrentBand(), freq)) continue;
    rx.setFrequency(freqFromHz(freq, FM));
    delay(120);
    rx.getCurrentReceivedSignalQuality();
    uint8_t r = rx.getCurrentRSSI();
    if(r <= bestRssi) continue;
    // Confirm it is the same station: wait briefly for a PI code
    uint16_t seenPi = 0;
    for(int w=0 ; w<8 && !seenPi ; w++)
    {
      delay(60);
      rx.getRdsStatus();
      if(rx.getNumRdsFifoUsed()) seenPi = rx.getRdsPI();
    }
    if(seenPi == pi) { bestRssi = r; bestFreq = freq; }
  }

  if(bestFreq && updateFrequency(bestFreq, false))
  {
    afWeakSince = 0;
    char text[32];
    snprintf(text, sizeof(text), "AF -> %.1f MHz", bestFreq / 1000000.0);
    statusShow("Weak signal", text, 3000);
  }
  else
  {
    bestFreq = 0;
    rx.setFrequencyConfirmed(freqFromHz(home, FM));
  }
  muteOn(MUTE_TEMP, false);
  return(bestFreq != 0);
}

bool checkRds()
{
  static constexpr uint8_t RDS_MAX_GROUPS_PER_CHECK = 25;
  bool needRedraw = false;
  uint8_t mode = getRDSMode();

  if(mode==RDS_OFF) return(false);

  // Drain at most one FIFO capacity per loop iteration so the UI can run.
  for(uint8_t i=0 ; i<RDS_MAX_GROUPS_PER_CHECK ; i++)
  {
    rx.getRdsStatus();
    uint8_t count = rx.getNumRdsFifoUsed();
    // Empty responses may retain event flags and stale A/B blocks.
    if(!count) break;

    rdsAfCollect();
    remotePublishRds(rx.getRdsRawGroup());

    needRedraw |= (mode & RDS_PS) && showStationName(rx.getRdsStationName());
    needRedraw |= (mode & RDS_RT) && showRadioText(rx.getRdsVersionCode()? rx.getRdsText2B() : rx.getRdsText2A());
    needRedraw |= (mode & RDS_PI) && showRdsPiCode(rx.getRdsPI());
    needRedraw |= (mode & RDS_CT) && showRdsTime();
    needRedraw |= (mode & RDS_PT) && showRdsProgramType(rx.getRdsProgramTypeX(), !!(mode & RDS_RBDS));

    // The reported count includes the group returned by this read (AN332).
    if(count==1) break;
  }

  // Return TRUE if any RDS information changes
  return(needRedraw);
}

static const char *findCBChannelByFreq(uint32_t freq)
{
  const int column_step = 450000; // In Hz
  const int row_step    = 10000;
  const int max_columns = 8;   // A-H
  const int max_rows    = 45;
  static char buf[50];

  if(freq<MIN_CB_FREQUENCY || freq>MAX_CB_FREQUENCY) return(0);

  int offset = freq - MIN_CB_FREQUENCY;
  char type  = 'R';
  if((offset%row_step) == 5000)
  {
    type = 'E';
    offset -= 5000;
  }

  int column_index = offset / column_step;
  int remainder    = offset % column_step;
  if((column_index>=max_columns) || (remainder%row_step)) return(0);

  int row_number = remainder / row_step;
  if((row_number>=max_rows) || (row_number<0)) return(0);

  sprintf(buf, "%c%s%c", 'A' + column_index, cbChannelNumber[row_number], type);
  return(buf);
}

static const char *findNameByFreq(uint32_t freq, const NamedFreq *db, uint16_t dbSize)
{
  int r, l;

  for(l=0, r=dbSize-1 ; l <= r ; )
  {
    int m = (l + r) >> 1;
    if(db[m].freq < freq)      l = m + 1;
    else if(db[m].freq > freq) r = m - 1;
    else return(db[m].name);
  }

  return(0);
}

static const char *findScheduleByFreq(uint16_t freq, bool periodic)
{
  uint8_t hour, minute;

  if(currentMode==FM) return(0);

  // Must have valid time
  if(!clockGetHM(&hour, &minute)) return(0);

  static uint16_t last_freq = 0;
  static uint8_t last_minute = 255;
  static size_t first_offset = (size_t)-1;
  static size_t last_offset = (size_t)-1;
  const StationSchedule *entry = NULL;

  // Try EIBI lookup at the next offset and same freq
  if(periodic && freq == last_freq && last_offset != (size_t)-1)
  {
    entry = eibiAtSameFreq(hour, minute, &last_offset, false);

    // Try EIBI lookup at the first offset and same freq
    if(!entry)
    {
      last_offset = first_offset;
      entry = eibiAtSameFreq(hour, minute, &last_offset, true);
    }
  }

  // Try new EIBI lookup if not found or once per minute
  if(!periodic || (!entry && last_offset != (size_t)-1) || last_minute != minute)
  {
    last_freq = freq;
    last_minute = minute;
    last_offset = (size_t)-1;
    entry = eibiLookup(freq, hour, minute, &last_offset);
    first_offset = last_offset = entry ? last_offset : (size_t)-1;
  }

  // Return just the station name
  return(entry? entry->name : 0);
}

//
// International Beacon Project: 18 beacons share five frequencies, each
// transmitting for 10 seconds in a fixed order every three minutes.
//
static const char *const ibpBeacons[18] =
{
  "4U1UN NY", "VE8AT Can", "W6WX Cal", "KH6RS Haw", "ZL6B NZ", "VK6RBP WA",
  "JA2IGY Jp", "RR9O Rus", "VR2B HK", "4S7B SriL", "ZS6DN SA", "5Z4B Ken",
  "4X6TU Isr", "OH2B Fin", "CS3B Mad", "LU4AA Arg", "OA4B Peru", "YV5B Ven",
};
static const uint32_t ibpFrequencies[5] = { 14100000, 18110000, 21150000, 24930000, 28200000 };

static const char *findIbpBeacon(uint32_t freq)
{
  static char buf[32];
  for(int band=0 ; band<5 ; band++)
    if(ibpFrequencies[band] == freq)
    {
      if(!clockAvailable()) return("IBP beacons");
      int slot = (time(NULL) % 180) / 10;
      int beacon = (slot - band + 18) % 18;
      snprintf(buf, sizeof(buf), "IBP: %s", ibpBeacons[beacon]);
      return(buf);
    }
  return(0);
}

bool identifyFrequency(uint32_t freq, bool periodic)
{
  const char *name;
  static uint32_t last_freq = 0;
  static bool name_found = false;

  // RDS has priority on FM
  if(currentMode==FM) return(false);

  // Beacon names change every 10 seconds, so check them on every call
  name = findIbpBeacon(freq);
  if(name)
  {
    last_freq = freq;
    name_found = true;
    return(showStationName(name));
  }

  // Do not try to look up static names more than once for the same freq
  if(periodic && last_freq==freq && name_found) return(false);
  last_freq = freq;
  name_found = false;

  // For non-periodic calls the name will be found earlier
  if(!periodic)
  {
    // Try list of named frequencies first
    name = findNameByFreq(freq, namedFrequencies, ITEM_COUNT(namedFrequencies));
    if(name)
    {
      name_found = true;
      return(showStationName(name));
    }

    // Try CB channel names
    name = findCBChannelByFreq(freq);
    if(name)
    {
      name_found = true;
      return(showStationName(name));
    }
  }

  // EIBI schedules use whole kHz.
  name = findScheduleByFreq(freq / 1000, periodic);
  return(showStationName(name? name : "", true));
}
