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

// One station found by a scan
struct ScanHit
{
  uint32_t freq;
  uint8_t rssi, snr;
  char name[10];
};

#define AUTOSTORE_MAX 99

// Look at a found frequency a second time. Interference often trips the seek for
// a moment; a station is still there shortly afterwards.
static bool scanConfirm(uint8_t *rssiOut, uint8_t *snrOut)
{
  uint8_t rssiMin, snrMin;
  getSeekThresholds(&rssiMin, &snrMin);
  delay(120);
  rx.getCurrentReceivedSignalQuality();
  uint8_t r = rx.getCurrentRSSI(), n = rx.getCurrentSNR();
  if(rssiOut) *rssiOut = r;
  if(snrOut) *snrOut = n;
  // Allow a little fading between the two looks
  return(r + 3 >= rssiMin && n + 1 >= snrMin);
}

// Wait briefly for the RDS station name of the FM station that is tuned
static void scanRdsName(char *name, size_t size)
{
  name[0] = '\0';
  if(currentMode != FM || !(getRDSMode() & RDS_PS)) return;

  char last[9] = "";
  rx.clearRdsStationName();
  uint32_t started = millis();
  while(millis() - started < 1800)
  {
    if(scanAbort()) return;
    delay(90);
    rx.getRdsStatus();
    if(!rx.getRdsReceived() || !rx.getRdsSync() || !rx.getNumRdsFifoUsed()) continue;
    const char *ps = rx.getRdsStationName();
    if(!ps) continue;

    // The name arrives two characters at a time: wait until all eight are printable
    char text[9];
    bool complete = true;
    for(int i=0 ; i<8 ; i++)
    {
      unsigned char c = ps[i];
      if(c < 0x20 || c > 0x7e) { complete = false; break; }
      text[i] = c;
    }
    if(!complete) continue;
    text[8] = '\0';

    // Accept a name once it has been seen twice in a row
    if(!strcmp(text, last))
    {
      int len = 8;
      while(len > 0 && text[len - 1] == ' ') len--;
      int start = 0;
      while(start < len && text[start] == ' ') start++;
      snprintf(name, size, "%.*s", len - start, text + start);
      return;
    }
    strcpy(last, text);
  }
}

int autoStoreRun()
{
  // SSB has no reliable carrier to seek on
  if(isSSB()) return(0);

  const Band *band = getCurrentBand();
  int freeSlots = 0;
  for(int i=0 ; i<getTotalMemories() ; i++) if(!getMemory(i).freq) freeSlots++;
  if(!freeSlots) return(0);

  static ScanHit *hits = nullptr;
  if(!hits) hits = static_cast<ScanHit *>(ps_malloc(AUTOSTORE_MAX * sizeof(ScanHit)));
  if(!hits) return(0);
  int count = 0;

  // Silence the audio during the run
  const uint32_t startFreq = currentFrequency;
  muteOn(MUTE_TEMP, true, !audioClamp);

  // Start just above the band's lower edge so the first seek lands on the first station
  updateFrequency(band->minimumFreq, false);
  uint32_t lastFreq = currentFrequency;
  clearStationInfo();
  rssi = snr = 0;
  seekStop = scanAborted = false;

  // One pass through the band: stop once the seek reaches the band edge
  for(int guard=0 ; guard<200 && count<AUTOSTORE_MAX ; guard++)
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

    if(autoStoreKnown(freq)) continue;

    ScanHit hit = {};
    hit.freq = freq;
    if(!scanConfirm(&hit.rssi, &hit.snr)) continue;
    scanRdsName(hit.name, sizeof(hit.name));
    if(scanAborted) break;
    hits[count++] = hit;
  }

  // With more stations than free slots, keep the strongest ones
  while(count > freeSlots)
  {
    int weakest = 0;
    for(int i=1 ; i<count ; i++)
      if(hits[i].snr < hits[weakest].snr || (hits[i].snr == hits[weakest].snr && hits[i].rssi < hits[weakest].rssi))
        weakest = i;
    for(int i=weakest ; i<count-1 ; i++) hits[i] = hits[i + 1];
    count--;
  }

  // Store in frequency order
  int slot = autoStoreFreeSlot(0);
  int stored = 0;
  for(int i=0 ; i<count && slot>=0 ; i++)
  {
    Memory memory = {};
    memory.freq = hits[i].freq;
    memory.band = bandIdx;
    memory.mode = currentMode;
    strncpy(memory.name, hits[i].name, sizeof(memory.name) - 1);
    setMemory(slot, memory);
    stored++;
    slot = autoStoreFreeSlot(slot + 1);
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
    if(!scanConfirm(nullptr, nullptr)) continue;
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
