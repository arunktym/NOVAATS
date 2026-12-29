#include "math.h"
#include "Common.h"
#include "Themes.h"
#include "Utils.h"
#include "Draw.h"
#include "EIBI.h"
#include "Ota.h"
#include "BleMode.h"
#include "Menu.h"
#include "Memories.h"
#include "Patches.h"
#include "Storage.h"
#include "Region.h"
#include "Presets.h"
#include "AutoStore.h"
#include "Screens.h"
#include "DxLog.h"
#include "OnAir.h"
#include "Banks.h"
#include "Monitor.h"
#include "Sun.h"
#include "Propagation.h"
#include "GreyLine.h"
#include "History.h"
#include "Weather.h"

#include <time.h>

static void setBandwidth();
static inline int wrap_range(int v, int enc, int vMin, int vMax);
static inline int clamp_range(int v, int enc, int vMin, int vMax);
bool tuneToMemory(const Memory *memory);

//
// Bands Menu
//
// TO CONFIGURE YOUR OWN BAND PLAN:
// Add new bands by inserting new lines in the table below. Remove
// bands by deleting lines. Change bands by editing lines below.
//
// NOTE:
// You have to RESET PREFERENCES after adding or removing lines in this
// table. Turn your receiver on with the encoder push button pressed
// at first time to RESET the preferences.
//

int bandIdx = 0;

// All band frequencies are in Hz.
// Band limits are expanded to align with the nearest tuning scale mark
// Do not forget to update the bands table in the manual.md
Band bands[] =
{
  // FM and MW limits are set by the selected region (see Region.cpp)
  {"FM",   FM_BAND_TYPE, FM,  64000000, 108000000, 103900000, 2, 0, 0, 0},
  // All band. LW, MW and SW (from 150kHz to 30MHz)
  {"ALL",  SW_BAND_TYPE, AM,    150000,  30000000,  15000000, 1, 4, 0, 0},
  {"11M",  SW_BAND_TYPE, AM,  25600000,  26100000,  25850000, 1, 4, 0, 0},
  {"13M",  SW_BAND_TYPE, AM,  21500000,  21900000,  21650000, 1, 4, 0, 0},
  {"15M",  SW_BAND_TYPE, AM,  18900000,  19100000,  18950000, 1, 4, 0, 0},
  {"16M",  SW_BAND_TYPE, AM,  17400000,  18100000,  17650000, 1, 4, 0, 0},
  {"19M",  SW_BAND_TYPE, AM,  15100000,  15900000,  15450000, 1, 4, 0, 0},
  {"22M",  SW_BAND_TYPE, AM,  13500000,  13900000,  13650000, 1, 4, 0, 0},
  {"25M",  SW_BAND_TYPE, AM,  11000000,  13000000,  11850000, 1, 4, 0, 0},
  {"31M",  SW_BAND_TYPE, AM,   9000000,  11000000,   9650000, 1, 4, 0, 0},
  {"41M",  SW_BAND_TYPE, AM,   7000000,   9000000,   7300000, 1, 4, 0, 0},
  {"49M",  SW_BAND_TYPE, AM,   5000000,   7000000,   6000000, 1, 4, 0, 0},
  {"60M",  SW_BAND_TYPE, AM,   4000000,   5100000,   4950000, 1, 4, 0, 0},
  {"75M",  SW_BAND_TYPE, AM,   3500000,   4000000,   3950000, 1, 4, 0, 0},
  {"90M",  SW_BAND_TYPE, AM,   3000000,   3500000,   3300000, 1, 4, 0, 0},
//  {"25M",  SW_BAND_TYPE, AM,  11600000,  12100000,  11850000, 1, 4, 0},
//  {"31M",  SW_BAND_TYPE, AM,   9400000,   9900000,   9650000, 1, 4, 0},
//  {"41M",  SW_BAND_TYPE, AM,   7200000,   7500000,   7300000, 1, 4, 0},
//  {"49M",  SW_BAND_TYPE, AM,   5900000,   6200000,   6000000, 1, 4, 0},
//  {"60M",  SW_BAND_TYPE, AM,   4700000,   5100000,   4950000, 1, 4, 0},
//  {"75M",  SW_BAND_TYPE, AM,   3900000,   4000000,   3950000, 1, 4, 0},
//  {"90M",  SW_BAND_TYPE, AM,   3200000,   3400000,   3300000, 1, 4, 0},
  {"MW3",  MW_BAND_TYPE, AM,   1700000,   3500000,   2500000, 1, 4, 0, 0},
  {"MW",   MW_BAND_TYPE, AM,    495000,   1701000,    783000, 2, 4, 0, 0},
  {"MW1",  MW_BAND_TYPE, AM,    150000,   1800000,    810000, 3, 4, 0, 0},
  {"160M", MW_BAND_TYPE, LSB,   1800000,   2000000,   1900000, 5, 4, 0, 0},
  {"80M",  SW_BAND_TYPE, LSB,   3500000,   4000000,   3800000, 5, 4, 0, 0},
  {"40M",  SW_BAND_TYPE, LSB,   7000000,   7300000,   7150000, 5, 4, 0, 0},
  {"30M",  SW_BAND_TYPE, LSB,  10000000,  10200000,  10125000, 5, 4, 0, 0},
  {"20M",  SW_BAND_TYPE, USB,  14000000,  14400000,  14100000, 5, 4, 0, 0},
  {"17M",  SW_BAND_TYPE, USB,  18000000,  18200000,  18115000, 5, 4, 0, 0},
  {"15M",  SW_BAND_TYPE, USB,  21000000,  21500000,  21225000, 5, 4, 0, 0},
  {"12M",  SW_BAND_TYPE, USB,  24800000,  25000000,  24940000, 5, 4, 0, 0},
  {"10M",  SW_BAND_TYPE, USB,  28000000,  29700000,  28500000, 5, 4, 0, 0},
  // https://www.hfunderground.com/wiki/CB
  // Also see MIN_CB_FREQUENCY and MAX_CB_FREQUENCY
  {"CB",   SW_BAND_TYPE, AM,  25000000,  28000000,  27135000, 0, 4, 0, 0},
};

int getTotalBands() { return(ITEM_COUNT(bands)); }
Band *getCurrentBand() { return(&bands[bandIdx]); }

//
// Main Menu
//

#define MENU_MODE         0
#define MENU_BAND         1
#define MENU_VOLUME       2
#define MENU_VFO          3
#define MENU_STEP         4
#define MENU_SEEK         5
#define MENU_SCAN         6
#define MENU_AUTOSTORE    7
#define MENU_ETM          8
#define MENU_MONITOR      9
#define MENU_ONAIR       10
#define MENU_DISCOVER    11
#define MENU_PROPAGATION 12
#define MENU_GREYLINE    13
#define MENU_LOGIT       14
#define MENU_MEMORY      15
#define MENU_FAVS        16
#define MENU_SOUND       17
#define MENU_SQUELCH     18
#define MENU_BW          19
#define MENU_AGC_ATT     20
#define MENU_AVC         21
#define MENU_SOFTMUTE    22
#define MENU_SETTINGS    23

int8_t menuIdx = MENU_VOLUME;

static const char *menu[] =
{
  "Mode",
  "Band",
  "Volume",
  "VFO A/B",
  "Step",
  "Seek",
  "Scan",
  "Auto Store",
  "ETM",
  "Monitor",
  "On Air",
  "Discover",
  "HF Cond.",
  "Grey Line",
  "Log It",
  "Memory",
  "Favorites",
  "Sound",
  "Squelch",
  "Bandwidth",
  "AGC/ATTN",
  "AVC",
  "SoftMute",
  "Settings",
};

//
// Settings Menu
//

#define MENU_REGION         0
#define MENU_PRESETS        1
#define MENU_BANK           2
#define MENU_MENUSTYLE      3
#define MENU_BRIGHTNESS     4
#define MENU_DATETIME       5
#define MENU_UTCOFFSET      6
#define MENU_CLOCK          7
#define MENU_ALARM          8
#define MENU_SLEEP          9
#define MENU_SLEEPMODE     10
#define MENU_OFFTIMER      11
#define MENU_THEME         12
#define MENU_NIGHTTHEME    13
#define MENU_NIGHTBRT      14
#define MENU_UI            15
#define MENU_INVERT        16
#define MENU_ZOOM          17
#define MENU_SCROLL        18
#define MENU_TUNEACCEL     19
#define MENU_SEEKSENS      20
#define MENU_BATTERY       21
#define MENU_LOWBATT       22
#define MENU_RDS           23
#define MENU_RDSAF         24
#define MENU_FM_STEREO     25
#define MENU_FM_REGION     26
#define MENU_CALIBRATION   27
#define MENU_DSP_PATCHES   28
#define MENU_LOADEIBI      29
#define MENU_FOLLOWMODE    30
#define MENU_FOLLOWS       31
#define MENU_WEATHER       32
#define MENU_UPDATEFW      33
#define MENU_USBMODE       34
#define MENU_TCPMODE       35
#define MENU_BLEMODE       36
#define MENU_WIFIMODE      37
#define MENU_TOUR          38
#define MENU_ABOUT         39


static uint8_t updateFwIdx = 0;
static const char *const updateFwActions[] = {"Check", "Update"};

int8_t settingsIdx = MENU_REGION;

static const char *settings[] =
{
  "Region",
  "Stations",
  "Mem Bank",
  "Menu Style",
  "Brightness",
  "Date/Time",
  "UTC Offset",
  "Clock",
  "Alarm",
  "Sleep Timer",
  "Sleep Mode",
  "Off Timer",
  "Theme",
  "Night Theme",
  "Night Brt",
  "UI Layout",
  "Invert",
  "Zoom Menu",
  "Scroll Dir.",
  "Tune Accel",
  "Seek Sens.",
  "Battery",
  "Low Batt Off",
  "RDS",
  "RDS AF",
  "FM Stereo",
  "FM Region",
  "Calibration",
  "DSP Patches",
  "Load EiBi",
  "Follow Mode",
  "Following",
  "Weather",
  "Update FW",
  "USB Port",
  "TCP Port",
  "Bluetooth",
  "Wi-Fi",
  "Quick Tour",
  "About",
};

//
// FM Region Menu
//
const FMRegion fmRegions[] = {
  // 50uS de-emphasis
  { 0x1, "EU/JP/AU" },
  // 75uS de-emphasis
  { 0x2, "US" },
};

int getTotalFMRegions() { return(ITEM_COUNT(fmRegions)); }

//
// Mode Menu
//

const char *bandModeDesc[] = { "FM", "LSB", "USB", "AM" };

int getTotalModes() { return(ITEM_COUNT(bandModeDesc)); }

//
// FM Stereo Menu
//

uint8_t fmStereoIdx = FM_STEREO_AUTO;
const char *const fmStereoDesc[] = { "Auto", "Mono" };

int getTotalFMStereoModes() { return(ITEM_COUNT(fmStereoDesc)); }

bool audioClamp = true;

uint8_t dspPatchesIdx = DSP_PATCHES_DEFAULT;

//
// Memory Menu
//

uint8_t memoryIdx = 0;
Memory newMemory;

// Region and station preset menus
static uint8_t regionMenuIdx = 0;
static uint8_t presetMenuIdx = 0;

//
// RDS Menu
//

uint8_t rdsModeIdx = 0;
const RDSMode rdsMode[] =
{
  { RDS_PS, "PS"},
  { RDS_PS | RDS_CT, "PS+CT" },
  { RDS_PS | RDS_PI, "PS+PI" },
  { RDS_PS | RDS_PI | RDS_CT, "PS+PI+CT" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT, "ALL-CT (EU)" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_RBDS, "ALL-CT (US)" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_CT, "ALL (EU)" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_CT | RDS_RBDS, "ALL (US)" },
  { RDS_OFF, "OFF"},
};

uint8_t getRDSMode() { return(rdsMode[rdsModeIdx].mode); }
int getTotalRDSModes() { return(ITEM_COUNT(rdsMode)); }

//
// Sleep Mode Menu
//

uint8_t sleepModeIdx = SLEEP_LOCKED;
const char *const sleepModeDesc[] =
{ "Locked", "Unlocked", "CPU Sleep", "Clock" };

//
// Clock display, menu style and other NOVAATS options
//

uint8_t clockModeIdx = CLOCK_LOCAL;
const char *const clockModeDesc[] = { "Local", "UTC", "Local+UTC" };
int getTotalClockModes() { return(ITEM_COUNT(clockModeDesc)); }

bool simpleMenu = false;      // Hide expert menu items
bool tuneAccel = true;        // Speed up tuning when the knob is turned fast
bool displayInvert = false;   // Invert display colours
bool battPercent = false;     // Show battery charge as a percentage

// Items hidden in the Simple menu style
static bool menuItemVisible(int idx)
{
  if(!simpleMenu) return(true);
  switch(idx)
  {
    case MENU_VFO: case MENU_SQUELCH: case MENU_BW: case MENU_AGC_ATT:
    case MENU_AVC: case MENU_SOFTMUTE:
      return(false);
  }
  return(true);
}

static bool settingsItemVisible(int idx)
{
  if(!simpleMenu) return(true);
  switch(idx)
  {
    case MENU_CALIBRATION: case MENU_DSP_PATCHES: case MENU_USBMODE: case MENU_TCPMODE:
    case MENU_SCROLL: case MENU_FM_STEREO: case MENU_TUNEACCEL: case MENU_INVERT:
    case MENU_NIGHTBRT: case MENU_LOWBATT: case MENU_RDSAF: case MENU_FOLLOWMODE:
      return(false);
  }
  return(true);
}

//
// Sound profiles: bundle bandwidth, AVC, soft mute and FM stereo into presets
//
uint8_t soundIdx = 0;
const char *const soundDesc[] = { "Normal", "Music", "Voice", "DX", "Night" };
int getTotalSoundProfiles() { return(ITEM_COUNT(soundDesc)); }

struct SoundProfile
{
  int8_t fmBw;    // index into fmBandwidths
  uint8_t stereo; // FM_STEREO_*
  int8_t amBw;    // index into amBandwidths
  int8_t amAvc;   // 12..90
  int8_t amSm;    // 0..32
  int8_t ssbBw;   // index into ssbBandwidths
  int8_t ssbAvc;
  int8_t ssbSm;
};

static const SoundProfile soundProfiles[] =
{
  //  fmBw stereo          amBw avc sm  ssbBw avc sm
  {   0, FM_STEREO_AUTO,    3,  48,  4,   3,  48,  4 },  // Normal: factory defaults
  {   0, FM_STEREO_AUTO,    6,  48,  0,   5,  48,  0 },  // Music: widest filters, no soft mute
  {   2, FM_STEREO_MONO,    4,  40,  8,   3,  40,  8 },  // Voice: mid-width, tamer AVC, mono FM
  {   4, FM_STEREO_MONO,    1,  90,  0,   2,  90,  0 },  // DX: narrow filters, maximum gain
  {   3, FM_STEREO_MONO,    2,  30,  16,  3,  30,  16 }, // Night: narrow, gentle, quiet
};

