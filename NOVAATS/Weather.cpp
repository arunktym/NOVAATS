#include "Common.h"
#include "Weather.h"
#include "Sun.h"
#include "Utils.h"
#include <HTTPClient.h>
#include <NetworkClientSecure.h>

extern const uint8_t caBundleStart[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t caBundleEnd[] asm("_binary_x509_crt_bundle_end");

Weather weather = { false, 0, 0, 0, 0, 0 };
bool weatherOn = true;

static float numberAfter(const String &body, const char *key)
{
  int i = body.indexOf(key);
  if(i < 0) return(NAN);
  i += strlen(key);
  while(i < (int)body.length() && (body[i] == ':' || body[i] == ' ' || body[i] == '[')) i++;
  return(body.substring(i).toFloat());
}

bool weatherFetch()
{
  double lat, lon;
  if(getWiFiStatus() < 2 || !sunLocatorToLatLon(locator, &lat, &lon)) return(false);

  char url[260];
  snprintf(url, sizeof(url),
    "https://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f"
    "&current=temperature_2m,weather_code&daily=temperature_2m_max,temperature_2m_min&forecast_days=1&timezone=auto",
    lat, lon);

  NetworkClientSecure client;
  client.setCACertBundle(caBundleStart, caBundleEnd - caBundleStart);
  client.setHandshakeTimeout(10);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(8000);
  http.setUserAgent(getUserAgent());
  if(!http.begin(client, url)) return(false);
  int code = http.GET();
  String body = code == HTTP_CODE_OK? http.getString() : "";
  http.end();
  if(code != HTTP_CODE_OK) return(false);

  // "current":{...,"temperature_2m":18.4,"weather_code":2} and "daily":{..."temperature_2m_max":[24.1],"temperature_2m_min":[13.9]}
  int cur = body.indexOf("\"current\"");
  if(cur < 0) return(false);
  String current = body.substring(cur);
  float t = numberAfter(current, "\"temperature_2m\"");
  float wc = numberAfter(current, "\"weather_code\"");
  int daily = body.indexOf("\"daily\"");
  float tmax = daily >= 0? numberAfter(body.substring(daily), "\"temperature_2m_max\"") : NAN;
  float tmin = daily >= 0? numberAfter(body.substring(daily), "\"temperature_2m_min\"") : NAN;
  if(isnan(t)) return(false);

  weather.temp = t;
  weather.code = isnan(wc)? 255 : (uint8_t)wc;
  weather.tmax = tmax;
  weather.tmin = tmin;
  weather.valid = true;
  weather.fetchedAt = millis();
  return(true);
}

void weatherTick()
{
  if(!weatherOn || !sunLocatorValid() || getWiFiStatus() < 2) return;
  if(weather.valid && millis() - weather.fetchedAt < 3600000UL) return;
  // Retry failed fetches every 5 minutes; the first try does not wait
  static uint32_t lastTry = 0;
  static bool tried = false;
  if(tried && millis() - lastTry < 300000UL) return;
  tried = true;
  lastTry = millis();
  weatherFetch();
}

const char *weatherDescription(uint8_t code)
{
  switch(code)
  {
    case 0: return("Clear");
    case 1: return("Mostly clear");
    case 2: return("Partly cloudy");
    case 3: return("Overcast");
    case 45: case 48: return("Fog");
    case 51: case 53: case 55: return("Drizzle");
    case 56: case 57: return("Freezing drizzle");
    case 61: case 63: case 65: return("Rain");
    case 66: case 67: return("Freezing rain");
    case 71: case 73: case 75: case 77: return("Snow");
    case 80: case 81: case 82: return("Showers");
    case 85: case 86: return("Snow showers");
    case 95: return("Thunderstorm");
    case 96: case 99: return("Storm with hail");
  }
  return("");
}

bool weatherLine(char *text, size_t size)
{
  if(!weatherOn || !weather.valid) return(false);
  if(!isnan(weather.tmax) && !isnan(weather.tmin))
    // The screen font has no degree sign
    snprintf(text, size, "%.0f C  %s   High %.0f  Low %.0f", weather.temp, weatherDescription(weather.code), weather.tmax, weather.tmin);
  else
    snprintf(text, size, "%.0f C  %s", weather.temp, weatherDescription(weather.code));
  return(true);
}
