#include "Common.h"
#include "Region.h"
#include "Menu.h"
#include "Storage.h"
#include "Utils.h"

//
// Region profiles. "World" keeps the original wide-open defaults.
//
const Region regions[] =
{
  //  name            code   fmMin     fmMax      fmDef     fs  mwMin    mwMax    mwDef    ms  de  rds  tz
  { "World",         "WLD", 64000000, 108000000, 103900000, 2, 495000, 1701000,  783000, 2, 0, 0, "UTC+0"     },
  { "Australia",     "AU",  87500000, 108000000, 100000000, 2, 531000, 1701000,  774000, 2, 0, 6, "AEST/AEDT" },
  { "New Zealand",   "NZ",  87500000, 108000000, 100000000, 2, 531000, 1701000, 1080000, 2, 0, 6, "NZST/NZDT" },
  { "UK & Ireland",  "UK",  87500000, 108000000,  97700000, 2, 531000, 1602000,  909000, 2, 0, 6, "GMT/BST"   },
  { "Europe",        "EU",  87500000, 108000000, 100000000, 2, 531000, 1602000, 1000000, 2, 0, 6, "CET/CEST"  },
  { "USA",           "US",  87500000, 108000000, 100300000, 3, 530000, 1700000, 1010000, 3, 1, 7, "ET/EDT"    },
  { "Canada",        "CA",  87500000, 108000000,  99100000, 3, 530000, 1700000, 1010000, 3, 1, 7, "ET/EDT"    },
  { "Japan",         "JP",  76000000,  95000000,  82500000, 2, 531000, 1602000,  594000, 2, 0, 8, "UTC+9"     },
  { "India",         "IN",  87500000, 108000000,  98300000, 2, 531000, 1602000, 1044000, 2, 0, 6, "UTC+5:30"  },
  { "South Africa",  "ZA",  87500000, 108000000, 100000000, 2, 531000, 1602000,  702000, 2, 0, 6, "UTC+2"     },
  { "Brazil",        "BR",  76000000, 108000000, 100000000, 2, 530000, 1700000, 1000000, 3, 1, 7, "UTC-3"     },
};

uint8_t regionIdx = 0;
bool regionSetupPending = false;

int getTotalRegions() { return(ITEM_COUNT(regions)); }

int regionFind(const char *name)
{
  for(int i=0 ; i<getTotalRegions() ; i++)
    if(!strcmp(regions[i].name, name)) return(i);
  return(-1);
}

static int regionFindUTCOffset(const char *desc)
{
  for(int i=0 ; i<getTotalUTCOffsets() ; i++)
    if(!strcmp(utcOffsets[i].desc, desc)) return(i);
  return(-1);
}

// Keep a band's current frequency inside new limits
static void regionClampBand(Band *band)
{
  if(band->currentFreq < band->minimumFreq) band->currentFreq = band->minimumFreq;
  if(band->currentFreq > band->maximumFreq) band->currentFreq = band->maximumFreq;
}

static void regionSetLimits(const Region &r)
{
  Band *fm = &bands[BAND_FM];
  Band *mw = &bands[BAND_MW];

  fm->minimumFreq = r.fmMin;
  fm->maximumFreq = r.fmMax;
  mw->minimumFreq = r.mwMin;
  mw->maximumFreq = r.mwMax;
  regionClampBand(fm);
  regionClampBand(mw);
}

void regionRestore()
{
  if(regionIdx>=getTotalRegions()) regionIdx = 0;
  regionSetLimits(regions[regionIdx]);
}

void regionApply(uint8_t idx, bool setDefaults)
{
  if(idx>=getTotalRegions()) idx = 0;
  const Region &r = regions[idx];
  regionIdx = idx;

  Band *fm = &bands[BAND_FM];
  Band *mw = &bands[BAND_MW];
  regionSetLimits(r);

  if(setDefaults)
  {
    fm->currentFreq    = r.fmDefault;
    fm->currentStepIdx = r.fmStepIdx;
    mw->currentFreq    = r.mwDefault;
    mw->currentStepIdx = r.mwStepIdx;
    FmRegionIdx = r.fmRegionIdx;
    rdsModeIdx  = r.rdsModeIdx;

    int tz = regionFindUTCOffset(r.utcDesc);
    if(tz>=0) utcOffsetIdx = tz;
  }

  regionClampBand(fm);
  regionClampBand(mw);

  // Re-tune if we are sitting on one of the affected bands
  if(bandIdx==BAND_FM || bandIdx==BAND_MW) selectBand(bandIdx);

  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
}
