<p align="center"><img src="docs/logo.svg" alt="NOVAATS" width="320"></p>

# NOVAATS

Custom firmware for the ATS Mini pocket receiver (ESP32-S3 + SI4732).

NOVAATS has a beginner-friendly
setup flow, country-aware defaults, ready-made station lists, and more themes. Pick your
region once and the radio configures its FM and MW bands, de-emphasis, RDS style and
clock for where you live. Choose **World** to keep the original wide-open behaviour.

## What's new in NOVAATS

**Getting started**

| Feature | What it does |
|---------|--------------|
| **Region setup** | On first boot the radio asks for your region. Settings → Region changes it later. Each region sets the FM band edges, FM de-emphasis (50 µs or 75 µs), MW channel spacing (9 or 10 kHz), RDS style (EU or US) and a default time zone. **World** keeps the original defaults. |
| **Station presets** | Settings → Stations loads the main AM and FM stations of your city into the memory slots. Cities are filtered by region. |
| **Quick tour** | Four screens that explain the knob, the menus and where to find things. Shown after setup and available from Settings → Quick Tour. |
| **Simple menu style** | The first start asks whether you want simple or full menus; Settings → Menu Style changes it later. Simple shows only the essentials: eight menu entries and thirteen settings. |
| **Live menu values** | While browsing a menu, the current value of the highlighted item is shown under the frequency. |

**Finding stations**

| Feature | What it does |
|---------|--------------|
| **Auto Store** | Menu → Auto Store seeks through the current FM or AM band once and stores the stations found into free memory slots. Each one is checked twice, FM stations are named from RDS, and the strongest are kept when space is short. |
| **ETM** | Menu → ETM scans the band into a temporary list; the knob then steps straight from station to station. |
| **On Air** | Menu → On Air lists the shortwave stations broadcasting right now on the current band (from the EiBi schedule). Click to tune. |
| **Discover** | Menu → Discover plays every station on air on the current shortwave band for ten seconds each. Click to stay. |
| **HF conditions** | Menu → HF Cond. rates each shortwave band for day and night from NOAA space weather data. |
| **Grey line map** | Menu → Grey Line shows day and night around the world, with your location marked. |
| **Station alarms** | Press on an On Air entry to follow it. The radio tells you when it comes on air, or tunes to it with Settings → Follow Mode. |
| **Listening history** | The radio learns at which hours each stored station is received best. |
| **Band monitor** | Menu → Monitor sweeps the whole band again and again and draws a waterfall of signal strength over time, with a max-hold graph. |
| **Seek sensitivity** | Settings → Seek Sens. (Low, Normal, High) tunes how strong a station must be for Seek, Auto Store and ETM to stop. |
| **Named HF frequencies** | Australian Bureau of Meteorology HF voice and weather fax outlets (VMC Charleville, VMW Wiluna), the WWV/WWVH time signals and the International Beacon Project frequencies, where the beacon transmitting right now is named. |

**Listening**

| Feature | What it does |
|---------|--------------|
| **Sound profiles** | Menu → Sound: Normal, Music, Voice, DX and Night set bandwidth, AVC, soft mute and FM stereo together. |
| **DX log** | Menu → Log It saves the time, frequency, mode, signal and station name to a log. The web Log page lists it and downloads it as CSV. |
| **Memory banks** | Settings → Mem Bank swaps all 99 memory slots between three banks, named on the web Config page. |
| **Favorites** | Menu → Favorites keeps a short list of your best memory slots, one click away. |
| **RDS AF following** | Settings → RDS AF retunes a fading FM station to one of its RDS alternative frequencies when that carries the same station more strongly. |

**Clock and display**

| Feature | What it does |
|---------|--------------|
| **Daylight saving** | Time zones such as AEST/AEDT, NZST/NZDT, GMT/BST, CET/CEST and ET/EDT switch between standard and daylight time automatically. |
| **Clock sleep screen** | Sleep Mode: Clock shows a dimmed clock with date, zone, UTC, sunrise/sunset and the tuned station instead of a blank display. |
| **UTC clock** | Settings → Clock shows local time, UTC, or alternates between both in the info panel. |
| **Alarm** | Settings → Alarm wakes the display and audio at a local time, every day, on weekdays or at weekends, optionally on a chosen memory. A click snoozes it for nine minutes. |
| **Battery protection** | Low battery warning and an optional protective shutdown when the cell is nearly empty. |
| **Sunrise, sunset, night theme** | Enter your Maidenhead locator on the web Config page. The clock screen shows sunrise and sunset, and Settings → Night Theme switches to a chosen theme after sunset and back at sunrise. |
| **Ten new themes** | Amber, Matrix, Nord, Solarized, Paper, Outback, Reef, Contrast, Midnight and Sunset. |
| **Display options** | Invert colours, tuning acceleration on/off, battery as volts or percent, night brightness, zoomed menu on by default. |
| **Web QR code** | When Wi-Fi is connected, the About screen's QR code opens the radio's web interface. |
| **Weather** | Settings → Weather adds the current weather and today's range to the clock screen. |

