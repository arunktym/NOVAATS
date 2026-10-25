# Third-party software and data

NOVAATS is released under the MIT licence (see [LICENSE](LICENSE)). It builds on, links
with, or downloads the following. Nothing here restricts you from using, modifying or
redistributing NOVAATS, but these notices must travel with it.

## Firmware base

| Component | Licence | Notes |
|-----------|---------|-------|
| [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini) | MIT | The firmware NOVAATS is forked from. Its copyright notice is kept in LICENSE. |
| G8PTN ATS_MINI, Ralph Xavier, Goshante, Volos Projects | MIT | Earlier projects the upstream firmware is based on. |

## Libraries compiled into the firmware

| Library | Version | Licence |
|---------|---------|---------|
| [PU2CLR SI4735](https://github.com/pu2clr/SI4735) | 2.1.8 | MIT |
| [LovyanGFX](https://github.com/lovyan03/LovyanGFX) | 1.2.33 | FreeBSD (BSD-2-Clause); includes Adafruit GFX-derived code under BSD |
| [Async TCP](https://github.com/ESP32Async/AsyncTCP) | 3.5.0 | LGPL-3.0 |
| [ESP Async WebServer](https://github.com/ESP32Async/ESPAsyncWebServer) | 3.12.1 | LGPL-3.0 |
| [Arduino core for ESP32](https://github.com/espressif/arduino-esp32) | 3.3.12 | LGPL-2.1 (core), Apache-2.0 (ESP-IDF components and BLE) |
| Espressif ESP-IDF, mbedTLS, FreeRTOS | bundled with the core | Apache-2.0 / MIT |

The two LGPL libraries are linked statically, as in the upstream firmware. The LGPL is
satisfied because the complete source of NOVAATS is published under the MIT licence and
anyone can rebuild the firmware with a modified copy of those libraries.

## Data downloaded by the radio (never bundled)

| Source | Used for | Terms |
|--------|----------|-------|
| [EiBi shortwave schedule](http://www.eibispace.de/) | On Air, Discover, station alarms, station names | "Free to copy + distribute" (file header). Downloaded by the user on request. |
| [NOAA Space Weather Prediction Center](https://www.swpc.noaa.gov/) | HF conditions (solar flux, K index) | US Government work, public domain. |
| [Open-Meteo](https://open-meteo.com/) | Weather on the clock screen | Data under CC BY 4.0; free for non-commercial use, attribution shown here and in the guide. |

## Data bundled in the firmware

| Data | Used for | Licence |
|------|----------|---------|
| [Natural Earth](https://www.naturalearthdata.com/) 1:110m land polygons | The grey-line world map (`ats-mini/WorldMap.h`, rasterised to a 320x160 bitmap) | Public domain |
| Station preset lists (`ats-mini/Presets.cpp`) | Stations setting | Compiled from publicly known broadcast frequencies; facts, not copyrightable |
| Region profiles, time zone rules, IBP beacon list, BoM/WWVH frequencies | Region setting, clock, named frequencies | Public facts and published standards |

## Documentation

| Item | Licence |
|------|---------|
| The NOVAATS guide (`docs/tutorial/index.html`) | MIT, same as the project. It loads the Atkinson Hyperlegible and Lexend fonts from Google Fonts, both under the SIL Open Font License. |
| Upstream documentation (`docs/source`) | MIT, from the upstream project |

## Not used

NOVAATS contains no code from H.J. Berndt's closed-source ATS Mini firmware, no ESP32 Arduino
examples beyond the upstream base, and no proprietary SDKs.
