#include "Common.h"
#include "AutoStore.h"
#include "Menu.h"
#include "Memories.h"
#include "Storage.h"
#include "Utils.h"
#include "Draw.h"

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
  muteOn(MUTE_TEMP, true, !audioClamp);

  // Start just above the band's lower edge so the first seek lands on the first station
  updateFrequency(band->minimumFreq, false);
  uint32_t lastFreq = currentFrequency;
  clearStationInfo();
  rssi = snr = 0;
  seekStop = false;

  // One pass through the band: stop once the seek wraps around
  for(int guard=0 ; guard<200 && slot>=0 ; guard++)
  {
    if(consumeAbortPending()) break;

    rx.seekStationProgress(showFrequencySeek, consumeAbortPending, 1);
    uint32_t freq = freqToHz(rx.getFrequency(), currentMode);

    // Wrapped around or stuck: done
    if(freq<=lastFreq) break;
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

  updateFrequency(freqToHz(rx.getFrequency(), currentMode), true);
  clearStationInfo();
  identifyFrequency(currentFrequency);
  if(stored) prefsRequestSave(SAVE_MEMORIES, true);

  muteOn(MUTE_TEMP, false, !audioClamp);
  return(stored);
}
