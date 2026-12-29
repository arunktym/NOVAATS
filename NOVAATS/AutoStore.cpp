#include "Common.h"
#include "AutoStore.h"
#include "Menu.h"
#include "Memories.h"
#include "Storage.h"
#include "Utils.h"
#include "Draw.h"

// The seek consumes a cancel request, so remember it to end the whole scan too
static bool scanAborted = false;

static bool scanAbort()
{
  if(consumeAbortPending()) scanAborted = true;
  return(scanAborted);
}

// Declared in the main sketch
bool consumeAbortPending();
void showFrequencySeek(uint16_t freq);
bool updateFrequency(int64_t newFreq, bool wrap);
extern bool audioClamp;

// Find the next free memory slot at or after the given one, or -1
static int autoStoreFreeSlot(int from)
{
  for(int i=from ; i<getTotalMemories() ; i++)
    if(!getMemory(i).freq) return(i);
  return(-1);
}

// True if the frequency is already stored for this band
static bool autoStoreKnown(uint32_t freq)
{
  for(int i=0 ; i<getTotalMemories() ; i++)
  {
    const Memory m = getMemory(i);
    if(m.freq==freq && m.band==bandIdx) return(true);
  }
  return(false);
}

int autoStoreRun()
{
  // SSB has no reliable carrier to seek on
  if(isSSB()) return(0);

  const Band *band = getCurrentBand();
  int stored = 0;
  int slot = autoStoreFreeSlot(0);
  if(slot<0) return(0);

  // Silence the audio during the run
  const uint32_t startFreq = currentFrequency;
  muteOn(MUTE_TEMP, true, !audioClamp);

  // Start just above the band's lower edge so the first seek lands on the first station
  updateFrequency(band->minimumFreq, false);
  uint32_t lastFreq = currentFrequency;
  clearStationInfo();
  rssi = snr = 0;
  seekStop = scanAborted = false;

  // One pass through the band: stop once the seek wraps around
  for(int guard=0 ; guard<200 && slot>=0 ; guard++)
  {
    if(scanAbort()) break;

    rx.seekStationProgress(showFrequencySeek, scanAbort, 1);
    if(scanAborted) break;
    // A seek that ends at the band edge or times out has not found a station
    const bool found = rx.getStatusValid() && !rx.getBandLimit();
    uint32_t freq = freqToHz(rx.getFrequency(), currentMode);

    // Band edge, wrapped around or stuck: done
    if(!found || freq<=lastFreq) break;
    lastFreq = freq;

    if(!autoStoreKnown(freq))
    {
      Memory memory = {};
      memory.freq = freq;
      memory.band = bandIdx;
      memory.mode = currentMode;
      setMemory(slot, memory);
      stored++;
      slot = autoStoreFreeSlot(slot + 1);
    }
  }

  // Return to the frequency that was tuned before the scan
  updateFrequency(startFreq, false);
  clearStationInfo();
  identifyFrequency(currentFrequency);
  if(stored) prefsRequestSave(SAVE_MEMORIES, true);

  muteOn(MUTE_TEMP, false, !audioClamp);
  return(stored);
}

//
// ETM: temporary station list for quick stepping
//
#define ETM_MAX 200
static uint32_t *etmList = nullptr;
static int etmTotal = 0;
static int etmCur = 0;
static uint8_t etmBand = 255;

int etmCount() { return(etmBand == bandIdx? etmTotal : 0); }
int etmIndex() { return(etmCur); }

int etmScan()
{
  if(isSSB()) return(0);
  if(!etmList) etmList = static_cast<uint32_t *>(ps_malloc(ETM_MAX * sizeof(uint32_t)));
  if(!etmList) return(0);

  etmTotal = 0;
  etmCur = 0;
  etmBand = bandIdx;

  const Band *band = getCurrentBand();
  const uint32_t startFreq = currentFrequency;
  muteOn(MUTE_TEMP, true, !audioClamp);
  updateFrequency(band->minimumFreq, false);
  uint32_t lastFreq = currentFrequency;
  clearStationInfo();
  rssi = snr = 0;
  seekStop = scanAborted = false;

  for(int guard=0 ; guard<ETM_MAX ; guard++)
  {
    if(scanAbort()) break;
    rx.seekStationProgress(showFrequencySeek, scanAbort, 1);
    if(scanAborted) break;
    const bool found = rx.getStatusValid() && !rx.getBandLimit();
    uint32_t freq = freqToHz(rx.getFrequency(), currentMode);
    if(!found || freq<=lastFreq) break;
    lastFreq = freq;
    etmList[etmTotal++] = freq;
  }

  // Start on the first station, or return to where we were if none was found
  if(etmTotal) updateFrequency(etmList[0], false);
  else updateFrequency(startFreq, false);
  clearStationInfo();
  identifyFrequency(currentFrequency);
  muteOn(MUTE_TEMP, false, !audioClamp);
  return(etmTotal);
}

bool etmStep(int16_t enc)
{
  if(!etmCount()) return(false);
  etmCur = (etmCur + enc) % etmTotal;
  if(etmCur < 0) etmCur += etmTotal;
  updateFrequency(etmList[etmCur], false);
  clearStationInfo();
  identifyFrequency(currentFrequency);
  return(true);
}
