#include "Common.h"
#include "Propagation.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Sun.h"
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <WiFi.h>

extern const uint8_t caBundleStart[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t caBundleEnd[] asm("_binary_x509_crt_bundle_end");

Propagation propagation = { false, 0, 0, 0, "" };

static const char *fluxUrl = "https://services.swpc.noaa.gov/products/summary/10cm-flux.json";
static const char *kpUrl   = "https://services.swpc.noaa.gov/products/noaa-planetary-k-index.json";

static bool httpsGet(const char *url, String &body)
{
  NetworkClientSecure client;
  client.setCACertBundle(caBundleStart, caBundleEnd - caBundleStart);
  client.setHandshakeTimeout(10);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(8000);
  http.setUserAgent(getUserAgent());
  if(!http.begin(client, url)) return(false);
  int code = http.GET();
  if(code == HTTP_CODE_OK) body = http.getString();
  http.end();
  return(code == HTTP_CODE_OK);
}

// Extract a quoted or bare value following "key":
static String jsonValue(const String &body, const char *key, int from = 0)
{
  String needle = String("\"") + key + "\"";
  int i = body.indexOf(needle, from);
  if(i < 0) return("");
  i = body.indexOf(':', i);
  if(i < 0) return("");
  i++;
  while(i < (int)body.length() && (body[i] == ' ' || body[i] == '"')) i++;
  int j = i;
  while(j < (int)body.length() && body[j] != '"' && body[j] != ',' && body[j] != '}') j++;
  return(body.substring(i, j));
}

bool propagationFetch()
{
  if(getWiFiStatus() < 2) return(false);
  String body;

  // NOAA has published this file with "Flux"/"TimeStamp" and with "flux"/"time_tag" keys
  if(!httpsGet(fluxUrl, body)) return(false);
  String fluxText = jsonValue(body, "Flux");
  if(!fluxText.length()) fluxText = jsonValue(body, "flux");
  String stamp = jsonValue(body, "TimeStamp");
  if(!stamp.length()) stamp = jsonValue(body, "time_tag");
  int flux = fluxText.toInt();
  if(flux < 50 || flux > 400) return(false);

  // The K index file is a list of rows; the last row holds the latest value.
  // Rows are objects with a "Kp" key, or (older format) arrays with Kp second.
  if(!httpsGet(kpUrl, body)) return(false);
  String kpText;
  int key = body.lastIndexOf("\"Kp\":");
  if(key >= 0) kpText = jsonValue(body, "Kp", key);
  else
  {
    int last = body.lastIndexOf('[');
    if(last < 0) return(false);
    int c1 = body.indexOf(',', last);
    int c2 = c1 < 0? -1 : body.indexOf(',', c1 + 1);
    if(c1 < 0 || c2 < 0) return(false);
    kpText = body.substring(c1 + 1, c2);
    kpText.replace("\"", "");
  }
  kpText.trim();
  if(!kpText.length() || !isDigit(kpText[0])) return(false);
  float kp = kpText.toFloat();
  if(kp < 0 || kp > 9) return(false);

  propagation.sfi = flux;
  propagation.kp = kp;
  propagation.valid = true;
  propagation.fetchedAt = millis();
  strncpy(propagation.timestamp, stamp.c_str(), sizeof(propagation.timestamp) - 1);
  return(true);
}

// A simple, widely used rule of thumb: higher flux opens the high bands by day,
// the low bands work at night, and a disturbed geomagnetic field hurts everything.
uint8_t propagationRating(uint8_t band, bool night)
{
  if(!propagation.valid) return(0);
  int sfi = propagation.sfi;
  float kp = propagation.kp;
  int r;

  switch(band)
  {
    case 80: case 40: r = night? 3 : 1; break;
    case 30:          r = night? 3 : 2; break;
    case 20:          r = sfi >= 100? 3 : sfi >= 80? 2 : 1; if(night && sfi < 110) r--; break;
    case 17: case 15: r = sfi >= 120? 3 : sfi >= 95? 2 : 1; if(night) r -= 2; break;
    case 12: case 10: r = sfi >= 150? 3 : sfi >= 115? 2 : sfi >= 90? 1 : 0; if(night) r -= 3; break;
    default: r = 1;
  }
  if(kp >= 7) r -= 3; else if(kp >= 5) r -= 2; else if(kp >= 4) r -= 1;
  return(r < 0? 0 : r > 3? 3 : r);
}

const char *propagationRatingName(uint8_t rating)
{
  static const char *const names[] = { "Closed", "Poor", "Fair", "Good" };
  return(names[rating > 3? 3 : rating]);
}

void drawPropagation()
{
  char text[48];
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString("HF conditions", 0, 0, FONT_LARGE);

  if(!propagation.valid)
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TH.text);
    spr.drawString(getWiFiStatus() < 2? "Connect Wi-Fi to fetch space weather" : "Fetching...", DISPLAY_WIDTH / 2, 80, FONT_SMALL);
    spr.setTextColor(TH.text_muted);
    spr.drawString("Click to close", DISPLAY_WIDTH / 2, 150, FONT_SMALL);
    spr.pushSprite(0, 0);
    return;
  }

  bool night = sunLocatorValid()? sunIsNight() : false;
  uint8_t h = 12; clockGetHM(&h, nullptr);
  if(!sunLocatorValid()) night = ((h + getCurrentUTCOffset() / 4 + 24) % 24) < 6 || ((h + getCurrentUTCOffset() / 4 + 24) % 24) >= 18;

  snprintf(text, sizeof(text), "SFI %u   Kp %.1f   %s", propagation.sfi, propagation.kp, night? "night" : "day");
  spr.setTextDatum(TR_DATUM);
  spr.drawString(text, DISPLAY_WIDTH - 2, 6, FONT_SMALL);

  static const uint8_t bandsM[] = { 80, 40, 30, 20, 17, 15, 12, 10 };
  static const char *const bandFreq[] = { "3.5", "7", "10", "14", "18", "21", "24", "28" };
  const uint16_t colors[] = { TH.text_muted, TH.text_warn, TH.freq_hl_sel, TH.smeter_bar };

  for(int i=0 ; i<8 ; i++)
  {
    int col = i % 2, row = i / 2;
    int x = 4 + col * 160, y = 32 + row * 26;
    uint8_t r = propagationRating(bandsM[i], night);
    // Two columns of 160 pixels: label, three bars and the rating word must fit in each
    snprintf(text, sizeof(text), "%2um  %s", bandsM[i], bandFreq[i]);
    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(TH.text);
    spr.drawString(text, x, y, FONT_SMALL);
    // Rating bar and word
    for(int b=0 ; b<3 ; b++)
      spr.fillRoundRect(x + 62 + b * 14, y + 3, 11, 10, 2, b < r? colors[r] : TH.scale_line);
    spr.setTextColor(colors[r]);
    spr.drawString(propagationRatingName(r), x + 106, y, FONT_SMALL);
  }

  spr.setTextDatum(BL_DATUM);
  spr.setTextColor(TH.text_muted);
  // Time of the data as "MM-DD HH:MM" in UTC (the feed gives YYYY-MM-DDTHH:MM:SS)
  const char *stamp = propagation.timestamp;
  if(strlen(stamp) >= 16 && stamp[4] == '-' && stamp[10] == 'T') snprintf(text, sizeof(text), "%.5s %.5sZ", stamp + 5, stamp + 11);
  else snprintf(text, sizeof(text), "%.12s", stamp);
  spr.drawString(text, 2, DISPLAY_HEIGHT - 1, FONT_SMALL);
  spr.setTextDatum(BR_DATUM);
  spr.drawString("Press: refresh  Click: close", DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 1, FONT_SMALL);
  spr.pushSprite(0, 0);
}
