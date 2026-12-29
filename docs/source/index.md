```{toctree}
---
maxdepth: 1
hidden: true
---
getting-started.md
manual.md
flash.md
troubleshooting.md
remote.md
recovery.md
hardware.md
mods.md
accessories.md
development.md
changelog.md
```

# NOVAATS

![](_static/novaats-main.png)

NOVAATS is firmware for the ATS Mini pocket receiver (ESP32-S3 with an SI4732 radio chip).
It receives FM, long wave, medium wave and shortwave, including SSB, and is built to be
easy for a first-time listener while keeping every control an experienced one expects.

```{hint}
New to the radio? Start with [Getting started](getting-started.md).
Firmware downloads are on the [releases page](https://github.com/arunktym/NOVAATS/releases).
```

## What NOVAATS adds

* **A guided first start.** Choose your region and city, pick simple or full menus, and read a four-page tour. The radio comes up with your local stations stored.
* **Simple or full menus.** Simple hides the expert controls. Change it at any time in Settings → Menu Style.
* **Finding stations.** Seek, Auto Store, ETM (easy tuning), a band Monitor waterfall, and ready-made station lists for major cities.
* **Shortwave tools.** On Air and Discover (from the EiBi schedule), HF conditions from NOAA data, a grey line map, station alarms and a listening history.
* **Clock and comfort.** Time zones with daylight saving, a clock sleep screen, an alarm, sunrise and sunset, a night theme, weather, and 21 colour themes.
* **Remote control.** A web interface with a live Remote page, the ad hoc serial protocol, Kenwood TS-2000 CAT and FM-DX, over USB, Wi-Fi or Bluetooth.

![](_static/novaats-themes.png)

## Where to find things

| If you want to... | Read |
|---|---|
| Install the firmware and set up the radio | [Getting started](getting-started.md), [Flashing](flash.md) |
| Know what a menu item or setting does | [User manual](manual.md) |
| Fix weak reception, noise or a radio that will not connect | [Troubleshooting](troubleshooting.md) |
| Control the radio from a computer or phone | [Remote control](remote.md) |
| Save a copy of the radio's flash, or recover a radio that will not start | [Backup and recovery](recovery.md) |
| Learn about the board, its versions and modifications | [Hardware](hardware.md), [Mods](mods.md), [Accessories](accessories.md) |
| Build the firmware or change it | [Development](development.md) |
| See what changed in each version | [Changelog](changelog.md) |

A step-by-step guide for complete beginners, written in short and simple language, is in
`docs/tutorial/index.html` in the repository.

## Supported hardware

Any ATS Mini with an ESP32-S3 and an SI4732, board versions V1 to V4B, and the LILYGO T-Embed SI4732.
There are three firmware variants: **OSPI**, **QSPI** and **lilygo-t-embed**. See [Flashing](flash.md#firmware-files) for how to choose.

## Help and licence

Report bugs and ask questions on the [issue tracker](https://github.com/arunktym/NOVAATS/issues).

NOVAATS is released under the MIT licence. The licence text is in `LICENSE`, and the third-party
software and data it uses are listed in `THIRD_PARTY.md`.
