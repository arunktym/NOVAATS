# Getting started

This page takes you from a new radio to listening, in order. Each step links to the page with the full details.

## What you need

* An ATS Mini receiver (ESP32-S3 with SI4732), or a LILYGO T-Embed SI4732.
* A USB-C **data** cable. Some cables only charge; if the computer does not see the radio, try another cable first.
* A computer with the Chrome or Edge browser, or with `esptool` installed.

## 1. Find your firmware variant

| Variant | For |
|---|---|
| **OSPI** | Boards with 8 MB octal PSRAM. Most V3 and V4 receivers. |
| **QSPI** | Boards with 2 MB quad PSRAM. |
| **lilygo-t-embed** | The LILYGO T-Embed SI4732 only. |

If you are not sure, try OSPI. A radio with the wrong variant shows `PSRAM not detected` on its screen
and tells you which one to try instead. After a successful install, Settings → About → System shows a PSRAM size that is not zero.

```{warning}
Never install the lilygo-t-embed variant on an ATS Mini, or the other way round. The two boards are wired differently.
```

## 2. Save a copy of what is on the radio

Before the first install, save a full copy of the radio's flash memory, so you can always return to the firmware it came with.
See [Backup](recovery.md#backup).

## 3. Install NOVAATS

The easiest way is the [web installer](https://arunktym.github.io/NOVAATS/install/): open it in Chrome or Edge, choose your receiver and press Install.

To do it by hand, download the archive for your variant from the [releases page](https://github.com/arunktym/NOVAATS/releases) and follow [Flashing the firmware](flash.md).

If the radio ran another firmware before, hold the knob down while you switch the radio on. This clears the old
settings, and the first-start setup then appears.

## 4. First start

![](_static/novaats-first-start.png)

1. A help screen appears. Click the knob.
2. **Choose your region.** Turn to your country and click. This sets the FM and medium wave band limits, the clock zone and the RDS style. Choose **World** if your country is not listed.
3. **Choose your city.** The radio stores the main local stations in its memory. Choose **Skip** if your city is not listed.
4. **Choose simple or full menus.** **Simple** shows the basics. **Full** shows everything. You can change this at any time in Settings → Menu Style.
5. **Read the quick tour.** Four short pages. Click to turn the page.

The setup screens wait for you: they do not close by themselves.

## 5. Everyday use

| Action | What it does |
|---|---|
| Turn the knob | Tunes the frequency |
| Click | Opens the menu. In a menu, turn to move and click to choose |
| Press for half a second | Volume. Turn to change it, click to finish |
| Press for two seconds | Turns the display off and on (sleep) |
| Press and turn | Direct frequency entry |

Menus close by themselves after a few seconds.

## 6. Find stations

* **Menu → Memory** holds the stations loaded for your city. Turn to step through them.
* **Menu → Seek** jumps to the next station.
* **Menu → Auto Store** scans the current band once and stores what it finds in the free memory slots.
* **Menu → ETM** scans the band into a temporary list that the knob then steps through, without changing your memory.
* **Settings → Stations** loads the list for another city.

If a scan stops on empty frequencies, or finds nothing, see [Troubleshooting](troubleshooting.md#weak-reception-noise-and-interference).

## 7. Connect to Wi-Fi (optional)

Wi-Fi sets the clock, downloads the shortwave schedule, shows HF conditions and weather, opens the web interface and installs updates.
Follow [Wi-Fi](manual.md#wi-fi) in the manual. The radio uses 2.4 GHz networks.

## 8. Keep it up to date

With Wi-Fi connected, **Settings → Update FW** checks for a new release and installs it. Your settings and memory are kept.
You can also update over USB without losing settings: see [Updating over USB](flash.md#updating-over-usb-without-losing-settings).

## Where next

* The [User manual](manual.md) explains every menu item and setting.
* The [Remote control](remote.md) page covers the web interface and control from a computer.