void applySoundProfile(bool save)
{
  const SoundProfile &p = soundProfiles[soundIdx];

  switch(currentMode)
  {
    case FM:
      bands[bandIdx].bandwidthIdx = p.fmBw;
      fmStereoIdx = p.stereo;
      applyFmStereo();
      break;
    case AM:
      bands[bandIdx].bandwidthIdx = p.amBw;
      AmAvcIdx = p.amAvc;
      AmSoftMuteIdx = p.amSm;
      break;
    default:
      bands[bandIdx].bandwidthIdx = p.ssbBw;
      SsbAvcIdx = p.ssbAvc;
      SsbSoftMuteIdx = p.ssbSm;
      break;
  }

  setBandwidth();
  doAvc(0);
  doSoftMute(0);
  if(save) prefsRequestSave(SAVE_SETTINGS | SAVE_CUR_BAND);
}

//
// Seek sensitivity: RSSI/SNR thresholds used by the hardware seek
//
uint8_t seekSensIdx = 1;
const char *const seekSensDesc[] = { "Low", "Normal", "High" };
int getTotalSeekSens() { return(ITEM_COUNT(seekSensDesc)); }

void applySeekThresholds()
{
  // {FM RSSI, FM SNR, AM RSSI, AM SNR}: Low stops only on strong stations, High on almost anything
  static const uint8_t thresholds[3][4] = { { 14, 5, 22, 7 }, { 5, 2, 10, 3 }, { 2, 1, 5, 1 } };
  const uint8_t *t = thresholds[seekSensIdx > 2? 1 : seekSensIdx];
  if(currentMode == FM)
  {
    rx.setSeekFmRssiThreshold(t[0]);
    rx.setSeekFmSNRThreshold(t[1]);
  }
  else
  {
    rx.setSeekAmRssiThreshold(t[2]);
    rx.setSeekAmSNRThreshold(t[3]);
  }
}

static void doSeekSens(int16_t enc)
{
  seekSensIdx = wrap_range(seekSensIdx, enc, 0, LAST_ITEM(seekSensDesc));
  applySeekThresholds();
  prefsRequestSave(SAVE_SETTINGS);
}

static uint8_t bankMenuIdx = 0;
static void doBank(int16_t enc)
{
  bankMenuIdx = wrap_range(bankMenuIdx, enc, 0, BANK_COUNT - 1);
}

static void clickBank(bool shortPress)
{
  char text[24];
  if(bankMenuIdx != bankIdx)
  {
    if(bankSwitch(bankMenuIdx))
    {
      sprintf(text, "Bank %u loaded", bankIdx + 1);
      statusShow("Memories", text);
    }
    else statusShow("Memories", "Bank switch failed");
  }
  currentCmd = CMD_NONE;
}

static void doEtm(int16_t enc)
{
  etmStep(enc);
  prefsRequestSave(SAVE_CUR_BAND);
}

static void clickEtmScan()
{
  char text[32];
  if(isSSB()) { statusShow("ETM", "FM and AM only"); return; }
  statusShow("ETM scan", "Click to stop", 0);
  drawScreen();
  int n = etmScan();
  if(n)
  {
    sprintf(text, "%d stations, rotate to step", n);
    statusShow("ETM", text, 3000);
    currentCmd = CMD_ETM;
  }
  else statusShow("ETM", "No stations found", 3000);
}

//
// Alarm: wake the display and audio at a local time of day
//
uint16_t alarmMinutes = 7 * 60;
bool alarmOn = false;
uint8_t alarmSlot = 0;
uint16_t nightBrt = 40;
uint16_t dayBrt = 0;
static uint8_t alarmField = 0;       // 0 = hour, 1 = minute, 2 = on/off, 3 = memory
static int alarmLastMinute = -1;

static void doAlarm(int16_t enc)
{
  int h = alarmMinutes / 60, mi = alarmMinutes % 60;
  switch(alarmField)
  {
    case 0: h = wrap_range(h, enc, 0, 23); break;
    case 1: mi = wrap_range(mi, enc, 0, 59); break;
    case 2: if(enc) alarmOn = !alarmOn; break;
    default: alarmSlot = wrap_range(alarmSlot, enc, 0, getTotalMemories()); break;
  }
  alarmMinutes = h * 60 + mi;
}

static void clickAlarm(bool shortPress)
{
  if(!shortPress) { alarmField = (alarmField + 1) % 4; return; }
  prefsRequestSave(SAVE_SETTINGS);
  statusShow("Alarm", alarmOn? "Set" : "Off");
  currentCmd = CMD_NONE;
}

// Called once a minute from the main loop
void alarmTick()
{
  if(!alarmOn || !clockAvailable()) return;
  time_t now = time(NULL) + getCurrentUTCOffset() * 15 * 60;
  int minute = (now % 86400) / 60;
  if(minute == alarmLastMinute) return;
  alarmLastMinute = minute;
  if(minute != alarmMinutes) return;

  if(sleepOn()) sleepOn(false);
  if(alarmSlot)
  {
    Memory mem = getMemory(alarmSlot - 1);
    if(mem.freq) tuneToMemory(&mem);
  }
  if(muteOn(MUTE_MAIN)) muteOn(MUTE_MAIN, false);
  if(volume < 25) { volume = 25; rx.setVolume(volume); }
  statusShow("Alarm", "Good morning!", 60000);
}

static void doNightBrt(int16_t enc)
{
  nightBrt = clamp_range(nightBrt, enc * 5, 10, 255);
  prefsRequestSave(SAVE_SETTINGS);
}

