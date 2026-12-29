#include "Common.h"
#include "Monitor.h"
#include "Menu.h"
#include "Themes.h"
#include "Utils.h"
#include "Draw.h"

#define MON_COLS   160
#define MON_ROWS    96
#define MON_TOP     60   // First waterfall row on screen
#define MON_GRAPH_Y 22   // Top of the max-hold graph
#define MON_GRAPH_H 34

bool consumeAbortPending();

static uint8_t *waterfall = nullptr;   // MON_ROWS x MON_COLS, newest row first
static uint8_t peak[MON_COLS];

// Map RSSI (0..~70 dBuV) to a blue-green-yellow-red colour
static uint16_t monitorColor(uint8_t rssi)
{
  int v = min(rssi * 4, 255);
  uint8_t r, g, b;
  if(v < 64)       { r = 0;             g = v * 2;           b = 96 + v * 2; }
  else if(v < 128) { r = 0;             g = 128 + (v - 64) * 2; b = 224 - (v - 64) * 3; }
  else if(v < 192) { r = (v - 128) * 4; g = 255;             b = 0; }
  else             { r = 255;           g = 255 - (v - 192) * 4; b = 0; }
  return(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

static void monitorDraw(const Band *band, int sweeps, uint32_t markerFreq)
{
  char text[40];
  spr.fillSprite(TH.bg);

  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString("Band monitor", 0, 0, FONT_LARGE);
  snprintf(text, sizeof(text), "%s  sweep %d  click to exit", band->bandName, sweeps);
  spr.setTextDatum(TR_DATUM);
  spr.drawString(text, DISPLAY_WIDTH - 2, 6, FONT_SMALL);

  // Max-hold graph
  for(int c=0 ; c<MON_COLS ; c++)
  {
    int h = min((int)peak[c] * MON_GRAPH_H / 64, MON_GRAPH_H);
    if(h) spr.drawFastVLine(c * 2, MON_GRAPH_Y + MON_GRAPH_H - h, h, TH.scan_rssi);
  }
  spr.drawFastHLine(0, MON_GRAPH_Y + MON_GRAPH_H, DISPLAY_WIDTH, TH.scale_line);

  // Waterfall
  for(int r=0 ; r<MON_ROWS ; r++)
    for(int c=0 ; c<MON_COLS ; c++)
    {
      uint8_t v = waterfall[r * MON_COLS + c];
      if(v) spr.drawFastHLine(c * 2, MON_TOP + r, 2, monitorColor(v));
    }

  // Frequency labels
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.scale_text);
  if(band->bandMode == FM) snprintf(text, sizeof(text), "%.1f", band->minimumFreq / 1000000.0);
  else snprintf(text, sizeof(text), "%lu", (unsigned long)(band->minimumFreq / 1000));
  spr.drawString(text, 0, DISPLAY_HEIGHT - 13, FONT_SMALL);
  spr.setTextDatum(TR_DATUM);
  if(band->bandMode == FM) snprintf(text, sizeof(text), "%.1f MHz", band->maximumFreq / 1000000.0);
  else snprintf(text, sizeof(text), "%lu kHz", (unsigned long)(band->maximumFreq / 1000));
  spr.drawString(text, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 13, FONT_SMALL);

  // Marker for the frequency we were tuned to
  int mx = (int)((uint64_t)(markerFreq - band->minimumFreq) * (DISPLAY_WIDTH - 1) / (band->maximumFreq - band->minimumFreq));
  spr.fillTriangle(mx - 4, MON_GRAPH_Y - 2, mx + 4, MON_GRAPH_Y - 2, mx, MON_GRAPH_Y + 4, TH.scale_pointer);

  spr.pushSprite(0, 0);
}

void monitorRun()
{
  if(isSSB()) { statusShow("Band monitor", "FM and AM only"); return; }
  if(!waterfall) waterfall = static_cast<uint8_t *>(ps_malloc(MON_ROWS * MON_COLS));
  if(!waterfall) return;
  memset(waterfall, 0, MON_ROWS * MON_COLS);
  memset(peak, 0, sizeof(peak));

  const Band *band = getCurrentBand();
  uint32_t startFreq = currentFrequency;
  uint32_t step = (band->maximumFreq - band->minimumFreq) / (MON_COLS - 1);
  uint32_t unit = currentMode == FM? 10000 : 1000;
  step = max(step - step % unit, unit);

  muteOn(MUTE_TEMP, true, !audioClamp);
  rx.setMaxDelaySetFrequency(currentMode == FM? 30 : 40);
  seekStop = false;
  int sweeps = 0;
  bool abort = false;

  while(!abort)
  {
    // Shift the waterfall down one row
    memmove(waterfall + MON_COLS, waterfall, (MON_ROWS - 1) * MON_COLS);
    memset(waterfall, 0, MON_COLS);

    for(int c=0 ; c<MON_COLS && !abort ; c++)
    {
      uint32_t freq = band->minimumFreq + (uint32_t)c * step;
      if(freq > band->maximumFreq) break;
      rx.setFrequency(freqFromHz(freq, currentMode));
      // Wait for the tuner, briefly
      for(int w=0 ; w<10 ; w++)
      {
        rx.getStatus(0, 0);
        if(rx.getTuneCompleteTriggered()) break;
        delay(2);
      }
      rx.getCurrentReceivedSignalQuality();
      uint8_t v = rx.getCurrentRSSI();
      waterfall[c] = v;
      peak[c] = max(peak[c], v);
      if((c & 15) == 15) abort = consumeAbortPending();
    }
    sweeps++;
    monitorDraw(band, sweeps, startFreq);
    abort |= consumeAbortPending();
  }

  // Restore
  rx.setMaxDelaySetFrequency(currentMode == FM? 60 : 80);
  updateFrequency(startFreq, false);
  clearStationInfo();
  identifyFrequency(currentFrequency);
  rssi = snr = 0;
  muteOn(MUTE_TEMP, false, !audioClamp);
}