**Remote**

| Feature | What it does |
|---------|--------------|
| **Web remote** | The web interface gains a Remote page with tuning, band, volume, mode, step, bandwidth and knob buttons, direct frequency entry and live status. |
| **Region on the web** | The Config page can set the region and the locator. |
| **Settings backup** | The Config page downloads all settings, stations and Wi-Fi details as one file and restores them. |
| **Computer control** | Kenwood TS-2000 CAT (flrig, fldigi) and FM-DX (XDR-GTK) over USB, Wi-Fi or Bluetooth, besides the ad hoc protocol. |
| **Receiver name** | The Config page sets the Wi-Fi, Bluetooth and `.local` name of the radio. |

Also included: Wi-Fi updates, the web interface, Bluetooth remotes, EiBi shortwave schedules,
DSP patches, 99 memory slots in three banks and two screen layouts.

**Not included:** CW, RTTY, SSTV and weather-fax decoding. The stock receiver has no audio path
into the ESP32, so decoding would need the IO11 wiring mod. Settings → About → System reports
whether an audio signal is present on IO11, which tells you if your board has it.

## Documentation

| Page | What it covers |
|------|----------------|
| [Getting started](docs/source/getting-started.md) | From a new radio to listening: variant, install, first start, everyday use |
| [User manual](docs/source/manual.md) | Every screen, menu item and setting, the web interface, bands and regions |
| [Flashing](docs/source/flash.md) | Installing and updating over USB or Wi-Fi |
| [Troubleshooting](docs/source/troubleshooting.md) | Weak reception and interference, Wi-Fi, USB, resetting, saving your settings |
| [Remote control](docs/source/remote.md) | Web remote, serial protocol, Kenwood CAT, FM-DX, Bluetooth |
| [Backup and recovery](docs/source/recovery.md) | Saving the radio's flash and recovering a radio that will not start |
| [Hardware](docs/source/hardware.md), [Mods](docs/source/mods.md), [Accessories](docs/source/accessories.md) | The board, its versions and what people add to it |
| [Development](docs/source/development.md) | Building, testing and changing the firmware |
| [Beginner guide](docs/tutorial/index.html) | A friendly step-by-step guide in short, simple language |

The pages in `docs/source` build into a website with Sphinx: `uv run sphinx-build docs/source docs/build`.

## First start

A new or reset radio walks you through four steps: choose your **region**, choose your **city** (or Skip),
choose **Simple or Full** menus, and read a four-page **tour**. The setup waits for you and does not time out.
Everything it sets can be changed later in Settings.

## Regions

| Region | FM band | MW spacing | De-emphasis | RDS | Default clock |
|--------|---------|------------|-------------|-----|---------------|
| World | 64–108 MHz | 9 kHz | 50 µs | PS only | UTC+0 |
| Australia | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | AEST/AEDT |
| New Zealand | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | NZST/NZDT |
| UK & Ireland | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | GMT/BST |
| Europe | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | CET/CEST |
| USA | 87.5–108 MHz, 200 kHz step | 10 kHz | 75 µs | ALL (US) | ET/EDT |
| Canada | 87.5–108 MHz, 200 kHz step | 10 kHz | 75 µs | ALL (US) | ET/EDT |
| Japan | 76–95 MHz | 9 kHz | 50 µs | Off | UTC+9 |
| India | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | UTC+5:30 |
| South Africa | 87.5–108 MHz | 9 kHz | 50 µs | ALL (EU) | UTC+2 |
| Brazil | 76–108 MHz | 10 kHz | 75 µs | ALL (US) | UTC-3 |

The time zone, RDS mode and de-emphasis are only starting points. Change any of them
in Settings afterwards; the region will not overwrite them until you pick a region again.

## Station presets

Sydney, Melbourne, Brisbane, Perth, Adelaide, Canberra, Hobart, Darwin, Newcastle, Wollongong,
Auckland, London, Berlin, New York, Los Angeles, Toronto, Tokyo, Mumbai, Johannesburg and São Paulo,
plus an **NSW Utility** list with the Bureau of Meteorology HF weather voice and fax outlets,
marine distress, Australian VOLMET, WWVH, 27 MHz CB calling and highway channels, beacons and
FT8 frequencies.