static void doRdsAf(int16_t enc)
{
  rdsAfFollow = !rdsAfFollow;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doLowBatt(int16_t enc)
{
  lowBattShutdown = !lowBattShutdown;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doNightTheme(int16_t enc)
{
  nightThemeIdx = wrap_range(nightThemeIdx, enc, 0, getTotalThemes());
  prefsRequestSave(SAVE_SETTINGS);
}

//
// Shortwave helpers: propagation, grey line, discover, following
//
static void clickPropagation(bool shortPress)
{
  if(shortPress || !propagation.valid)
  {
    if(getWiFiStatus() >= 2)
    {
      statusShow("HF conditions", "Fetching NOAA data...", 0);
      drawScreen();
      bool ok = propagationFetch();
      statusShow(nullptr);
      if(!ok) statusShow("HF conditions", "Fetch failed", 3000);
    }
    if(shortPress) return;
  }
  currentCmd = CMD_NONE;
}

static void clickDiscover()
{
  if(currentMode == FM) { statusShow("Discover", "AM and shortwave bands only"); return; }
  if(!eibiAvailable()) { statusShow("Discover", "Load the EiBi schedule first"); return; }
  if(!clockAvailable()) { statusShow("Discover", "Clock not set"); return; }
  if(discoverStart()) currentCmd = CMD_DISCOVER;
  else statusShow("Discover", "Nothing on air on this band now");
}

static void doDiscover(int16_t enc)
{
  discoverNext(enc > 0? 1 : -1);
}

static void clickDiscoverStop(bool shortPress)
{
  discoverStop();
  statusShow("Discover", "Staying here", 2000);
  currentCmd = CMD_NONE;
}

static uint8_t followMenuIdx = 0;
static void doFollowMode(int16_t enc)
{
  followAutoTune = !followAutoTune;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doFollows(int16_t enc)
{
  if(followCount) followMenuIdx = wrap_range(followMenuIdx, enc, 0, followCount - 1);
}

static void clickFollows(bool shortPress)
{
  if(shortPress && followCount)
  {
    followRemove(followMenuIdx);
    statusShow("Following", "Removed");
    if(followMenuIdx >= followCount) followMenuIdx = 0;
    return;
  }
  currentCmd = CMD_NONE;
}

static void doWeather(int16_t enc)
{
  weatherOn = !weatherOn;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doSound(int16_t enc)
{
  soundIdx = wrap_range(soundIdx, enc, 0, LAST_ITEM(soundDesc));
  applySoundProfile();
}

// In the Simple style only broadcast bands are offered
static bool bandVisible(int idx)
{
  if(!simpleMenu) return(true);
  const char *n = bands[idx].bandName;
  return(!strcmp(n, "FM") || !strcmp(n, "MW") || !strcmp(n, "ALL") ||
         (bands[idx].bandType == SW_BAND_TYPE && bands[idx].bandMode == AM && strcmp(n, "CB")));
}

// Favourites: one bit per memory slot
uint8_t favMask[13] = {};
bool favIsSet(int slot) { return(slot >= 0 && slot < 99 && (favMask[slot >> 3] & (1 << (slot & 7)))); }
void favSet(int slot, bool on)
{
  if(slot < 0 || slot >= 99) return;
  if(on) favMask[slot >> 3] |= 1 << (slot & 7); else favMask[slot >> 3] &= ~(1 << (slot & 7));
}

static int favCount()
{
  int n = 0;
  for(int i=0 ; i<getTotalMemories() ; i++) if(favIsSet(i) && getMemory(i).freq) n++;
  return(n);
}

static int favSlot(int n)   // n-th favourite -> memory slot
{
  for(int i=0 ; i<getTotalMemories() ; i++) if(favIsSet(i) && getMemory(i).freq && !n--) return(i);
  return(-1);
}

// Memory slot matching the current tuning, or -1
static int currentMemorySlot()
{
  for(int i=0 ; i<getTotalMemories() ; i++)
  {
    const Memory mem = getMemory(i);
    if(mem.freq == currentFrequency && mem.mode == currentMode && mem.band == bandIdx) return(i);
  }
  return(-1);
}

static int favMenuIdx = 0;

// Entry 0 is "+ Add current" when the tuned memory is not a favourite yet
static bool favHasAdd() { int s = currentMemorySlot(); return(s >= 0 && !favIsSet(s)); }
static int favMenuCount() { return(favCount() + (favHasAdd()? 1 : 0)); }

static void doFavs(int16_t enc)
{
  int count = favMenuCount();
  if(!count) return;
  favMenuIdx = wrap_range(favMenuIdx, enc, 0, count - 1);
  int n = favMenuIdx - (favHasAdd()? 1 : 0);
  if(n >= 0)
  {
    Memory mem = getMemory(favSlot(n));
    tuneToMemory(&mem);
  }
}

static void clickFavs(bool shortPress)
{
  bool add = favHasAdd();
  int n = favMenuIdx - (add? 1 : 0);
  if(add && favMenuIdx == 0)
  {
    favSet(currentMemorySlot(), true);
    prefsRequestSave(SAVE_SETTINGS);
    statusShow("Favorites", "Added");
    favMenuIdx = 0;
    return;
  }
  if(shortPress && n >= 0)
  {
    favSet(favSlot(n), false);
    prefsRequestSave(SAVE_SETTINGS);
    statusShow("Favorites", "Removed");
    if(favMenuIdx >= favMenuCount()) favMenuIdx = 0;
    return;
  }
  currentCmd = CMD_NONE;
}

// Move idx by steps through the visible items of a list, wrapping around
static int menuNeighbor(int idx, int steps, int count, bool (*visible)(int))
{
  int dir = steps<0? -1 : 1;
  for(steps = abs(steps) ; steps>0 ; steps--)
    do idx = (idx + dir + count) % count; while(!visible(idx));
  return(idx);
}

// Draw a scrolling list with the current item highlighted in the middle
static void drawVisibleList(const char *const *items, int count, int current, bool (*visible)(int), int x, int y, int sx)
{
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = i? menuNeighbor(current, i, count, visible) : current;
    if(i==0) {
      drawZoomedMenu(items[idx]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(items[idx], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }

  // Scroll position indicator on the right edge
  int total = 0, pos = 0;
  for(int i=0 ; i<count ; i++) if(visible(i)) { if(i<current) pos++; total++; }
  if(total>5)
  {
    int h = 80, bar = max(6, h / total);
    int top = 26 + y + (h - bar) * pos / (total - 1);
    spr.fillRoundRect(72+x+sx, top, 3, bar, 1, TH.menu_border);
  }
}

int getTotalSleepModes() { return(ITEM_COUNT(sleepModeDesc)); }

//
// UTC Offset Menu
// https://en.wikipedia.org/wiki/List_of_UTC_offsets
// https://www.timeanddate.com/time/time-zones-interesting.html
//
uint8_t utcOffsetIdx = 15; // UTC+0 until a region is chosen
const UTCOffset utcOffsets[] =
{
  { -12 * 4, "UTC-12" },
  { -11 * 4, "UTC-11" },
  { -10 * 4, "UTC-10" },
  { -9 * 4 - 2, "UTC-9:30" },
  { -9 * 4, "UTC-9" },
  { -8 * 4, "UTC-8" },
  { -7 * 4, "UTC-7" },
  { -6 * 4, "UTC-6" },
  { -5 * 4, "UTC-5" },
  { -4 * 4, "UTC-4" },
  { -3 * 4 - 2, "UTC-3:30" },
  { -3 * 4, "UTC-3" },
  { -2 * 4 - 2, "UTC-2:30" },
  { -2 * 4, "UTC-2" },
  { -1 * 4, "UTC-1" },
  {  0 * 4, "UTC+0" },
  {  1 * 4, "UTC+1" },
  {  2 * 4, "UTC+2" },
  {  3 * 4, "UTC+3" },
  {  3 * 4 + 2, "UTC+3:30" },
  {  4 * 4, "UTC+4" },
  {  4 * 4 + 2, "UTC+4:30" },
  {  5 * 4, "UTC+5" },
  {  5 * 4 + 2, "UTC+5:30" },
  {  5 * 4 + 3, "UTC+5:45" },
  {  6 * 4, "UTC+6" },
  {  6 * 4 + 2, "UTC+6:30" },
  {  7 * 4, "UTC+7" },
  {  8 * 4, "UTC+8" },
  {  8 * 4 + 3, "UTC+8:45" },
  {  9 * 4, "UTC+9" },
  {  9 * 4 + 2, "UTC+9:30" },
  { 10 * 4, "UTC+10" },
  { 10 * 4 + 2, "UTC+10:30" },
  { 11 * 4, "UTC+11" },
  { 12 * 4, "UTC+12" },
  { 12 * 4 + 3, "UTC+12:45" },
  { 13 * 4, "UTC+13" },
  { 13 * 4 + 3, "UTC+13:45" },
  { 14 * 4, "UTC+14" },
  // Zones with automatic daylight saving (rules in Region.h)
  { 10 * 4,     "AEST/AEDT", DST_AU },
  {  9 * 4 + 2, "ACST/ACDT", DST_AU },
  { 12 * 4,     "NZST/NZDT", DST_NZ },
  {  0 * 4,     "GMT/BST",   DST_EU },
  {  1 * 4,     "CET/CEST",  DST_EU },
  {  2 * 4,     "EET/EEST",  DST_EU },
  { -5 * 4,     "ET/EDT",    DST_US },
  { -6 * 4,     "CT/CDT",    DST_US },
  { -7 * 4,     "MT/MDT",    DST_US },
  { -8 * 4,     "PT/PDT",    DST_US },
};

int8_t getCurrentUTCOffset()
{
  const UTCOffset &zone = utcOffsets[utcOffsetIdx];
  if(zone.dst && clockAvailable() && dstActive(zone.dst, time(NULL), zone.offset))
    return(zone.offset + 4);
  return(zone.offset);
}

// Zone name for display: the part of "AEST/AEDT" that applies right now
const char *getCurrentUTCOffsetName()
{
  static char name[12];
  const char *desc = utcOffsets[utcOffsetIdx].desc;
  const char *slash = strchr(desc, '/');
  if(!slash) return(desc);
  if(currentUTCOffsetIsDST()) return(slash + 1);
  size_t n = min((size_t)(slash - desc), sizeof(name) - 1);
  memcpy(name, desc, n);
  name[n] = 0;
  return(name);
}

bool currentUTCOffsetIsDST()
{
  const UTCOffset &zone = utcOffsets[utcOffsetIdx];
  return(zone.dst && clockAvailable() && dstActive(zone.dst, time(NULL), zone.offset));
}
int getTotalUTCOffsets() { return(ITEM_COUNT(utcOffsets)); }

//
// Date/Time Menu
//
enum DateTimeField
{
  DATETIME_YEAR,
  DATETIME_MONTH,
  DATETIME_DAY,
  DATETIME_HOUR,
  DATETIME_MINUTE,
  DATETIME_SECOND,
  DATETIME_FIELD_COUNT,
};

static const uint16_t dateTimeMaxYear = 2105;
static uint8_t dateTimeField;
static uint16_t dateTimeYear;
static uint8_t dateTimeMonth;
static uint8_t dateTimeDay;
static uint8_t dateTimeHour;
static uint8_t dateTimeMinute;
static uint8_t dateTimeSecond;

//
// UI Layout Menu
//
uint8_t uiLayoutIdx = 0;
const char *const uiLayoutDesc[] =
{ "Default", "S-Meter" };

int getTotalUILayouts() { return(ITEM_COUNT(uiLayoutDesc)); }

//
// USB Port Mode Menu
//

uint8_t usbModeIdx = USB_OFF;
const char *const usbModeDesc[] =
{ "Off", "Ad hoc" };

int getTotalUSBModes() { return(ITEM_COUNT(usbModeDesc)); }

//
// TCP Port Mode Menu
//

uint8_t tcpModeIdx = TCP_OFF;
const char *const tcpModeDesc[] =
{ "Off", "Ad hoc" };

int getTotalTCPModes() { return(ITEM_COUNT(tcpModeDesc)); }

//
// Bluetooth Mode Menu
//

uint8_t bleModeIdx = BLE_OFF;
static uint8_t bleModeMenuIdx = BLE_OFF;
const char *const bleModeDesc[] =
{ "Off", "Ad hoc", "HID", "Unpair All" };

int getTotalBluetoothModes() { return(ITEM_COUNT(bleModeDesc)); }

//
// WiFi Mode Menu
//

uint8_t wifiModeIdx = NET_OFF;
const char *const wifiModeDesc[] =
{ "Off", "AP Only", "AP+Connect", "Connect", "Sync Only" };

int getTotalWiFiModes() { return(ITEM_COUNT(wifiModeDesc)); }

//
// Step Menu
//

// FM (Hz)
static const Step fmSteps[] =
{
  {   10000, "10k",   1 },
  {   50000, "50k",   5 },
  {  100000, "100k", 10 },
  {  200000, "200k", 20 },
  { 1000000, "1M",   10 },
};

// SSB (Hz)
static const Step ssbSteps[] =
{
  {    10, "10",  1  },
  {    25, "25",  1  },
  {    50, "50",  1  },
  {   100, "100", 1  },
  {   500, "500", 1  },
  {  1000, "1k",  1  },
  {  5000, "5k",  5  },
  {  9000, "9k",  9  },
  { 10000, "10k", 10 },
};

// AM (Hz)
static const Step amSteps[] =
{
  {    1000, "1k",    1 },
  {    5000, "5k",    5 },
  {    9000, "9k",    9 },
  {   10000, "10k",  10 },
  {   50000, "50k",  10 },
  {  100000, "100k", 10 },
  { 1000000, "1M",   10 },
};

static const Step *steps[4] = { fmSteps, ssbSteps, ssbSteps, amSteps };
static const uint8_t defaultStepIdx[4] = { 2, 5, 5, 1 };

static int getLastStep(int mode)
{
  switch(mode)
  {
    case FM:  return(LAST_ITEM(fmSteps));
    case LSB: return(LAST_ITEM(ssbSteps));
    case USB: return(LAST_ITEM(ssbSteps));
    case AM:  return(LAST_ITEM(amSteps));
  }

  return(0);
}

const Step *getCurrentStep()
{
  uint8_t idx = bands[bandIdx].currentStepIdx > getLastStep(currentMode) ? defaultStepIdx[currentMode] : bands[bandIdx].currentStepIdx;
  return(&steps[currentMode][idx]);
}

static uint8_t freqInputPos = 0;

static uint8_t getDefaultFreqInputPos(int step)
{
  return (uint8_t)(log10(step) * 2);
}

void resetFreqInputPos()
{
  freqInputPos = getDefaultFreqInputPos(getCurrentStep()->step);
}

uint8_t getFreqInputPos()
{
  // FM highlighting starts at 10 kHz; AM/SSB highlighting starts at 1 Hz.
  return freqInputPos - (currentMode == FM ? 8 : 0);
}

int getFreqInputStep()
{
  return (freqInputPos % 2 ? 5 : 1) * pow(10, freqInputPos / 2);
}

static uint8_t getMinFreqInputPos()
{
  return getDefaultFreqInputPos(steps[currentMode][0].step);
}

static uint8_t getMaxFreqInputPos()
{
  return (uint8_t)log10(getCurrentBand()->maximumFreq) * 2 - (currentMode == FM ? 2 : 0);
}

//
// Bandwidth Menu
//

static const Bandwidth fmBandwidths[] =
{
  { 0, "Auto" }, // Automatic - default
  { 1, "110k" }, // Force wide (110 kHz) channel filter.
  { 2, "84k"  },
  { 3, "60k"  },
  { 4, "40k"  }
};

static const Bandwidth ssbBandwidths[] =
{
  { 4, "0.5k" },
  { 5, "1.0k" },
  { 0, "1.2k" },
  { 1, "2.2k" },
  { 2, "3.0k" },
  { 3, "4.0k" }
};

static const Bandwidth amBandwidths[] =
{
  { 4, "1.0k" },
  { 5, "1.8k" },
  { 3, "2.0k" },
  { 6, "2.5k" },
  { 2, "3.0k" },
  { 1, "4.0k" },
  { 0, "6.0k" }
};

static const Bandwidth *bandwidths[4] =
{
  fmBandwidths, ssbBandwidths, ssbBandwidths, amBandwidths
};

static const uint8_t defaultBwIdx[4] = { 0, 4, 4, 4 };

static int getLastBandwidth(int mode)
{
  switch(mode)
  {
    case FM:  return(LAST_ITEM(fmBandwidths));
    case LSB: return(LAST_ITEM(ssbBandwidths));
    case USB: return(LAST_ITEM(ssbBandwidths));
    case AM:  return(LAST_ITEM(amBandwidths));
  }

  return(0);
}

static int8_t getCurrentBandwidthIdx()
{
  int8_t idx = bands[bandIdx].bandwidthIdx;
  return(idx<0 || idx>getLastBandwidth(currentMode)? defaultBwIdx[currentMode] : idx);
}

const Bandwidth *getCurrentBandwidth()
{
  return(&bandwidths[currentMode][getCurrentBandwidthIdx()]);
}

static void setBandwidth()
{
  uint8_t idx = getCurrentBandwidth()->idx;

  switch(currentMode)
  {
    case FM:
      rx.setFmBandwidth(idx);
      break;
    case AM:
      rx.setBandwidth(idx, 1);
      break;
    case LSB:
    case USB:
      // Set Audio
      rx.setSSBAudioBandwidth(idx);
      // If audio bandwidth selected is about 2 kHz or below, it is
      // recommended to set Sideband Cutoff Filter to 0.
      rx.setSSBSidebandCutoffFilter(idx==0 || idx==4 || idx==5? 0 : 1);
      break;
  }
}

// Seek mode. Pass true to toggle, false to return the current one
uint8_t seekMode(bool toggle)
{
  static uint8_t mode = SEEK_DEFAULT;

  mode = toggle ? (mode == SEEK_DEFAULT ? SEEK_SCHEDULE : SEEK_DEFAULT) : mode;

  // Use normal seek on FM or if there is no schedule loaded
  if(currentMode == FM || !eibiAvailable() || !clockAvailable())
    return(SEEK_DEFAULT);

  return(mode);
}

//
// Utility functions to change menu values
//

static inline int min(int x, int y) { return(x<y? x:y); }

static inline int wrap_range(int v, int enc, int vMin, int vMax)
{
  v += enc;
  v  = v>vMax? vMin + (v - vMax - 1) % (vMax - vMin + 1) : v<vMin? vMax - (vMin - v - 1) % (vMax - vMin + 1) : v;
  return(v);
}

static inline int clamp_range(int v, int enc, int vMin, int vMax)
{
  v += enc;
  v  = v>vMax? vMax : v<vMin? vMin : v;
  return(v);
}

static uint8_t dateTimeDaysInMonth(uint16_t year, uint8_t month)
{
  struct tm fields = {};
  fields.tm_year = year - 1900;
  fields.tm_mon = month;
  fields.tm_mday = 0;
  mktime(&fields);
  return(fields.tm_mday);
}

static void dateTimeInit()
{
  dateTimeField = DATETIME_YEAR;
  dateTimeYear = dateTimeMonth = dateTimeDay = 0;
  dateTimeHour = dateTimeMinute = dateTimeSecond = 0;

  if(!clockAvailable()) return;

  time_t now = time(NULL);
  struct tm fields;
  gmtime_r(&now, &fields);
  dateTimeHour = fields.tm_hour;
  dateTimeMinute = fields.tm_min;
  dateTimeSecond = fields.tm_sec;

  // A time-only RDS update does not provide a usable date.
  if(!clockGetDate(NULL, NULL, NULL, NULL)) return;

  dateTimeYear = min(fields.tm_year + 1900, dateTimeMaxYear);
  dateTimeMonth = fields.tm_mon + 1;
  dateTimeDay = fields.tm_mday;
}

static void doDateTime(int16_t enc)
{
  bool dateMissing = dateTimeYear < CLOCK_MIN_YEAR || !dateTimeMonth || !dateTimeDay;
  if(dateMissing)
  {
    dateTimeYear = CLOCK_MIN_YEAR;
    dateTimeMonth = 1;
    dateTimeDay = 1;
    // The first step toward a higher value selects the minimum date value.
    if(dateTimeField <= DATETIME_DAY && enc > 0) enc--;
  }

  switch(dateTimeField)
  {
    case DATETIME_YEAR:   dateTimeYear   = clamp_range(dateTimeYear,   enc, CLOCK_MIN_YEAR, dateTimeMaxYear);break;
    case DATETIME_MONTH:  dateTimeMonth  = wrap_range(dateTimeMonth,  enc, 1, 12);break;
    case DATETIME_DAY:    dateTimeDay    = wrap_range(dateTimeDay,    enc, 1, dateTimeDaysInMonth(dateTimeYear, dateTimeMonth));break;
    case DATETIME_HOUR:   dateTimeHour   = wrap_range(dateTimeHour,   enc, 0, 23);break;
    case DATETIME_MINUTE: dateTimeMinute = wrap_range(dateTimeMinute, enc, 0, 59);break;
    case DATETIME_SECOND: dateTimeSecond = wrap_range(dateTimeSecond, enc, 0, 59);break;
  }

  // Keep the day valid when the month or year changes.
  if(dateTimeField <= DATETIME_MONTH)
    dateTimeDay = min(dateTimeDay, dateTimeDaysInMonth(dateTimeYear, dateTimeMonth));
}

static void clickDateTime(bool shortPress)
{
  if(!shortPress)
  {
    dateTimeField = (dateTimeField + 1) % DATETIME_FIELD_COUNT;
    return;
  }

  uint32_t epoch;
  if(clockUTCDateTimeToEpoch(dateTimeYear, dateTimeMonth, dateTimeDay,
                            dateTimeHour, dateTimeMinute, dateTimeSecond, &epoch))
    clockSetEpoch(epoch);

  currentCmd = CMD_NONE;
}

//
// Encoder input handlers
//

void doSelectDigit(int16_t enc)
{
  freqInputPos = clamp_range(freqInputPos, -enc, getMinFreqInputPos(), getMaxFreqInputPos());
}

void doVolume(int16_t enc)
{
  volume = clamp_range(volume, enc, 0, 63);
  rx.setVolume(volume);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void clickVolume(bool shortPress)
{
  if(shortPress) muteOn(MUTE_MAIN, !muteOn(MUTE_MAIN)); else currentCmd = CMD_NONE;
}

static void clickSquelch(bool shortPress)
{
  if(shortPress)
  {
    if(currentSquelch[currentMode] & 0x7f)
      currentSquelch[currentMode] &= 0x80;
    else
      currentSquelch[currentMode] ^= 0x80;
    prefsRequestSave(SAVE_SETTINGS);
  }
  else
  {
    currentCmd = CMD_NONE;
  }
}

static void clickSeek(bool shortPress)
{
  if(shortPress) seekMode(true); else currentCmd = CMD_NONE;
}

static void clickScan(bool shortPress)
{
  if(shortPress)
  {
    // Clear stale parameters
    clearStationInfo();
    rssi = snr = 0;
    drawScreen();
    drawMessage("Scanning...");
    scanRun(currentFrequency, currentMode == FM ? 100000 : 10000);
  }
  else currentCmd = CMD_NONE;
}

static void doRegion(int16_t enc)
{
  regionMenuIdx = wrap_range(regionMenuIdx, enc, 0, getTotalRegions() - 1);
}

static void clickRegion(bool shortPress)
{
  regionApply(regionMenuIdx, true);
  statusShow("Region set to", regions[regionIdx].name);

  // First boot: continue to the station presets when the region has any
  if(regionSetupPending && presetVisibleCount())
  {
    presetMenuIdx = 0;
    currentCmd = CMD_PRESETS;
    statusShow("Load city stations?", "Click to confirm", 0);
  }
  else if(regionSetupPending) startTour();
  else currentCmd = CMD_NONE;
}

// During the first-boot setup the list starts with a "Skip" entry
static int presetMenuCount() { return(presetVisibleCount() + (regionSetupPending? 1 : 0)); }

static const char *presetMenuName(int n)
{
  if(regionSetupPending)
  {
    if(!n) return("Skip");
    n--;
  }
  return(presetCities[presetVisibleIndex(n)].name);
}

static void doPresets(int16_t enc)
{
  int count = presetMenuCount();
  if(count) presetMenuIdx = wrap_range(presetMenuIdx, enc, 0, count - 1);
}

static void clickPresets(bool shortPress)
{
  char text[32];
  int n = presetMenuIdx;

  bool setup = regionSetupPending;
  if(setup && !n--)
  {
    statusShow(nullptr);
    startTour();
    return;
  }

  if(presetVisibleCount())
  {
    int city = presetVisibleIndex(n);
    int count = presetLoad(city);
    sprintf(text, "%d stations saved", count);
    statusShow(presetCities[city].name, text, 3000);
  }

  if(setup) startTour();
  else currentCmd = CMD_NONE;
}

static void clickAutoStore()
{
  char text[32];
  if(isSSB())
  {
    statusShow("Auto Store", "FM and AM only");
    return;
  }
  statusShow("Auto Store", "Click to stop", 0);
  drawScreen();
  int n = autoStoreRun();
  sprintf(text, "%d stations saved", n);
  statusShow("Auto Store", text, 3000);
}

static void doTheme(int16_t enc)
{
  themeIdx = wrap_range(themeIdx, enc, 0, getTotalThemes() - 1);
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUILayout(int16_t enc)
{
  uiLayoutIdx = uiLayoutIdx > LAST_ITEM(uiLayoutDesc) ? UI_DEFAULT : wrap_range(uiLayoutIdx, enc, 0, LAST_ITEM(uiLayoutDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

void doAvc(int16_t enc)
{
  // Only allow for AM and SSB modes
  if(currentMode==FM) return;

  // wrap_range expects to wrap a range of incremental numbers. avc instead is a range of all even numbers
  int8_t newAvcIdx = wrap_range((isSSB() ? SsbAvcIdx : AmAvcIdx) / 2, enc, 12 / 2, 90 / 2) * 2;
  if(isSSB())
  {
    SsbAvcIdx = newAvcIdx;
    if(enc && ssbAvcHold)
    {
      ssbAvcHold = false;
      rx.setSSBAutomaticVolumeControl(1);
    }
  }
  else
  {
    AmAvcIdx = newAvcIdx;
  }
  rx.setAvcAmMaxGain(newAvcIdx);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void clickAvc(bool shortPress)
{
  if(shortPress && isSSB())
  {
    ssbAvcHold = !ssbAvcHold;
    rx.setSSBAutomaticVolumeControl(!ssbAvcHold);
  }
  else currentCmd = CMD_NONE;
}

void doFmRegion(int16_t enc)
{
  FmRegionIdx = wrap_range(FmRegionIdx, enc, 0, LAST_ITEM(fmRegions));
  if(currentMode==FM)
    rx.setFMDeEmphasis(fmRegions[FmRegionIdx].value);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

//
// Apply the stereo setting. The receiver blends down to mono on its
// own as the signal gets worse, so forcing mono is a matter of moving
// the blend thresholds out of reach. This has to run again after every
// band change, because the FM tuner starts up with the defaults.
//
void applyFmStereo()
{
  if(currentMode!=FM) return;

  if(fmStereoIdx==FM_STEREO_MONO)
    rx.setFmStereoOff();
  else
    rx.setFmStereoOn();
}

void doFmStereo(int16_t enc)
{
  fmStereoIdx = wrap_range(fmStereoIdx, enc, 0, LAST_ITEM(fmStereoDesc));
  applyFmStereo();
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static uint8_t dspPatchSlots(uint8_t slots[PATCH_SET_COUNT + 1], uint8_t &selected)
{
  uint8_t count = 1;
  slots[0] = DSP_PATCHES_DEFAULT;
  selected = 0;
  for(uint8_t slot = 1; slot <= PATCH_SET_COUNT; slot++)
    if(patchesModes(slot))
    {
      if(slot == dspPatchesIdx) selected = count;
      slots[count++] = slot;
    }
  return count;
}

static void doDspPatches(int16_t enc)
{
  uint8_t slots[PATCH_SET_COUNT + 1], selected;
  uint8_t count = dspPatchSlots(slots, selected);
  if(!patchesSelect(slots[wrap_range(selected, enc, 0, count - 1)]))
    statusShow("Patch request busy", "Try again when finished");
}

void doCal(int16_t enc)
{
  if (currentMode == USB)
    bands[bandIdx].usbCal = clamp_range(bands[bandIdx].usbCal, 10*enc, -MAX_CAL, MAX_CAL);
  else if (currentMode == LSB)
    bands[bandIdx].lsbCal = clamp_range(bands[bandIdx].lsbCal, 10*enc, -MAX_CAL, MAX_CAL);
  // else: no calibration change for other modes

  // If in SSB mode set the SI4732/5 BFO value
  // This adjusts the BFO while in the calibration menu
  if(isSSB())
  {
    updateFrequency(currentFrequency, true);
    if(enc) prefsRequestSave(SAVE_CUR_BAND);
  }
}

void doBrt(int16_t enc)
{
  currentBrt = clamp_range(currentBrt, 5*enc, 10, 255);
  if(!sleepOn()) ledcWrite(PIN_LCD_BL, currentBrt);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void doSleep(int16_t enc)
{
  currentSleep = clamp_range(currentSleep, 5*enc, 0, 255);
  prefsRequestSave(SAVE_SETTINGS);
}

static void doOffTimer(int16_t enc)
{
  if(!enc) return;
  offTimerMinutes = clamp_range(offTimerMinutes, 5 * enc, 0, 240);
  offTimerRestart();
  prefsRequestSave(SAVE_SETTINGS);
}

static void doSleepMode(int16_t enc)
{
  sleepModeIdx = wrap_range(sleepModeIdx, enc, 0, LAST_ITEM(sleepModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUSBMode(int16_t enc)
{
  usbModeIdx = wrap_range(usbModeIdx, enc, 0, LAST_ITEM(usbModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doTCPMode(int16_t enc)
{
  tcpModeIdx = wrap_range(tcpModeIdx, enc, 0, LAST_ITEM(tcpModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doBleMode(int16_t enc)
{
  bleModeMenuIdx = wrap_range(bleModeMenuIdx, enc, 0, LAST_ITEM(bleModeDesc));
}

static void doWiFiMode(int16_t enc)
{
  wifiModeIdx = wrap_range(wifiModeIdx, enc, 0, LAST_ITEM(wifiModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void clickBleMode(uint8_t mode, bool shortPress)
{
  currentCmd = CMD_NONE;
  bleModeIdx = mode;
  prefsRequestSave(SAVE_SETTINGS);
  bleInit(mode);
}

static void clickWiFiMode(uint8_t mode, bool shortPress)
{
  currentCmd = CMD_NONE;
  netInit(mode);
}

void doRDSMode(int16_t enc)
{
  rdsModeIdx = wrap_range(rdsModeIdx, enc, 0, LAST_ITEM(rdsMode));
  if(currentMode==FM) rx.setRdsConfig(getRDSMode()!=RDS_OFF, 2, 2, 2, 2);
  if(!(getRDSMode() & RDS_CT) && !ntpIsAvailable()) clockReset();
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUTCOffset(int16_t enc)
{
  utcOffsetIdx = wrap_range(utcOffsetIdx, enc, 0, LAST_ITEM(utcOffsets));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doZoom(int16_t enc)
{
  zoomMenu = !zoomMenu;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doScrollDir(int16_t enc)
{
  scrollDirection = (scrollDirection == 1) ? -1 : 1;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doClockMode(int16_t enc)
{
  clockModeIdx = wrap_range(clockModeIdx, enc, 0, LAST_ITEM(clockModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doMenuStyle(int16_t enc)
{
  simpleMenu = !simpleMenu;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doTuneAccel(int16_t enc)
{
  tuneAccel = !tuneAccel;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doBattery(int16_t enc)
{
  battPercent = !battPercent;
  prefsRequestSave(SAVE_SETTINGS);
}

void applyDisplayInvert()
{
  tft.invertDisplay(displayInvert);
}

static void doInvert(int16_t enc)
{
  displayInvert = !displayInvert;
  applyDisplayInvert();
  prefsRequestSave(SAVE_SETTINGS);
}

void startTour()
{
  tourPage = 0;
  currentCmd = CMD_TOUR;
}

static void doTour(int16_t enc)
{
  tourPage = clamp_range(tourPage, enc, 0, TOUR_PAGES - 1);
}

static void clickTour(bool shortPress)
{
  if(tourPage + 1 < TOUR_PAGES) { tourPage++; return; }
  if(regionSetupPending)
  {
    regionSetupPending = false;
    statusShow("Setup complete", "Enjoy your NOVAATS", 3000);
  }
  currentCmd = CMD_NONE;
}

uint8_t doAbout(int16_t enc)
{
  static uint8_t aboutScreen = 0;
  aboutScreen = clamp_range(aboutScreen, enc, 0, 2);
  return aboutScreen;
}

bool tuneToMemory(const Memory *memory)
{
  // Must have frequency
  if(!memory->freq) return(false);

  // Must have valid band index
  if(memory->band>=getTotalBands()) return(false);

  // Band must contain frequency and modulation
  if(!isMemoryInBand(&bands[memory->band], memory)) return(false);

  // Must differ from the current band, frequency and modulation
  if(memory->band==bandIdx && memory->freq==bands[bandIdx].currentFreq && memory->mode==bands[bandIdx].bandMode)
    return(true);

  // Use default step when changing modes
  if(bands[memory->band].bandMode != memory->mode)
    bands[memory->band].currentStepIdx = defaultStepIdx[memory->mode];

  // Load frequency and modulation from memory slot
  bands[memory->band].currentFreq = memory->freq;
  bands[memory->band].bandMode    = memory->mode;

  // Enable the new band
  selectBand(memory->band);

  // Switching bands must also save pending edits to the previous band.
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
  return(true);
}

// The active VFO follows live tuning; capture it before saving or switching.
VfoState vfos[2] = {};
uint8_t vfoIdx = 0;
bool vfoInitialized = false;

VfoState captureVfo()
{
  const Band *band = getCurrentBand();
  return {
    currentFrequency,
    (uint8_t)bandIdx, currentMode, band->currentStepIdx, getCurrentBandwidthIdx()
  };
}

static bool validVfo(const VfoState &vfo)
{
  if(vfo.band>=getTotalBands() || vfo.mode>=getTotalModes()) return(false);
  const Band &band = bands[vfo.band];
  if((vfo.mode==FM) != (band.bandType==FM_BAND_TYPE)) return(false);
  if(!isFreqInBand(&band, vfo.freq)) return(false);
  return(vfo.stepIdx>=0 && vfo.stepIdx<=getLastStep(vfo.mode) &&
         vfo.bandwidthIdx>=0 && vfo.bandwidthIdx<=getLastBandwidth(vfo.mode));
}

static void restoreVfo(bool drawLoadingPatch = true)
{
  const VfoState &vfo = vfos[vfoIdx];
  Band &band = bands[vfo.band];
  band.currentFreq = vfo.freq;
  band.bandMode = vfo.mode;
  band.currentStepIdx = vfo.stepIdx;
  band.bandwidthIdx = vfo.bandwidthIdx;
  selectBand(vfo.band, drawLoadingPatch);
}

void initVfo()
{
  if(vfoIdx<2 && validVfo(vfos[0]) && validVfo(vfos[1]))
    restoreVfo(false);
  else
  {
    selectBand(bandIdx, false);
    vfoIdx = 0;
    vfos[0] = vfos[1] = captureVfo();
    prefsRequestSave(SAVE_CUR_BAND);
  }
  vfoInitialized = true;
}

static void clickVfo(bool shortPress)
{
  vfos[vfoIdx] = captureVfo();
  if(shortPress)
    vfos[vfoIdx ^ 1] = vfos[vfoIdx];
  else
  {
    vfoIdx ^= 1;
    restoreVfo();
  }
  // Save both bands: they may contain pending edits from before the switch.
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
}

static void doMemory(int16_t enc)
{
  memoryIdx = wrap_range(memoryIdx, enc, 0, getTotalMemories() - 1);
  Memory memory = getMemory(memoryIdx);
  if(!tuneToMemory(&memory)) tuneToMemory(&newMemory);
}

static void clickMemory(uint8_t idx, bool shortPress)
{
  // Must have a valid index
  if(idx>=getTotalMemories()) return;

  if(shortPress)
  {
    // If clicking on an empty memory slot, save to it
    Memory memory = getMemory(idx);
    if(!memory.freq) memory = newMemory;
    // Otherwise, delete memory slot contents
    else memory.freq = 0;
    setMemory(idx, memory);
    prefsRequestSave(SAVE_MEMORIES);
  }
  // On a click, do nothing, slot already activated in doMemory()
  else currentCmd = CMD_NONE;
}

void doStep(int16_t enc)
{
  uint8_t idx = bands[bandIdx].currentStepIdx;

  idx = wrap_range(idx, enc, 0, getLastStep(currentMode));
  bands[bandIdx].currentStepIdx = idx;

  rx.setFrequencyStep(isSSB()? 0 : freqFromHz(steps[currentMode][idx].step, currentMode));

  // Set seek spacing
  if(currentMode==FM)
    rx.setSeekFmSpacing(steps[currentMode][idx].spacing);
  else
    rx.setSeekAmSpacing(steps[currentMode][idx].spacing);
  if(enc) prefsRequestSave(SAVE_CUR_BAND);
}

void doAgc(int16_t enc)
{
  if(currentMode==FM)
    agcIdx = FmAgcIdx = wrap_range(FmAgcIdx, enc, 0, 27);
  else if(isSSB())
    agcIdx = SsbAgcIdx = wrap_range(SsbAgcIdx, enc, 0, 1);
  else
    agcIdx = AmAgcIdx = wrap_range(AmAgcIdx, enc, 0, 37);

  // Process agcIdx to generate disableAgc and agcIdx
  // agcIdx     0 1 2 3 4 5 6  ..... n    (n:    FM = 27, AM = 37, SSB = 1)
  // agcNdx     0 0 1 2 3 4 5  ..... n -1 (n -1: FM = 26, AM = 36, SSB = 0)
  // disableAgc 0 1 1 1 1 1 1  ..... 1

  // if true, disable AGC; else, AGC is enabled
  disableAgc = agcIdx>0? 1 : 0;
  agcNdx     = agcIdx>1? agcIdx - 1 : 0;

  // Configure SI4732/5 (if agcNdx = 0, no attenuation)
  rx.setAutomaticGainControl(disableAgc, agcNdx);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doMode(int16_t enc)
{
  // This is our current mode for the current band
  currentMode = bands[bandIdx].bandMode;

  // Cannot change away from FM mode
  if(currentMode==FM) return;

  // Change AM/LSB/USB modes, do not allow FM mode
  do
    currentMode = wrap_range(currentMode, enc, 0, LAST_ITEM(bandModeDesc));
  while(currentMode==FM);

  // Save current band settings
  bands[bandIdx].currentStepIdx = defaultStepIdx[currentMode];
  bands[bandIdx].bandwidthIdx = defaultBwIdx[currentMode];
  bands[bandIdx].bandMode = currentMode;

  // Enable the new band
  selectBand(bandIdx);
  prefsRequestSave(SAVE_CUR_BAND);
}

void doSquelch(int16_t enc)
{
  uint8_t squelchParam = currentSquelch[currentMode] & 0x80;
  uint8_t squelchValue = currentSquelch[currentMode] & 0x7f;
  currentSquelch[currentMode] = squelchParam | clamp_range(squelchValue, enc, 0, 0x7f);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doSoftMute(int16_t enc)
{
  // Nothing to do if FM mode
  if(currentMode==FM) return;

  if(isSSB())
    softMuteMaxAttIdx = SsbSoftMuteIdx = wrap_range(SsbSoftMuteIdx, enc, 0, 32);
  else
    softMuteMaxAttIdx = AmSoftMuteIdx = wrap_range(AmSoftMuteIdx, enc, 0, 32);

  rx.setAmSoftMuteMaxAttenuation(softMuteMaxAttIdx);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doBand(int16_t enc)
{
  // Save current band settings
  bands[bandIdx].bandMode = currentMode;

  // Change band
  bandIdx = menuNeighbor(bandIdx, enc, ITEM_COUNT(bands), bandVisible);

  // Enable the new band
  selectBand(bandIdx);
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
}

void doBandwidth(int16_t enc)
{
  uint8_t idx = bands[bandIdx].bandwidthIdx;

  idx = wrap_range(idx, enc, 0, getLastBandwidth(currentMode));
  bands[bandIdx].bandwidthIdx = idx;
  setBandwidth();
  if(enc) prefsRequestSave(SAVE_CUR_BAND);
}

//
// Handle encoder input in menu
//

static void doMenu(int16_t enc)
{
  menuIdx = menuNeighbor(menuIdx, enc, ITEM_COUNT(menu), menuItemVisible);
}

static void clickMenu(int cmd, bool shortPress)
{
  // No command yet
  currentCmd = CMD_NONE;

  switch(cmd)
  {
    case MENU_STEP:     currentCmd = CMD_STEP;      break;
    case MENU_SEEK:     currentCmd = CMD_SEEK;      break;
    case MENU_MODE:     currentCmd = CMD_MODE;      break;
    case MENU_BW:       currentCmd = CMD_BANDWIDTH; break;
    case MENU_AGC_ATT:  currentCmd = CMD_AGC;       break;
    case MENU_BAND:     currentCmd = CMD_BAND;      break;
    case MENU_SETTINGS: currentCmd = CMD_SETTINGS;  break;
    case MENU_SQUELCH:  currentCmd = CMD_SQUELCH;   break;
    case MENU_VOLUME:   currentCmd = CMD_VOLUME;    break;
    case MENU_VFO:      clickVfo(shortPress);       break;

    case MENU_MEMORY:
      currentCmd = CMD_MEMORY;
      newMemory.freq  = currentFrequency;
      newMemory.mode  = currentMode;
      newMemory.band  = bandIdx;
      doMemory(0);
      break;

    case MENU_SOFTMUTE:
      // No soft mute in FM mode
      if(currentMode!=FM) currentCmd = CMD_SOFTMUTE;
      break;

    case MENU_AVC:
      // No AVC in FM mode
      if(currentMode!=FM) currentCmd = CMD_AVC;
      break;

    case MENU_SCAN:
      // Run a band scan around current frequency with the same
      // step as scale resolution (10kHz for AM, 100kHz for FM)
      currentCmd = CMD_SCAN;
      clickScan(true);
      break;

    case MENU_AUTOSTORE:
      clickAutoStore();
      break;

    case MENU_SOUND:
      currentCmd = CMD_SOUND;
      break;

    case MENU_FAVS:
      favMenuIdx = 0;
      currentCmd = CMD_FAVS;
      break;

    case MENU_ETM:
      clickEtmScan();
      break;

    case MENU_MONITOR:
      statusShow(nullptr);
      monitorRun();
      break;

    case MENU_DISCOVER:
      clickDiscover();
      break;

    case MENU_PROPAGATION:
      currentCmd = CMD_PROPAGATION;
      if(!propagation.valid && getWiFiStatus() >= 2)
      {
        statusShow("HF conditions", "Fetching NOAA data...", 0);
        drawScreen();
        propagationFetch();
        statusShow(nullptr);
      }
      break;

    case MENU_GREYLINE:
      currentCmd = CMD_GREYLINE;
      break;

    case MENU_ONAIR:
      onAirCollect();
      currentCmd = CMD_ONAIR;
      break;

    case MENU_LOGIT:
      if(dxLogAdd())
      {
        char text[32];
        sprintf(text, "%d entries in log", dxLogCount());
        statusShow("Logged", text);
      }
      else statusShow("Log It", "Log full or not writable");
      break;
  }
}

static void doSettings(int16_t enc)
{
  settingsIdx = menuNeighbor(settingsIdx, enc, ITEM_COUNT(settings), settingsItemVisible);
}

static void clickSettings(int cmd, bool shortPress)
{
  // No command yet
  currentCmd = CMD_NONE;

  switch(cmd)
  {
    case MENU_REGION:
      regionMenuIdx = regionIdx;
      currentCmd = CMD_REGION;
      break;
    case MENU_PRESETS:
      presetMenuIdx = 0;
      currentCmd = CMD_PRESETS;
      break;
    case MENU_MENUSTYLE:  currentCmd = CMD_MENUSTYLE; break;
    case MENU_SEEKSENS:   currentCmd = CMD_SEEKSENS; break;
    case MENU_ALARM:      alarmField = 0; currentCmd = CMD_ALARM; break;
    case MENU_NIGHTTHEME: currentCmd = CMD_NIGHTTHEME; break;
    case MENU_NIGHTBRT:   currentCmd = CMD_NIGHTBRT; break;
    case MENU_RDSAF:      currentCmd = CMD_RDSAF; break;
    case MENU_LOWBATT:    currentCmd = CMD_LOWBATT; break;
    case MENU_FOLLOWMODE: currentCmd = CMD_FOLLOWMODE; break;
    case MENU_FOLLOWS:    followMenuIdx = 0; currentCmd = CMD_FOLLOWS; break;
    case MENU_WEATHER:    currentCmd = CMD_WEATHER; break;
    case MENU_BANK:       bankMenuIdx = bankIdx; currentCmd = CMD_BANK; break;
    case MENU_CLOCK:      currentCmd = CMD_CLOCKMODE; break;
    case MENU_TUNEACCEL:  currentCmd = CMD_TUNEACCEL; break;
    case MENU_BATTERY:    currentCmd = CMD_BATTERY; break;
    case MENU_INVERT:     currentCmd = CMD_INVERT; break;
    case MENU_TOUR:       startTour(); break;
    case MENU_BRIGHTNESS: currentCmd = CMD_BRT; break;
    case MENU_CALIBRATION:
      if(isSSB()) currentCmd = CMD_CAL;
      break;
    case MENU_THEME:      currentCmd = CMD_THEME;      break;
    case MENU_UI:         currentCmd = CMD_UI;         break;
    case MENU_RDS:        currentCmd = CMD_RDS;        break;
    case MENU_DATETIME:
      dateTimeInit();
      currentCmd = CMD_DATETIME;
      break;
    case MENU_ZOOM:       currentCmd = CMD_ZOOM;       break;
    case MENU_SCROLL:     currentCmd = CMD_SCROLL;     break;
    case MENU_OFFTIMER:
      if(shortPress) receiverShutdown();
      else currentCmd = CMD_OFFTIMER;
      break;
    case MENU_SLEEP:      currentCmd = CMD_SLEEP;      break;
    case MENU_SLEEPMODE:  currentCmd = CMD_SLEEPMODE;  break;
    case MENU_UTCOFFSET:  currentCmd = CMD_UTCOFFSET;  break;
    case MENU_USBMODE:    currentCmd = CMD_USBMODE;    break;
    case MENU_TCPMODE:    currentCmd = CMD_TCPMODE;    break;
    case MENU_BLEMODE:
      bleModeMenuIdx = bleModeIdx;
      currentCmd = CMD_BLEMODE;
      break;
    case MENU_WIFIMODE:   currentCmd = CMD_WIFIMODE;   break;
    case MENU_FM_REGION:  currentCmd = CMD_FM_REGION; break;
    case MENU_FM_STEREO:  currentCmd = CMD_FM_STEREO; break;
    case MENU_DSP_PATCHES: currentCmd = CMD_DSP_PATCHES; break;
    case MENU_ABOUT:      currentCmd = CMD_ABOUT;     break;
    case MENU_UPDATEFW:
      updateFwIdx = 0;
      currentCmd = CMD_UPDATEFW;
      break;

    case MENU_LOADEIBI:
      eibiLoadSchedule();
      break;
  }
}

bool doSideBar(uint16_t cmd, int16_t enc, int16_t enca)
{
  // Ignore idle encoder
  if(!enc) return(false);

  switch(cmd)
  {
    // Menus and list-based options must take scrollDirection into account
    case CMD_MENU:       doMenu(scrollDirection * enc);break;
    case CMD_MODE:       doMode(scrollDirection * enc);break;
    case CMD_STEP:       doStep(scrollDirection * enc);break;
    case CMD_AGC:        doAgc(enc);break;
    case CMD_BANDWIDTH:  doBandwidth(scrollDirection * enc);break;
    case CMD_VOLUME:     doVolume(enca);break;
    case CMD_SOFTMUTE:   doSoftMute(enc);break;
    case CMD_BAND:       doBand(scrollDirection * enc);break;
    case CMD_AVC:        doAvc(enc);break;
    case CMD_FM_REGION:  doFmRegion(scrollDirection * enc);break;
    case CMD_FM_STEREO:  doFmStereo(scrollDirection * enc);break;
    case CMD_DSP_PATCHES: doDspPatches(scrollDirection * enc);break;
    case CMD_SETTINGS:   doSettings(scrollDirection * enc);break;
    case CMD_BRT:        doBrt(enca);break;
    case CMD_CAL:        doCal(enca);break;
    case CMD_THEME:      doTheme(scrollDirection * enc);break;
    case CMD_REGION:     doRegion(scrollDirection * enc);break;
    case CMD_PRESETS:    doPresets(scrollDirection * enc);break;
    case CMD_CLOCKMODE:  doClockMode(scrollDirection * enc);break;
    case CMD_SOUND:      doSound(scrollDirection * enc);break;
    case CMD_SEEKSENS:   doSeekSens(scrollDirection * enc);break;
    case CMD_BANK:       doBank(scrollDirection * enc);break;
    case CMD_ETM:        doEtm(enc);break;
    case CMD_ALARM:      doAlarm(enc);break;
    case CMD_NIGHTTHEME: doNightTheme(scrollDirection * enc);break;
    case CMD_NIGHTBRT:   doNightBrt(enca);break;
    case CMD_RDSAF:      doRdsAf(enc);break;
    case CMD_LOWBATT:    doLowBatt(enc);break;
    case CMD_FAVS:       doFavs(scrollDirection * enc);break;
    case CMD_DISCOVER:   doDiscover(enc);break;
    case CMD_FOLLOWMODE: doFollowMode(enc);break;
    case CMD_FOLLOWS:    doFollows(scrollDirection * enc);break;
    case CMD_WEATHER:    doWeather(enc);break;
    case CMD_ONAIR:      onAirScroll(scrollDirection * enc);break;
    case CMD_MENUSTYLE:  doMenuStyle(enc);break;
    case CMD_TUNEACCEL:  doTuneAccel(enc);break;
    case CMD_BATTERY:    doBattery(enc);break;
    case CMD_INVERT:     doInvert(enc);break;
    case CMD_TOUR:       doTour(scrollDirection * enc);break;
    case CMD_UI:         doUILayout(scrollDirection * enc);break;
    case CMD_RDS:        doRDSMode(scrollDirection * enc);break;
    case CMD_MEMORY:     doMemory(scrollDirection * enca);break;
    case CMD_OFFTIMER:   doOffTimer(enca);break;
    case CMD_SLEEP:      doSleep(enca);break;
    case CMD_SLEEPMODE:  doSleepMode(scrollDirection * enc);break;
    case CMD_USBMODE:    doUSBMode(scrollDirection * enc);break;
    case CMD_TCPMODE:    doTCPMode(scrollDirection * enc);break;
    case CMD_BLEMODE:    doBleMode(scrollDirection * enc);break;
    case CMD_WIFIMODE:   doWiFiMode(scrollDirection * enc);break;
    case CMD_ZOOM:       doZoom(enc);break;
    case CMD_SCROLL:     doScrollDir(enc);break;
    case CMD_UTCOFFSET:  doUTCOffset(scrollDirection * enc);break;
    case CMD_DATETIME:   doDateTime(enc);break;
    case CMD_SQUELCH:    doSquelch(enca);break;
    case CMD_UPDATEFW:   updateFwIdx = wrap_range(updateFwIdx, scrollDirection * enc, 0, LAST_ITEM(updateFwActions));break;
    case CMD_ABOUT:      doAbout(enc);break;
    default:             return(false);
  }

  // Encoder input handled
  return(true);
}

bool clickHandler(uint16_t cmd, bool shortPress)
{
  switch(cmd)
  {
    case CMD_MENU:     clickMenu(menuIdx, shortPress);break;
    case CMD_SETTINGS: clickSettings(settingsIdx, shortPress);break;
    case CMD_UPDATEFW: otaRequestLatest(updateFwIdx == 1);break;
    case CMD_MEMORY:   clickMemory(memoryIdx, shortPress);break;
    case CMD_BLEMODE:  clickBleMode(bleModeMenuIdx, shortPress);break;
    case CMD_WIFIMODE: clickWiFiMode(wifiModeIdx, shortPress);break;
    case CMD_OFFTIMER:
      if(shortPress)
      {
        offTimerMinutes = 0;
        offTimerRestart();
        prefsRequestSave(SAVE_SETTINGS);
      }
      else currentCmd = CMD_NONE;
      break;
    case CMD_VOLUME:   clickVolume(shortPress);break;
    case CMD_AVC:      clickAvc(shortPress);break;
    case CMD_SQUELCH:  clickSquelch(shortPress);break;
    case CMD_SEEK:     clickSeek(shortPress);break;
    case CMD_SCAN:     clickScan(shortPress);break;
    case CMD_FREQ:     return(clickFreq(shortPress));
    case CMD_DATETIME: clickDateTime(shortPress);break;
    case CMD_REGION:   clickRegion(shortPress);break;
    case CMD_PRESETS:  clickPresets(shortPress);break;
    case CMD_TOUR:     clickTour(shortPress);break;
    case CMD_BANK:     clickBank(shortPress);break;
    case CMD_ALARM:    clickAlarm(shortPress);break;
    case CMD_FAVS:     clickFavs(shortPress);break;
    case CMD_PROPAGATION: clickPropagation(shortPress);break;
    case CMD_GREYLINE: currentCmd = CMD_NONE;break;
    case CMD_DISCOVER: clickDiscoverStop(shortPress);break;
    case CMD_FOLLOWS:  clickFollows(shortPress);break;
    case CMD_ONAIR:
      if(shortPress)
      {
        statusShow("Following", followAddSelected()? "Added: alert when on air" : "Already following or list full", 3000);
        break;
      }
      if(onAirTune())
      {
        clearStationInfo();
        identifyFrequency(currentFrequency);
        prefsRequestSave(SAVE_CUR_BAND);
      }
      currentCmd = CMD_NONE;
      break;
    default:           return(false);
  }

  // Encoder input handled
  return(true);
}

//
// Selecting given band
//

void selectBand(uint8_t idx, bool drawLoadingPatch)
{
  // Silence clicks during reconfiguration using the configured hardware mute method.
  // https://github.com/esp32-si4732/ats-mini/discussions/103
  muteOn(MUTE_TEMP, true, !audioClamp);

  // Set band and mode
  bandIdx = min(idx, LAST_ITEM(bands));
  currentMode = bands[bandIdx].bandMode;

  // Load the selected DSP patch as needed
  loadDSPPatch(getCurrentBandwidth()->idx, drawLoadingPatch);

  // Switch radio to the selected band
  useBand(&bands[bandIdx]);

  // Set bandwidth for the current mode
  setBandwidth();

  // Clear current station info (RDS/CB)
  clearStationInfo();

  // Check for named frequencies
  identifyFrequency(currentFrequency);

  // Set default digit position based on the current step
  resetFreqInputPos();

  muteOn(MUTE_TEMP, false, !audioClamp);
}

//
// Draw functions
//

static void drawCommon(const char *title, int x, int y, int sx, bool cursor = false)
{
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_hdr);
  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);

  spr.drawString(title, 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  if(cursor)
    spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);
}

static void drawMenu(int x, int y, int sx)
{
  spr.setTextDatum(MC_DATUM);

  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);
  spr.setTextColor(TH.menu_hdr);

  spr.drawString("Menu", 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);

  if(!menuItemVisible(menuIdx)) menuIdx = menuNeighbor(menuIdx, 1, ITEM_COUNT(menu), menuItemVisible);
  drawVisibleList(menu, ITEM_COUNT(menu), menuIdx, menuItemVisible, x, y, sx);
}

static void drawSettings(int x, int y, int sx)
{
  spr.setTextDatum(MC_DATUM);

  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);
  spr.setTextColor(TH.menu_hdr);
  spr.drawString("Settings", 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);

  if(!settingsItemVisible(settingsIdx)) settingsIdx = menuNeighbor(settingsIdx, 1, ITEM_COUNT(settings), settingsItemVisible);
  drawVisibleList(settings, ITEM_COUNT(settings), settingsIdx, settingsItemVisible, x, y, sx);
}

static void drawMode(int x, int y, int sx)
{
  drawCommon(menu[MENU_MODE], x, y, sx, true);

  int count = ITEM_COUNT(bandModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bandModeDesc[abs((currentMode+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    if((currentMode!=FM) || (i==0))
     spr.drawString(bandModeDesc[abs((currentMode+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawStep(int x, int y, int sx)
{
  int count = getLastStep(currentMode) + 1;
  int idx   = bands[bandIdx].currentStepIdx + count;

  drawCommon(menu[MENU_STEP], x, y, sx, true);

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(steps[currentMode][abs((idx+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(steps[currentMode][abs((idx+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSeek(int x, int y, int sx)
{
  drawCommon(menu[MENU_SEEK], x, y, sx);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 135, 270, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)-5, 66+y-32, 40+x+(sx/2)+5, 66+y-27, 40+x+(sx/2)-5, 66+y-22, TH.menu_param);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 315, 450, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)+5, 66+y+32, 40+x+(sx/2)-5, 66+y+27, 40+x+(sx/2)+5, 66+y+22, TH.menu_param);

  if(seekMode()==SEEK_SCHEDULE)
  {
    spr.drawCircle(40+x+(sx/2), 66+y, 10, TH.menu_param);
    spr.drawLine(40+x+(sx/2), 66+y, 40+x+(sx/2), 66+y-7, TH.menu_param);
    spr.drawLine(40+x+(sx/2), 66+y, 40+x+(sx/2)+4, 66+y+4, TH.menu_param);
  }
}

static void drawScan(int x, int y, int sx)
{
  drawCommon(menu[MENU_SCAN], x, y, sx);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.scan_rssi);
  spr.drawString("S", 40+x+(sx/2)-30, 66+y+30, FONT_SMALL);
  spr.setTextColor(TH.scan_snr);
  spr.drawString("N", 40+x+(sx/2)+30, 66+y+30, FONT_SMALL);

  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 135, 270, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)-5, 66+y-32, 40+x+(sx/2)+5, 66+y-27, 40+x+(sx/2)-5, 66+y-22, TH.menu_param);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 315, 450, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)+5, 66+y+32, 40+x+(sx/2)-5, 66+y+27, 40+x+(sx/2)+5, 66+y+22, TH.menu_param);

  spr.drawLine(40+x+(sx/2)-17, 66+y+5, 40+x+(sx/2)-4, 66+y+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2)-4, 66+y+5, 40+x+(sx/2), 66+y-16+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2), 66+y-16+5, 40+x+(sx/2)+4, 66+y+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2)+4, 66+y+5, 40+x+(sx/2)+17, 66+y+5, TH.menu_param);
}

static void drawBand(int x, int y, int sx)
{
  drawCommon(menu[MENU_BAND], x, y, sx, true);

  // Draw the band names through the visibility filter
  static const char *bandNames[ITEM_COUNT(bands)];
  for(int i=0 ; i<(int)ITEM_COUNT(bands) ; i++) bandNames[i] = bands[i].bandName;
  drawVisibleList(bandNames, ITEM_COUNT(bands), bandIdx, bandVisible, x, y, sx);
}

static void drawBandwidth(int x, int y, int sx)
{
  int count = getLastBandwidth(currentMode) + 1;
  int idx   = bands[bandIdx].bandwidthIdx + count;

  drawCommon(menu[MENU_BW], x, y, sx, true);

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bandwidths[currentMode][abs((idx+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(bandwidths[currentMode][abs((idx+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSleepMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_SLEEPMODE], x, y, sx, true);

  int count = ITEM_COUNT(sleepModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(sleepModeDesc[abs((sleepModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(sleepModeDesc[abs((sleepModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUSBMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_USBMODE], x, y, sx, true);

  int count = ITEM_COUNT(usbModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(usbModeDesc[abs((usbModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((usbModeIdx+i) < 0 || (usbModeIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(usbModeDesc[abs((usbModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawTCPMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_TCPMODE], x, y, sx, true);

  int count = ITEM_COUNT(tcpModeDesc);
  for(int i=0 ; i<count ; i++)
  {
    if(i == tcpModeIdx)
    {
      drawZoomedMenu(tcpModeDesc[i]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
      spr.setTextColor(TH.menu_item);

    spr.setTextDatum(MC_DATUM);
    spr.drawString(tcpModeDesc[i], 40+x+(sx/2), 64+y+((i-tcpModeIdx)*16), FONT_SMALL);
  }
}

static void drawBleMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_BLEMODE], x, y, sx, true);

  int count = ITEM_COUNT(bleModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bleModeDesc[abs((bleModeMenuIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((bleModeMenuIdx+i) < 0 || (bleModeMenuIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(bleModeDesc[abs((bleModeMenuIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUpdateFW(int x, int y, int sx)
{
  drawCommon(settings[MENU_UPDATEFW], x, y, sx, true);

  for(int i=0 ; i<ITEM_COUNT(updateFwActions) ; i++)
  {
    if(i == updateFwIdx)
    {
      drawZoomedMenu(updateFwActions[i]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
      spr.setTextColor(TH.menu_item);

    spr.setTextDatum(MC_DATUM);
    spr.drawString(updateFwActions[i], 40+x+(sx/2), 64+y+((i-updateFwIdx)*16), FONT_SMALL);
  }
}

static void drawWiFiMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_WIFIMODE], x, y, sx, true);

  int count = ITEM_COUNT(wifiModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(wifiModeDesc[abs((wifiModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(wifiModeDesc[abs((wifiModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawTheme(int x, int y, int sx)
{
  drawCommon(settings[MENU_THEME], x, y, sx, true);

  int count = getTotalThemes();
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(theme[abs((themeIdx+count+i)%count)].name);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(theme[abs((themeIdx+count+i)%count)].name, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawRegion(int x, int y, int sx)
{
  drawCommon(settings[MENU_REGION], x, y, sx, true);

  int count = getTotalRegions();
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (regionMenuIdx + count + i) % count;
    if(i==0) {
      drawZoomedMenu(regions[idx].name);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(regions[idx].name, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawPresets(int x, int y, int sx)
{
  drawCommon(settings[MENU_PRESETS], x, y, sx, true);

  int count = presetMenuCount();
  if(!count)
  {
    spr.setTextColor(TH.menu_item);
    spr.setTextDatum(MC_DATUM);
    spr.drawString("No presets", 40+x+(sx/2), 64+y, FONT_SMALL);
    return;
  }

  for(int i=-2 ; i<3 ; i++)
  {
    // Do not wrap short lists around
    int n = presetMenuIdx + i;
    if(count>=5) n = (n + count) % count;
    else if(n<0 || n>=count) continue;

    const char *name = presetMenuName(n);
    if(i==0) {
      drawZoomedMenu(name);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(name, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUILayout(int x, int y, int sx)
{
  drawCommon(settings[MENU_UI], x, y, sx, true);

  int count = ITEM_COUNT(uiLayoutDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(uiLayoutDesc[abs((uiLayoutIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((uiLayoutIdx+i) < 0 || (uiLayoutIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(uiLayoutDesc[abs((uiLayoutIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawRDSMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_RDS], x, y, sx, true);

  int count = ITEM_COUNT(rdsMode);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(rdsMode[abs((rdsModeIdx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(rdsMode[abs((rdsModeIdx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUTCOffset(int x, int y, int sx)
{
  drawCommon(settings[MENU_UTCOFFSET], x, y, sx, true);

  int count = ITEM_COUNT(utcOffsets);
  uint8_t idx = utcOffsetIdx;

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0)
    {
      drawZoomedMenu(utcOffsets[abs((idx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
    {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(utcOffsets[abs((idx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawDateTimeHighlight(const char *text, uint8_t start, uint8_t length, int x, int y)
{
  char prefix[11];
  char value[5];
  snprintf(prefix, sizeof(prefix), "%.*s", start, text);
  snprintf(value, sizeof(value), "%.*s", length, text + start);

  int left = x - spr.textWidth(text, FONT_SMALL) / 2;
  int valueX = left + spr.textWidth(prefix, FONT_SMALL);
  int valueWidth = spr.textWidth(value, FONT_SMALL);

  spr.fillRoundRect(valueX - 1, y - 8, valueWidth + 2, 16, 2, TH.menu_hl_bg);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
  spr.drawString(value, valueX, y, FONT_SMALL);
}

static void drawDateTime(int x, int y, int sx)
{
  static const uint8_t starts[] = { 0, 5, 8, 0, 3, 6 };
  static const uint8_t lengths[] = { 4, 2, 2, 2, 2, 2 };
  char date[16];
  char time[16];

  snprintf(date, sizeof(date), "%04u-%02u-%02u",
    (unsigned)dateTimeYear, (unsigned)dateTimeMonth, (unsigned)dateTimeDay);
  snprintf(time, sizeof(time), "%02u:%02u:%02u",
    (unsigned)dateTimeHour, (unsigned)dateTimeMinute, (unsigned)dateTimeSecond);

  drawCommon(settings[MENU_DATETIME], x, y, sx);
  drawZoomedMenu(settings[MENU_DATETIME]);

  int center = 40 + x + sx / 2;
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_item);
  spr.drawString(date, center, 41 + y, FONT_SMALL);
  spr.drawString(time, center, 64 + y, FONT_SMALL);
  spr.drawString("(UTC)", center, 91 + y, FONT_SMALL);

  drawDateTimeHighlight(
    dateTimeField <= DATETIME_DAY ? date : time,
    starts[dateTimeField], lengths[dateTimeField], center,
    (dateTimeField <= DATETIME_DAY ? 41 : 64) + y
  );
}

static void drawMemory(int x, int y, int sx)
{
  char label_memory[16];
  sprintf(label_memory, "%s %2.2d", menu[MENU_MEMORY], memoryIdx + 1);
  drawCommon(label_memory, x, y, sx, true);

  int count = getTotalMemories();
  for(int i=-2 ; i<3 ; i++)
  {
    int j = abs((memoryIdx+count+i)%count);
    const Memory memory = getMemory(j);
    char buf[16];
    const char *text = buf;

    if(!memory.freq)
      text = "- - -";
    else if(memory.name[0])
      text = memory.name;
    else if(memory.mode==FM)
      sprintf(buf, "%3.2f %s", memory.freq / 1000000.0, bandModeDesc[memory.mode]);
    else
      sprintf(buf, "%5lu %s", memory.freq / 1000, bandModeDesc[memory.mode]);

    if(i==0) {
      drawZoomedMenu(text);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(text, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawVolume(int x, int y, int sx)
{
  drawCommon(menu[MENU_VOLUME], x, y, sx);
  drawZoomedMenu(menu[MENU_VOLUME]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawNumber(volume, 40+x+(sx/2), 66+y, FONT_DIGITS);

  if(muteOn(MUTE_MAIN))
  {
    for(int i=-3; i<4; i++)
    {
      spr.drawLine(40+x+(sx/2) + 30 + i, 66 + y - 30 + i, 40+x+(sx/2) - 30 + i, 66 + y + 30 + i, TH.menu_param);
    }
  }
}

static void drawAgc(int x, int y, int sx)
{
  drawCommon(menu[MENU_AGC_ATT], x, y, sx);
  drawZoomedMenu(menu[MENU_AGC_ATT]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);

  // G8PTN: Read back value is not used
  // rx.getAutomaticGainControl();
  if(!agcNdx && !agcIdx)
  {
    spr.setFont(&lgfx::fonts::Orbitron_Light_24);
    spr.drawString("AGC", 40+x+(sx/2), 48+y);
    spr.drawString("On", 40+x+(sx/2), 72+y);
    spr.setFont(FONT_DEFAULT);
  }
  else
  {
    char text[16];
    sprintf(text, "%2.2d", agcNdx);
    spr.drawString(text, 40+x+(sx/2), 60+y, FONT_DIGITS);
  }
}

static void drawSquelch(int x, int y, int sx)
{
  drawCommon(menu[MENU_SQUELCH], x, y, sx);
  drawZoomedMenu(menu[MENU_SQUELCH]);
  spr.setTextDatum(MC_DATUM);

  uint8_t squelchValue = currentSquelch[currentMode] & 0x7f;
  bool squelchParam = currentSquelch[currentMode] & 0x80;
  if(squelchValue)
  {
    spr.drawNumber(squelchValue, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString(squelchParam? "dB":"dBuV", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
  else
  {
    spr.drawString("Off", 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString(squelchParam? "(snr)":"(rssi)", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
}

static void drawSoftMuteMaxAtt(int x, int y, int sx)
{
  drawCommon(menu[MENU_SOFTMUTE], x, y, sx);
  drawZoomedMenu(menu[MENU_SOFTMUTE]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString("Max Attn", 40+x+(sx/2), 32+y, FONT_SMALL);
  spr.drawNumber(softMuteMaxAttIdx, 40+x+(sx/2), 60+y, FONT_LARGE);
  spr.drawString("dB", 40+x+(sx/2), 90+y, FONT_LARGE);
}

static void drawCal(int x, int y, int sx)
{
  drawCommon(settings[MENU_CALIBRATION], x, y, sx);
  drawZoomedMenu(settings[MENU_CALIBRATION]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if (currentMode == USB)
  {
    spr.drawString("USB", 40+x+(sx/2), 35+y, FONT_SMALL);
    spr.drawNumber(getCurrentBand()->usbCal, 40+x+(sx/2), 65+y, FONT_LARGE);
  }
  else if (currentMode == LSB)
  {
    spr.drawString("LSB", 40+x+(sx/2), 35+y, FONT_SMALL);
    spr.drawNumber(getCurrentBand()->lsbCal, 40+x+(sx/2), 65+y, FONT_LARGE);
  }
  else
    spr.drawNumber(0, 40+x+(sx/2), 65+y, FONT_LARGE);  // Display zero or nothing for other modes

  spr.drawString("Hz", 40+x+(sx/2), 95+y, FONT_LARGE);
}

static void drawAvc(int x, int y, int sx)
{
  drawCommon(menu[MENU_AVC], x, y, sx);
  drawZoomedMenu(menu[MENU_AVC]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if(isSSB() && ssbAvcHold)
  {
    spr.drawString("Hold", 40+x+(sx/2), 60+y, FONT_LARGE);
    return;
  }
  spr.drawString("Max Gain", 40+x+(sx/2), 32+y, FONT_SMALL);

  // Only show AVC for AM and SSB modes
  if(currentMode!=FM)
  {
    int currentAvc = isSSB()? SsbAvcIdx : AmAvcIdx;
    spr.drawNumber(currentAvc, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString("dB", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
}

static void drawFmRegion(int x, int y, int sx)
{
  drawCommon(settings[MENU_FM_REGION], x, y, sx, true);

  int count = ITEM_COUNT(fmRegions);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(fmRegions[abs((FmRegionIdx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((FmRegionIdx+i) < 0 || (FmRegionIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(fmRegions[abs((FmRegionIdx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawFmStereo(int x, int y, int sx)
{
  drawCommon(settings[MENU_FM_STEREO], x, y, sx, true);

  int count = ITEM_COUNT(fmStereoDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(fmStereoDesc[abs((fmStereoIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((fmStereoIdx+i) < 0 || (fmStereoIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(fmStereoDesc[abs((fmStereoIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawDspPatches(int x, int y, int sx)
{
  drawCommon(settings[MENU_DSP_PATCHES], x, y, sx, true);
  uint8_t slots[PATCH_SET_COUNT + 1], selected;
  uint8_t count = dspPatchSlots(slots, selected);
  for(int i = -2; i < 3; i++)
  {
    int item = selected + i;
    if(item < 0 || item >= count) continue;
    uint8_t slot = slots[item];
    if(i == 0)
    {
      drawZoomedMenu(patchSetNames[slot]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else spr.setTextColor(TH.menu_item);
    spr.setTextDatum(MC_DATUM);
    spr.drawString(patchSetNames[slot], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawBrt(int x, int y, int sx)
{
  drawCommon(settings[MENU_BRIGHTNESS], x, y, sx);
  drawZoomedMenu(settings[MENU_BRIGHTNESS]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawNumber(currentBrt, 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawOffTimer(int x, int y, int sx)
{
  drawCommon(settings[MENU_OFFTIMER], x, y, sx);
  drawZoomedMenu(settings[MENU_OFFTIMER]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  uint16_t minutes = offTimerMinutes;
  char text[16];
  if(minutes) snprintf(text, sizeof(text), "%u", minutes);
  else strlcpy(text, "Off", sizeof(text));
  spr.drawString(text, 40+x+(sx/2), 60+y, FONT_LARGE);
  if(minutes) spr.drawString("min", 40+x+(sx/2), 88+y, FONT_SMALL);
}

static void drawSleep(int x, int y, int sx)
{
  drawCommon(settings[MENU_SLEEP], x, y, sx);
  drawZoomedMenu(settings[MENU_SLEEP]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if(currentSleep)
  {
    spr.drawNumber(currentSleep, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString("sec", 40+x+(sx/2), 88+y, FONT_SMALL);
  }
  else
    spr.drawString("Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawZoom(int x, int y, int sx)
{
  drawCommon(settings[MENU_ZOOM], x, y, sx);
  drawZoomedMenu(settings[MENU_ZOOM]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString(zoomMenu ? "On" : "Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawToggle(int item, bool on, int x, int y, int sx)
{
  drawCommon(settings[item], x, y, sx);
  drawZoomedMenu(settings[item]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  spr.drawString(on ? "On" : "Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawMenuStyle(int x, int y, int sx)
{
  drawCommon(settings[MENU_MENUSTYLE], x, y, sx);
  drawZoomedMenu(settings[MENU_MENUSTYLE]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  spr.drawString(simpleMenu ? "Simple" : "Full", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawSound(int x, int y, int sx)
{
  drawCommon(menu[MENU_SOUND], x, y, sx, true);
  int count = ITEM_COUNT(soundDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (soundIdx + count + i) % count;
    if(i==0) {
      drawZoomedMenu(soundDesc[idx]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(soundDesc[idx], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSeekSens(int x, int y, int sx)
{
  drawCommon(settings[MENU_SEEKSENS], x, y, sx, true);
  int count = ITEM_COUNT(seekSensDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (seekSensIdx + count + i) % count;
    if(i==0) {
      drawZoomedMenu(seekSensDesc[idx]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(seekSensDesc[idx], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawBank(int x, int y, int sx)
{
  char text[20];
  drawCommon(settings[MENU_BANK], x, y, sx, true);
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (bankMenuIdx + BANK_COUNT + i) % BANK_COUNT;
    if(BANK_COUNT < 5 && (bankMenuIdx + i < 0 || bankMenuIdx + i >= BANK_COUNT)) continue;
    snprintf(text, sizeof(text), "%s%s", bankName(idx), idx == bankIdx? " *" : "");
    if(i==0) {
      drawZoomedMenu(text);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(text, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawEtm(int x, int y, int sx)
{
  char text[16];
  drawCommon(menu[MENU_ETM], x, y, sx);
  sprintf(text, "%d/%d", etmCount()? etmIndex() + 1 : 0, etmCount());
  drawZoomedMenu(text);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  spr.drawString(text, 40+x+(sx/2), 56+y, FONT_LARGE);
  spr.setTextColor(TH.menu_item);
  spr.drawString("rotate: next", 40+x+(sx/2), 84+y, FONT_SMALL);
  spr.drawString("click: exit", 40+x+(sx/2), 98+y, FONT_SMALL);
}

static void drawFavs(int x, int y, int sx)
{
  drawCommon(menu[MENU_FAVS], x, y, sx, true);
  int count = favMenuCount();
  if(!count)
  {
    spr.setTextColor(TH.menu_item);
    spr.setTextDatum(MC_DATUM);
    spr.drawString("Tune a memory,", 40+x+(sx/2), 56+y, FONT_SMALL);
    spr.drawString("then add it", 40+x+(sx/2), 72+y, FONT_SMALL);
    return;
  }
  bool add = favHasAdd();
  for(int i=-2 ; i<3 ; i++)
  {
    int n = favMenuIdx + i;
    if(count >= 5) n = (n + count) % count;
    else if(n < 0 || n >= count) continue;
    char buf[16];
    const char *text = buf;
    if(add && n == 0) text = "+ Add current";
    else
    {
      const Memory mem = getMemory(favSlot(n - (add? 1 : 0)));
      if(mem.name[0]) text = mem.name;
      else if(mem.mode == FM) sprintf(buf, "%3.2f %s", mem.freq / 1000000.0, bandModeDesc[mem.mode]);
      else sprintf(buf, "%5lu %s", mem.freq / 1000, bandModeDesc[mem.mode]);
    }
    if(i==0) {
      drawZoomedMenu(text);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(text, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawDiscover(int x, int y, int sx)
{
  char text[16];
  drawCommon(menu[MENU_DISCOVER], x, y, sx);
  sprintf(text, "%d/%d", onAirCount()? discoverIndex() + 1 : 0, onAirCount());
  drawZoomedMenu(text);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  spr.drawString(text, 40+x+(sx/2), 52+y, FONT_LARGE);
  spr.setTextColor(TH.menu_item);
  spr.drawString("10 s each", 40+x+(sx/2), 76+y, FONT_SMALL);
  spr.drawString("rotate: skip", 40+x+(sx/2), 90+y, FONT_SMALL);
  spr.drawString("click: stay", 40+x+(sx/2), 104+y, FONT_SMALL);
}

static void drawFollows(int x, int y, int sx)
{
  drawCommon(settings[MENU_FOLLOWS], x, y, sx, true);
  if(!followCount)
  {
    spr.setTextColor(TH.menu_item);
    spr.setTextDatum(MC_DATUM);
    spr.drawString("Press on an", 40+x+(sx/2), 56+y, FONT_SMALL);
    spr.drawString("On Air entry", 40+x+(sx/2), 72+y, FONT_SMALL);
    return;
  }
  for(int i=-2 ; i<3 ; i++)
  {
    int n = followMenuIdx + i;
    if(followCount >= 5) n = (n + followCount) % followCount;
    else if(n < 0 || n >= followCount) continue;
    char buf[24];
    snprintf(buf, sizeof(buf), "%.11s", follows[n].name);
    if(i==0) {
      char zoom[40];
      snprintf(zoom, sizeof(zoom), "%u %s", follows[n].freq, follows[n].name);
      drawZoomedMenu(zoom);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(buf, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawNightBrt(int x, int y, int sx)
{
  drawCommon(settings[MENU_NIGHTBRT], x, y, sx);
  drawZoomedMenu(settings[MENU_NIGHTBRT]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  spr.drawNumber(nightBrt, 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawAlarm(int x, int y, int sx)
{
  char text[16];
  drawCommon(settings[MENU_ALARM], x, y, sx);
  drawZoomedMenu(settings[MENU_ALARM]);
  int center = 40 + x + sx / 2;
  snprintf(text, sizeof(text), "%02u:%02u", alarmMinutes / 60, alarmMinutes % 60);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_item);
  spr.drawString(text, center, 50 + y, FONT_LARGE);
  spr.drawString(alarmOn? "On" : "Off", center, 74 + y, FONT_LARGE);
  char slot[16];
  if(alarmSlot) snprintf(slot, sizeof(slot), "Mem %u", alarmSlot); else strcpy(slot, "Mem: current");
  spr.drawString(slot, center, 96 + y, FONT_SMALL);

  // Highlight the active field
  if(alarmField < 2)
  {
    int w = spr.textWidth("00", FONT_LARGE), full = spr.textWidth(text, FONT_LARGE);
    int left = center - full / 2 + (alarmField? full - w : 0);
    spr.drawRoundRect(left - 2, 50 + y - 14, w + 4, 28, 3, TH.menu_hl_bg);
  }
  else if(alarmField == 2)
    spr.drawRoundRect(center - 22, 74 + y - 14, 44, 28, 3, TH.menu_hl_bg);
  else
    spr.drawRoundRect(center - 36, 96 + y - 9, 72, 18, 3, TH.menu_hl_bg);
}

static void drawNightTheme(int x, int y, int sx)
{
  drawCommon(settings[MENU_NIGHTTHEME], x, y, sx, true);
  int count = getTotalThemes() + 1;   // 0 = Off
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (nightThemeIdx + count + i) % count;
    const char *name = idx? theme[idx - 1].name : "Off";
    if(i==0) {
      drawZoomedMenu(name);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(name, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawClockMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_CLOCK], x, y, sx, true);
  int count = ITEM_COUNT(clockModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    int idx = (clockModeIdx + count + i) % count;
    if(i==0) {
      drawZoomedMenu(clockModeDesc[idx]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(clockModeDesc[idx], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawScrollDir(int x, int y, int sx)
{
  drawCommon(settings[MENU_SCROLL], x, y, sx);
  drawZoomedMenu(settings[MENU_SCROLL]);

  spr.fillRect(37+x+(sx/2), 45+y, 5, 40, TH.menu_param);
  if(scrollDirection>0)
    spr.fillTriangle(39+x+(sx/2)-5, 45+y, 39+x+(sx/2)+5, 45+y, 39+x+(sx/2), 45+y-5, TH.menu_param);
  else
    spr.fillTriangle(39+x+(sx/2)-5, 85+y, 39+x+(sx/2)+5, 85+y, 39+x+(sx/2), 85+y+5, TH.menu_param);
}

static void drawInfo(int x, int y, int sx)
{
  char text[16];

  // Info box
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.box_text);
  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.box_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.box_border);

  spr.drawString("Step:", 6+x, 64+y+(-3*16), FONT_SMALL);
  spr.drawString(getCurrentStep()->desc, 48+x, 64+y+(-3*16), FONT_SMALL);

  spr.drawString("BW:", 6+x, 64+y+(-2*16), FONT_SMALL);
  spr.drawString(getCurrentBandwidth()->desc, 48+x, 64+y+(-2*16), FONT_SMALL);

  if(!agcNdx && !agcIdx)
  {
    spr.drawString("AGC:", 6+x, 64+y+(-1*16), FONT_SMALL);
    spr.drawString("On", 48+x, 64+y+(-1*16), FONT_SMALL);
  }
  else
  {
    sprintf(text, "%2.2d", agcNdx);
    spr.drawString("Att:", 6+x, 64+y+(-1*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y+(-1*16), FONT_SMALL);
  }

  spr.drawString("Vol:", 6+x, 64+y+(0*16), FONT_SMALL);
  if(muteOn(MUTE_MAIN) || muteOn(MUTE_SQUELCH))
  {
    spr.setTextColor(TH.box_off_text, TH.box_off_bg);
    sprintf(text, muteOn(MUTE_MAIN) ? "Muted" : "%d/sq", volume);
    spr.drawString(text, 48+x, 64+y+(0*16), FONT_SMALL);
    spr.setTextColor(TH.box_text);
  }
  else
  {
    spr.setTextColor(TH.box_text);
    spr.drawNumber(volume, 48+x, 64+y+(0*16), FONT_SMALL);
  }

  // Draw RDS PI code, if present
  uint16_t piCode = getRdsPiCode();
  if(piCode && currentMode == FM)
  {
    sprintf(text, "%04X", piCode);
    spr.drawString("PI:", 6+x, 64+y + (1*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y + (1*16), FONT_SMALL);
  }
  else
  {
    spr.drawString("AVC:", 6+x, 64+y + (1*16), FONT_SMALL);

    if(currentMode==FM)
      sprintf(text, "n/a");
    else if(isSSB() && ssbAvcHold)
      sprintf(text, "Hold");
    else if(isSSB())
      sprintf(text, "%2.2ddB", SsbAvcIdx);
    else
      sprintf(text, "%2.2ddB", AmAvcIdx);

    spr.drawString(text, 48+x, 64+y + (1*16), FONT_SMALL);
  }

  // Alternate the Off Timer countdown with the current date and time.
  const char *clock = clockGet();
  uint16_t minutes = offTimerRemainingMinutes();
  if(minutes && (!clock || millis() / BACKGROUND_REFRESH_TIME % 2))
  {
    snprintf(text, sizeof(text), "%02u:%02u", minutes / 60, minutes % 60);
    spr.drawString("Zzz:", 6+x, 64+y+(2*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y+(2*16), FONT_SMALL);
  }
  else if(clock && (clockModeIdx == CLOCK_UTC || (clockModeIdx == CLOCK_BOTH && millis() / BACKGROUND_REFRESH_TIME % 2)))
  {
    uint8_t hour, minute;
    if(clockGetHM(&hour, &minute))
    {
      sprintf(text, "%02u:%02u", hour, minute);
      spr.drawString("UTC:", 6+x, 64+y+(2*16), FONT_SMALL);
      spr.drawString(text, 48+x, 64+y+(2*16), FONT_SMALL);
    }
  }
  else if(clock)
  {
    uint16_t year;
    uint8_t month, day, weekday;
    char date[6];
    const char *label = "Time:";

    if(clockGetDate(&year, &month, &day, &weekday))
    {
      if(month > 12 || day > 31) return;
      sprintf(date, "%02d.%02d", month, day);
      label = date;
    }

    spr.drawString(label, 6+x, 64+y+(2*16), FONT_SMALL);
    spr.drawString(clock, 48+x, 64+y+(2*16), FONT_SMALL);
  }
}

//
// Show the current value of the highlighted menu item in the status area
//
bool drawMenuValueHint(int x, int y)
{
  char text[40] = "";
  const char *v = nullptr;

  if(currentCmd == CMD_MENU)
  {
    switch(menuIdx)
    {
      case MENU_MODE:     v = bandModeDesc[currentMode]; break;
      case MENU_BAND:     v = bands[bandIdx].bandName; break;
      case MENU_VOLUME:   sprintf(text, "%d", volume); break;
      case MENU_VFO:      sprintf(text, "VFO %c active", 'A' + vfoIdx); break;
      case MENU_STEP:     v = getCurrentStep()->desc; break;
      case MENU_SEEK:     v = seekMode()==SEEK_SCHEDULE? "Schedule mode" : "Rotate to seek up/down"; break;
      case MENU_SCAN:     v = "Plot signal around the frequency"; break;
      case MENU_AUTOSTORE: v = "Fill memories from this band"; break;
      case MENU_ETM:      v = "Easy tuning: scan, then step"; break;
      case MENU_MONITOR:  v = "Waterfall of the whole band"; break;
      case MENU_ONAIR:    v = "Stations on now (press: follow)"; break;
      case MENU_DISCOVER: v = "Auto-tour the stations on air"; break;
      case MENU_PROPAGATION: if(propagation.valid) sprintf(text, "SFI %u  Kp %.1f", propagation.sfi, propagation.kp); else v = "Band conditions (needs Wi-Fi)"; break;
      case MENU_GREYLINE: v = "World map with day and night"; break;
      case MENU_LOGIT:    sprintf(text, "Save to DX log (%d entries)", dxLogCount()); break;
      case MENU_MEMORY:
      {
        uint8_t bestHour, avg, nowAvg;
        int slot = currentMemorySlot();
        if(slot >= 0 && historyBest(slot, &bestHour, &avg, &nowAvg))
          sprintf(text, "Best heard around %02u:00 (avg %u)", bestHour, avg);
        else
        {
          int used = 0;
          for(int i=0 ; i<getTotalMemories() ; i++) if(getMemory(i).freq) used++;
          sprintf(text, "%d of %d slots used", used, getTotalMemories());
        }
        break;
      }
      case MENU_SOUND:    v = soundDesc[soundIdx]; break;
      case MENU_FAVS:     sprintf(text, "%d favourites", favCount()); break;
      case MENU_SQUELCH:  v = currentSquelch[currentMode]? "On" : "Off"; break;
      case MENU_BW:       v = getCurrentBandwidth()->desc; break;
      case MENU_AGC_ATT:  if(!agcNdx && !agcIdx) v = "AGC on"; else sprintf(text, "Attenuator %d", agcNdx); break;
      case MENU_AVC:      if(currentMode==FM) v = "n/a in FM"; else sprintf(text, "%d dB", isSSB()? SsbAvcIdx : AmAvcIdx); break;
      case MENU_SOFTMUTE: if(currentMode==FM) v = "n/a in FM"; else sprintf(text, "%d", isSSB()? SsbSoftMuteIdx : AmSoftMuteIdx); break;
      case MENU_SETTINGS: sprintf(text, "Region: %s", regions[regionIdx].name); break;
    }
  }
  else if(currentCmd == CMD_SETTINGS)
  {
    switch(settingsIdx)
    {
      case MENU_REGION:     v = regions[regionIdx].name; break;
      case MENU_PRESETS:    sprintf(text, "%d city lists", presetVisibleCount()); break;
      case MENU_MENUSTYLE:  v = simpleMenu? "Simple" : "Full"; break;
      case MENU_SEEKSENS:   v = seekSensDesc[seekSensIdx]; break;
      case MENU_ALARM:      if(alarmOn) sprintf(text, "%02u:%02u%s%u", alarmMinutes / 60, alarmMinutes % 60, alarmSlot? "  Mem " : "", alarmSlot); else v = "Off"; break;
      case MENU_NIGHTTHEME:
      {
        int rise, set;
        if(!nightThemeIdx) v = sunLocatorValid()? "Off" : "Off (set locator on web Config)";
        else if(sunTimesUTC(&rise, &set))
        {
          int off = getCurrentUTCOffset() * 15;
          rise = (rise + off + 1440) % 1440; set = (set + off + 1440) % 1440;
          sprintf(text, "%s  rise %02d:%02d set %02d:%02d", theme[nightThemeIdx - 1].name, rise / 60, rise % 60, set / 60, set % 60);
        }
        else sprintf(text, "%s (needs locator and clock)", theme[nightThemeIdx - 1].name);
        break;
      }
      case MENU_BANK:       v = bankName(bankIdx); break;
      case MENU_BRIGHTNESS: sprintf(text, "%d", currentBrt); break;
      case MENU_DATETIME:   v = clockAvailable()? clockGet() : "Clock not set"; break;
      case MENU_UTCOFFSET:  v = getCurrentUTCOffsetName(); break;
      case MENU_CLOCK:      v = clockModeDesc[clockModeIdx]; break;
      case MENU_SLEEP:      if(currentSleep) sprintf(text, "%d s", currentSleep); else v = "Off"; break;
      case MENU_SLEEPMODE:  v = sleepModeDesc[sleepModeIdx]; break;
      case MENU_OFFTIMER:   if(offTimerMinutes) sprintf(text, "%d min", offTimerMinutes); else v = "Off"; break;
      case MENU_THEME:      v = TH.name; break;
      case MENU_UI:         v = uiLayoutDesc[uiLayoutIdx]; break;
      case MENU_INVERT:     v = displayInvert? "On" : "Off"; break;
      case MENU_ZOOM:       v = zoomMenu? "On" : "Off"; break;
      case MENU_SCROLL:     v = scrollDirection>0? "Normal" : "Reversed"; break;
      case MENU_TUNEACCEL:  v = tuneAccel? "On" : "Off"; break;
      case MENU_BATTERY:    v = battPercent? "Percent" : "Voltage"; break;
      case MENU_RDS:        v = rdsMode[rdsModeIdx].desc; break;
      case MENU_RDSAF:      v = rdsAfFollow? "On: follow alternative freqs" : "Off"; break;
      case MENU_NIGHTBRT:   sprintf(text, "%u", nightBrt); break;
      case MENU_LOWBATT:    v = lowBattShutdown? "On: shut down when empty" : "Off"; break;
      case MENU_FOLLOWMODE: v = followAutoTune? "Tune when a followed station starts" : "Notify only"; break;
      case MENU_FOLLOWS:    sprintf(text, "%u followed (press: remove)", followCount); break;
      case MENU_WEATHER:    if(!weatherOn) v = "Off"; else if(!weatherLine(text, sizeof(text))) v = "On (needs locator and Wi-Fi)"; break;
      case MENU_FM_STEREO:  v = fmStereoDesc[fmStereoIdx]; break;
      case MENU_FM_REGION:  v = fmRegions[FmRegionIdx].desc; break;
      case MENU_CALIBRATION: v = isSSB()? "SSB offset" : "SSB modes only"; break;
      case MENU_DSP_PATCHES: v = "AM/SSB patch set"; break;
      case MENU_LOADEIBI:   v = eibiAvailable()? "Schedule loaded" : "Not loaded (needs Wi-Fi)"; break;
      case MENU_UPDATEFW:   v = "Check or install over Wi-Fi"; break;
      case MENU_USBMODE:    v = usbModeDesc[usbModeIdx]; break;
      case MENU_TCPMODE:    v = tcpModeDesc[tcpModeIdx]; break;
      case MENU_BLEMODE:    v = bleModeDesc[bleModeIdx]; break;
      case MENU_WIFIMODE:   v = wifiModeDesc[wifiModeIdx]; break;
      case MENU_TOUR:       v = "How to use NOVAATS"; break;
      case MENU_ABOUT:      v = getVersion(true); break;
    }
  }
  else return(false);

  if(!v) v = text;
  if(!*v) return(false);

  spr.setTextDatum(TC_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(v, x, y + 8, FONT_SMALL);
  return(true);
}

//
// Draw side bar (menu or information)
//
void drawSideBar(uint16_t cmd, int x, int y, int sx)
{
  if(sleepOn()) return;

  switch(cmd)
  {
    case CMD_MENU:       drawMenu(x, y, sx);       break;
    case CMD_SETTINGS:   drawSettings(x, y, sx);   break;
    case CMD_MODE:       drawMode(x, y, sx);       break;
    case CMD_STEP:       drawStep(x, y, sx);       break;
    case CMD_SEEK:       drawSeek(x, y, sx);       break;
    case CMD_SCAN:       drawScan(x, y, sx);       break;
    case CMD_BAND:       drawBand(x, y, sx);       break;
    case CMD_BANDWIDTH:  drawBandwidth(x, y, sx);  break;
    case CMD_THEME:      drawTheme(x, y, sx);      break;
    case CMD_REGION:     drawRegion(x, y, sx);     break;
    case CMD_PRESETS:    drawPresets(x, y, sx);    break;
    case CMD_CLOCKMODE:  drawClockMode(x, y, sx);  break;
    case CMD_SOUND:      drawSound(x, y, sx);      break;
    case CMD_SEEKSENS:   drawSeekSens(x, y, sx);   break;
    case CMD_BANK:       drawBank(x, y, sx);       break;
    case CMD_ETM:        drawEtm(x, y, sx);        break;
    case CMD_ALARM:      drawAlarm(x, y, sx);      break;
    case CMD_NIGHTTHEME: drawNightTheme(x, y, sx); break;
    case CMD_NIGHTBRT:   drawNightBrt(x, y, sx);   break;
    case CMD_RDSAF:      drawToggle(MENU_RDSAF, rdsAfFollow, x, y, sx); break;
    case CMD_LOWBATT:    drawToggle(MENU_LOWBATT, lowBattShutdown, x, y, sx); break;
    case CMD_FAVS:       drawFavs(x, y, sx);       break;
    case CMD_DISCOVER:   drawDiscover(x, y, sx);   break;
    case CMD_FOLLOWS:    drawFollows(x, y, sx);    break;
    case CMD_FOLLOWMODE: drawToggle(MENU_FOLLOWMODE, followAutoTune, x, y, sx); break;
    case CMD_WEATHER:    drawToggle(MENU_WEATHER, weatherOn, x, y, sx); break;
    case CMD_MENUSTYLE:  drawMenuStyle(x, y, sx);  break;
    case CMD_TUNEACCEL:  drawToggle(MENU_TUNEACCEL, tuneAccel, x, y, sx); break;
    case CMD_BATTERY:    drawToggle(MENU_BATTERY, battPercent, x, y, sx); break;
    case CMD_INVERT:     drawToggle(MENU_INVERT, displayInvert, x, y, sx); break;
    case CMD_UI:         drawUILayout(x, y, sx);   break;
    case CMD_VOLUME:     drawVolume(x, y, sx);     break;
    case CMD_AGC:        drawAgc(x, y, sx);        break;
    case CMD_SOFTMUTE:   drawSoftMuteMaxAtt(x, y, sx);break;
    case CMD_CAL:        drawCal(x, y, sx);        break;
    case CMD_AVC:        drawAvc(x, y, sx);        break;
    case CMD_FM_REGION:  drawFmRegion(x, y, sx);   break;
    case CMD_FM_STEREO:  drawFmStereo(x, y, sx);   break;
    case CMD_DSP_PATCHES: drawDspPatches(x, y, sx); break;
    case CMD_BRT:        drawBrt(x, y, sx);        break;
    case CMD_RDS:        drawRDSMode(x, y, sx);    break;
    case CMD_MEMORY:     drawMemory(x, y, sx);     break;
    case CMD_OFFTIMER:   drawOffTimer(x, y, sx);   break;
    case CMD_SLEEP:      drawSleep(x, y, sx);      break;
    case CMD_SLEEPMODE:  drawSleepMode(x, y, sx);  break;
    case CMD_USBMODE:    drawUSBMode(x, y, sx);    break;
    case CMD_TCPMODE:    drawTCPMode(x, y, sx);    break;
    case CMD_BLEMODE:    drawBleMode(x, y, sx);    break;
    case CMD_WIFIMODE:   drawWiFiMode(x, y, sx);   break;
    case CMD_UPDATEFW:   drawUpdateFW(x, y, sx);   break;
    case CMD_ZOOM:       drawZoom(x, y, sx);       break;
    case CMD_SCROLL:     drawScrollDir(x, y, sx);  break;
    case CMD_UTCOFFSET:  drawUTCOffset(x, y, sx);  break;
    case CMD_DATETIME:   drawDateTime(x, y, sx);   break;
    case CMD_SQUELCH:    drawSquelch(x, y, sx);    break;
    default:             drawInfo(x, y, sx);       break;
  }
}