Loading a preset overwrites the first memory slots (as many as the list has stations) and
leaves the remaining slots untouched. Station line-ups change over time; corrections and
new cities are welcome as pull requests to `NOVAATS/Presets.cpp`.

## Hardware

Any ATS Mini with an ESP32-S3 and SI4732, V1 through V4B. Choose the firmware variant by
PSRAM type exactly as for the original firmware: **OSPI** for boards with 8 MB octal PSRAM
(most V3/V4 units), **QSPI** for 2 MB quad PSRAM. After flashing, Settings → About → System
must show a non-zero PSRAM size; if it shows zero, flash the other variant.

## Flashing

The easiest way is the [web installer](https://arunktym.github.io/NOVAATS/install/): connect the receiver, open the page in Chrome or Edge and press Install.

To do it by hand:


Download the release ZIP for your variant from the [releases page](https://github.com/arunktym/NOVAATS/releases) and flash it over USB with
[esptool](https://docs.espressif.com/projects/esptool/):

```
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX --before default-reset --after hard-reset \
  write-flash -z --flash-mode keep --flash-freq keep --flash-size keep \
  0x0 NOVAATS.ino.bootloader.bin 0x8000 NOVAATS.ino.partitions.bin \
  0xe000 boot_app0.bin 0x10000 NOVAATS.ino.bin
```

The browser-based [esptool-js](https://espressif.github.io/esptool-js/) also works: add the
four files at the offsets above, or the single merged image at `0x0`.

Coming from the original firmware or from another firmware, hold the encoder while
switching the radio on to reset the preferences. The region setup screen then appears.

Once NOVAATS is installed, later releases can be installed over Wi-Fi from
Settings → Update FW, or over USB by writing `boot_app0.bin` at `0xe000` and `NOVAATS.ino.bin` at `0x10000`, which keeps
your settings and memory. Full instructions, including a browser method that needs no
installed software, are in [docs/source/flash.md](docs/source/flash.md).

## Personal builds

A build can carry your own first-boot defaults so a freshly flashed radio skips the region
setup and comes up ready for your location. Create `NOVAATS/novaats_local.h` (it is ignored by
git) with, for example:

```c
#define NOVAATS_DEFAULT_REGION "Australia"
#define NOVAATS_DEFAULT_CITY   "Sydney"
#define NOVAATS_DEFAULT_EXTRA  "NSW Utility"
```

then build as usual. `NOVAATS_DEFAULT_CITY` fills the memory slots from that list and
`NOVAATS_DEFAULT_EXTRA` appends a second list after it. Both are optional.

## Building from source

1. Install [Arduino CLI](https://arduino.github.io/arduino-cli/latest/installation/).
2. From the repository root run:

```
arduino-cli compile --profile esp32s3-ospi -e NOVAATS
```

Use `--profile esp32s3-qspi` for quad-PSRAM boards. The binaries land in
`NOVAATS/build/esp32.esp32.esp32s3/`. On Apple Silicon Macs the Arduino `ctags` helper
is an Intel binary, so Rosetta must be installed first.

## Project layout

NOVAATS-specific sources in `NOVAATS/`:

* `Region.h/.cpp` – region profiles and the daylight-saving rule identifiers
* `Presets.h/.cpp` – city station lists
* `AutoStore.h/.cpp` – Auto Store and ETM band scanning
* `OnAir.h/.cpp` – the "Now on air" list built from the EiBi schedule
* `Monitor.h/.cpp` – band monitor waterfall
* `DxLog.h/.cpp` – DX log (CSV on the flash file system)
* `Banks.h/.cpp` – memory banks
* `Sun.h/.cpp` – Maidenhead locator, sunrise/sunset and the night theme
* `Screens.h/.cpp` – clock sleep screen, NOVAATS splash and the quick tour
* `PageLog.h`, `PageRemote.h` – web Log and Remote pages
* `Utils.cpp` – daylight-saving calculations (`dstActive`)
* `Themes.cpp` – the ten additional colour themes

## Tests

`make -C NOVAATS test` builds and runs the unit tests for the remote-control parsers on your computer.
See [Development](docs/source/development.md#testing) for the full list of checks.

## Help

Questions and bug reports go to the [issue tracker](https://github.com/arunktym/NOVAATS/issues). Please include the firmware
version from Settings → About and your board version.

## Licence

NOVAATS is an open-source project by Pentapod Pvt Limited.

Released under the MIT licence, see [LICENSE](LICENSE). Third-party code, libraries and data sources,
including the Open-Meteo weather data (CC BY 4.0) and the Natural Earth map data, are listed
in [THIRD_PARTY.md](THIRD_PARTY.md).
