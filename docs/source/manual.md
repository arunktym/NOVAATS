# User Manual

## Main screen

![](_static/screenshot-main.png)

* **RSSI meter** (top left corner), also serves as a mono/stereo indicator in FM mode (one/two rows).
* **Settings save icon** (right after the RSSI meter). The settings are saved to non-volatile memory after 10 seconds of inactivity.
* **Bluetooth icon** (right after the save icon). Different colors indicate the connection status.
* **Wi-Fi icon** (top right area near the battery). Different colors indicate the connection status.
* **Battery status** (top right corner). It doesn't show the voltage when charged, see [#36](https://github.com/esp32-si4732/ats-mini/issues/36#issuecomment-2778356143). The only indication that the battery is charging is the hardware LED on the bottom of the receiver, which turns ON during charging.
* **Band name and modulation** (for example FM & FM, top center). The rounded **A** or **B** indicator after the mode shows the active VFO slot. See the [Bands table](#bands-table) for more details.
* **Info panel** (the box on the left side), also **Menu**. The parameters are explained in the [Menu](#menu) section. It can also show the current time, or the date and time after a successful synchronization. When Off Timer is enabled, this row alternates with the remaining time as **Zzz: hh:mm**. If the clock is not set, only the countdown is shown.
* **Frequency** (center of the screen).
* **FM station name** (RDS PS) or **frequency name** (right below the frequency). A frequency name appears for some popular frequencies like FT8, SSTV, CB channels, the Australian Bureau of Meteorology HF voice (VMC Wx, VMW Wx) and weather fax (VMC Fax, VMW Fax) outlets, the WWV/WWVH time signals, the International Beacon Project frequencies (showing the beacon transmitting in the current 10-second slot), or a shortwave [schedule](#schedule). While a menu is open, this area shows the current value of the highlighted item instead. Can also display current **menu option** using a bigger font when the Zoom Menu setting is enabled.
* **Tuning scale** (bottom of the screen). Can be replaced with additional RDS fields (RT, PTY) when extended RDS is enabled, or RSSI/SNR graphs in Scan mode.

## Alternative UI

![](_static/screenshot-smeter.png)

The differences are:

* **Stereo indicator** is on the right side of the VFO indicator.
* **Tuning scale** (right under the station name). Numbers on the left & right sides are the band limits.
* **S/N Meter** (in dB). The range is 0...127 and the visual indicator linearly displays this range.
* **RSSI & S-Meter** (the number is in dBµV, the meter is in S-points). Please note that the RSSI range is also 0...127 (no negative values) and according to [these tables](https://dl4zao.de/_downloads/Dezibel.pdf) any values below S4 on HF (rssi < 4) and below S7 on VHF (rssi < 2) are bogus. Thus it is very far from being precise, and also depends on the antenna impedance.

Both meters can be replaced with additional RDS fields (RT, PTY) when extended RDS is enabled, or RSSI/SNR graphs in Scan mode.

## Controls

Controls are implemented through the encoder knob:

| Gesture                | Result                                                                |
|------------------------|-----------------------------------------------------------------------|
| Rotate                 | Tunes frequency or adjusts volume in VFO mode, navigates menus, adjusts parameters.                  |
| Click (<0.5 sec)       | Opens menu, selects.                                                  |
| Short press (>0.5 sec) | Selects the other dial function in VFO mode, context-dependent action in other modes. |
| Long press (>2 sec)    | Sleep on/off.                                                         |
| Press and rotate       | Direct frequency input mode, fine tuning in Seek mode.                |

### Direct frequency input mode

* Press and rotate the encoder to select the step (digit or "half-digit").
* Rotate the encoder to adjust the frequency.
* Use short press to align frequency to the current step.
* To exit the mode, click the encoder or wait for a couple of seconds.

## Menu

The menu can be invoked by clicking the encoder button and is closed automatically after a couple of seconds.

* **Mode** - FM (only available on the FM band); LSB, USB, AM (available on other bands). The receiver doesn't support the NFM mode (on any band, including the CB) due to limitations of the SI4732 chip.
* **Band** - List of [Bands](#bands-table).
* **Volume** - Hold the highlighted menu item for half a second to switch the main dial between frequency (default) and volume. The radio confirms and remembers the choice. An inverted **Vol:** label means the dial controls volume. A short press on the main screen selects the other function until you click or it times out. Click the Volume menu item to adjust volume from 0 (silent) to 63 (max). The headphone volume level can be low (compared to the built-in speaker) due to limitation of the initial hardware design. Use short press to mute/unmute.
* **VFO A/B** - Click to switch between two tuning slots, or short press (>0.5 sec) to copy the active slot into the inactive slot without switching. Both actions return to the main screen. Each slot remembers its frequency (including SSB fine tuning), band, mode, step, and bandwidth. Tuning and memory recall affect only the active slot; other settings and memory slots are shared. Both slots and the active selection are saved after 10 seconds of inactivity. Initially, both slots contain the current tuning position.
* **Step** - Tuning step (not every step is available on every band and mode).
* **Seek** - Seek up or down on AM/FM, normal tuning on LSB/USB (hardware seek function is not supported by SI4732 on SSB). Rotate or click the encoder to stop the seek. Use short press to switch between the seek and [schedule](#schedule) modes. Use press and rotate for manual fine tuning.
* **Scan** - Scan a frequency range and plot the RSSI (S) and SNR (N) graphs (unfortunately, these metrics are almost meaningless in SSB modes due to SI4732 patch limitations). Both graphs are normalized to 0.0 - 1.0 range. While the Scan mode is active, short press the encoder for 0.5 seconds to rescan. To abort a running scan process click or rotate the encoder.
* **ETM** - Easy Tuning Mode: scans the current FM or AM band once into a temporary list, then rotating the knob steps from station to station. Click to leave ETM. The list is kept until the band changes.
* **Monitor** - Band monitor: sweeps the whole band again and again and draws a waterfall of signal strength over time with a max-hold graph above it. Audio is muted while it runs. Click the encoder to exit; the previous frequency is restored.
* **On Air** - Lists the stations from the EiBi [schedule](#schedule) that are broadcasting right now within the current band. Rotate to scroll, click to tune. Requires a loaded schedule and a set clock. Not available on FM.
* **Discover** - Plays each station that is on air right now on the current shortwave band for ten seconds, then moves to the next. Rotate to skip, click to stay on the current station. Has the same requirements as **On Air**.
* **HF Cond.** - HF conditions: downloads the solar flux and the planetary K index from the NOAA Space Weather Prediction Center and rates each shortwave band as good, fair, poor or closed, for day and night. Requires a Wi-Fi internet connection.
* **Grey Line** - A world map showing day, night and the line between them for the current UTC time, with your location marked when a locator is set. Requires a set clock.
* **Log It** - Appends the current reception (UTC time, frequency, mode, band, RSSI, SNR and station name) to the DX log. View, download (CSV) or clear the log on the web interface's **Log** page.
* **Favorites** - A short list of your favourite memory slots, kept separately for each memory bank. Tune a stored memory first; the list then offers **+ Add current**. Rotating through the list tunes each favourite, click closes the list, and a short press on an entry removes it from the favourites.
* **Sound** - Sound profiles: **Normal** (factory defaults), **Music** (widest filters, no soft mute), **Voice** (mid-width filters, tamer AVC, mono FM), **DX** (narrow filters, maximum gain) and **Night** (narrow, gentle, quiet). A profile sets the bandwidth of the current band plus AVC, soft mute and FM stereo mode together; the individual settings can still be changed afterwards.
* **Auto Store** - Seeks once through the current FM or AM band from its lower edge and stores the stations found into the free memory slots, in frequency order. Each station is checked a second time before it counts, FM stations are named from RDS when a name arrives within two seconds, and when there are more stations than free slots the strongest are kept. Click the encoder to stop early. Frequencies already stored for the band are skipped. Not available in SSB modes.
* **Memory** - 99 slots to store favorite frequencies. Named slots show their name instead of the frequency and mode in the menu. A matching name also appears below the tuned frequency; a received RDS station name takes priority. Short press (>0.5 sec) on an empty slot to store the current frequency, short press to erase a slot, switch between stored slots by rotating the encoder, click to exit the menu. Edit memory slots using the receiver's **Memory** page over [Wi-Fi](#wi-fi) or via [remote control](remote.md). For older firmware, use the [legacy USB memory editor](memory.md).
* **Listening history** - While a memory slot is tuned, the receiver records its average signal strength for each hour of the day and uses it to show when that station is best heard.
* **Squelch** - mute the speaker when the selected RSSI (dBuV) or SNR (dB) level is lower than the defined threshold. The setting is saved separately for each mode (FM, LSB, USB, AM). When Off, short press the encoder button to switch between RSSI and SNR. When enabled, short press turns squelch Off. Unlikely to work in SSB mode.
* **Bandwidth** - Selects the bandwidth of the channel filter.
* **AGC/ATTN** - Automatic Gain Control (on/off) or Attenuation level. The attenuator is not applicable to SSB mode.
* **AVC** - Sets the maximum gain for automatic volume control (not applicable to FM mode). In LSB/USB, short press toggles Hold to disable AVC and hold the current gain. Rotate to resume automatic AVC and adjust the maximum gain. Hold is temporary and clears on band/mode reinitialization or restart; the displayed maximum gain is not a measurement of held gain.
* **SoftMute** - Sets softmute max attenuation (only applicable to AM/SSB).
* **Settings** - Settings submenu.

## Settings menu

* **Region** - Country or region profile. Selecting a region sets the FM band edges, the MW channel spacing (9 or 10 kHz), the FM de-emphasis, the RDS style and the default time zone in one step, and re-tunes the FM and MW bands to a typical frequency. **World** restores the original wide-open defaults (64-108 MHz FM, 9 kHz MW). The region is also asked for on the first boot after a preferences reset. See the [Regions table](#regions-table).
* **Mem Bank** - Switches between three memory banks, which can be named on the web interface's **Config** page. The current 99 slots are saved into the current bank before the selected bank is loaded. The active bank is marked with an asterisk.
* **Menu Style** - Asked once during the first start and changeable here at any time. **Full** shows every item. **Simple** shows only the essentials: Band, Volume, Seek, Auto Store, Memory, Favorites, Sound and Settings in the menu, and Region, Stations, Menu Style, Brightness, Date/Time, UTC Offset, Alarm, Sleep Timer, Theme, Update FW, Wi-Fi, Quick Tour and About in the settings. Everything keeps working in Simple; the other items are only hidden.
* **Stations** - Loads a ready-made list of the main AM and FM stations for a city into the memory slots, starting at slot 1. Only cities in the selected region are listed (World lists every city). Slots beyond the list are left untouched. The last entry, **Update lists**, downloads the current city lists over Wi-Fi; the downloaded lists then replace the built-in ones.
* **Brightness** - Display brightness level (10...255). The minimal one draws about 80mA of the battery power, the default one about 100mA, the max level about 120mA.
* **Date/Time** - Set the UTC date and time with the encoder. Click to select the next field, or short press to set the clock and close the menu. A timeout closes the menu without changing the clock.
* **UTC Offset** - Affects the displayed date and time. The plain **UTC±n** entries are fixed offsets. The named zones at the end of the list (**AEST/AEDT**, **ACST/ACDT**, **NZST/NZDT**, **GMT/BST**, **CET/CEST**, **EET/EEST**, **ET/EDT**, **CT/CDT**, **MT/MDT**, **PT/PDT**) switch between standard and daylight time automatically using the Australian, New Zealand, European or North American rules.
* **Clock** - What the info panel's time row shows: **Local**, **UTC**, or **Local+UTC** alternating every few seconds.
* **Alarm** - Wakes the display and the audio at a local time of day, optionally tuning a chosen memory slot first. Click to move between hour, minute, the days and the memory; rotate to change. The days are **Off**, **Daily**, **Mon-Fri** or **Sat-Sun**. Changes are kept as you make them. While the alarm sounds, a click snoozes it for nine minutes. The memory slot belongs to the memory bank that was active when you chose it, and the alarm switches to that bank. The alarm needs a set clock and does not work after an Off Timer shutdown, since the receiver is then in deep sleep.
* **Sleep Timer** - Automatic sleep interval in seconds (Off - disabled).
* **Sleep Mode** - Locked - lock the encoder rotation during sleep; Unlocked - allow the selected dial function while the screen is off; CPU Sleep - the maximum power saving mode; Clock - keeps the display on at low brightness showing a large clock with the date, time zone, UTC, sunrise/sunset (when a locator is set) and the tuned station, with the knob locked. With the display being on, default brightness, and Wi-Fi the power consumption is about 170mA, without Wi-Fi 100mA, Locked/Unlocked modes draw about 70mA, CPU sleep mode draws about 40mA.
* **Off Timer** - Short press the menu entry to shut down immediately into deep sleep, or click to adjust the timer (5–240 minutes, in 5-minute steps). While adjusting, turn the encoder to start or restart the timer; short press to disable it (Off). The remaining time alternates with the date and time in the info panel. The timer works during sleep and restarts on each power-up. After shutdown, cycle the power switch or press reset to restart the receiver. This is not a true power-off state: the receiver still draws some current.
* **Theme** - Color theme. Besides the original themes, NOVAATS adds Amber, Matrix, Nord, Solarized, Paper, Outback, Reef, Contrast (high contrast), Midnight and Sunset.
* **Night Theme** - Off, or a theme to switch to automatically after sunset and back at sunrise. **Night Brt** sets the brightness used while the night theme is active; the daytime brightness is restored at sunrise. Requires a set clock and a Maidenhead locator entered on the web interface's **Config** page. The menu shows today's sunrise and sunset in local time.
* **UI Layout** - Alternative UI layouts. For now there is just one alternative UI with large S-meter and S/N-meter.
* **Zoom Menu** - Enlarge the selected item and show menu and info panel text in uppercase. Memory slot names keep their original spelling. On in NOVAATS by default.
* **Invert** - Inverts the display colours.
* **Scroll Dir.** - Menu scroll direction for clockwise encoder turn.
* **Tune Accel** - Speeds up tuning when the knob is turned quickly. Turn it off for one step per click at any speed.
* **Seek Sens.** - How strong a station must be for Seek, Auto Store and ETM to stop: **Low** stops only on strong stations, **Normal** uses the receiver chip's standard thresholds, **High** also stops on weak stations.
* **Battery** - Show the battery as voltage or as an estimated percentage.
* **Low Batt Off** - Shows a "Battery low" warning below about 3.45 V and, when enabled, shuts the receiver down below about 3.25 V to protect the cell.
* **RDS AF** - When enabled, a weak FM station is replaced by one of the alternative frequencies it announces over RDS, provided that frequency carries the same station (same PI code) with a clearly stronger signal. The switch is announced in the status area.
* **RDS** - Radio Data System options: PS - radio station name, CT - date and time, RT - text, PTY - genre, ALL (EU/US) - everything, OFF - turn RDS off. RDS CT should contain UTC date and time, but some stations incorrectly transmit local or completely bogus values. The clock is synchronized from RDS only once. To synchronize it again, disable and re-enable RDS CT or switch the receiver off and on.
* **FM Stereo** - **Auto** lets the receiver blend down to mono on its own as the signal gets worse, **Mono** forces mono audio, trading the stereo image for less hiss on a weak station.
* **FM Region** - FM de-emphasis time constant by region (50µs for EU/JP/AU and 75µs for the US).
* **Capacitor** - Automatically adjusts the antenna tuning capacitor on the MW1, MW, MW3 and 160M bands. Off by default; only works on receivers without a Hi-Z input circuit.
* **Amp Class** - Select **AB** (default) or **D** on receivers with an NS4160 speaker amplifier. Class D can draw 10–30 mA less than Class AB, depending on volume. It may introduce noise when listening to weak stations. The LILYGO T-Embed SI4732 speaker amplifier is fixed at **D**.
* **Calibration** - SSB calibration offset (-2000...2000, per mode/band).
* **DSP Patches** - Select **Default** or an uploaded AM/SSB patch set. Manage these experimental patches on the web interface's **Patches** page.
* **Load EiBi** - download the EiBi [schedule](#schedule) (requires Wi-Fi internet connection).
* **Follow Mode** - What happens when a followed station comes on air: **Off** shows a notification only, **On** also tunes to it (not while listening to FM or using a menu).
* **Following** - The followed stations, up to eight. To follow a station, short press its entry in **On Air**. Short press an entry here to remove it.
* **Weather** - Shows the current weather and today's temperature range from Open-Meteo on the clock screen. Requires a Wi-Fi internet connection and a locator.
* **Update FW** - **Check** shows the available firmware version; **Update** installs it (requires a Wi-Fi internet connection). See [updating over Wi-Fi](flash.md#update-over-wi-fi).
* **USB Port** - USB serial mode: Off (default), [Ad hoc](remote.md#ad-hoc-protocol), [CAT TS-2000](remote.md#kenwood-ts-2000-cat-protocol), or [FM-DX](remote.md#fm-dx-protocol). The selected protocol accepts [remote control](remote.md) commands over the USB serial port.
* **TCP Port** - TCP control mode: Off (default), [Ad hoc](remote.md#ad-hoc-protocol), [CAT TS-2000](remote.md#kenwood-ts-2000-cat-protocol), or [FM-DX](remote.md#fm-dx-protocol). One client can use the selected [remote control](remote.md#tcp-over-wi-fi) protocol over Wi-Fi on port 60000. Wi-Fi must be enabled separately.
* **Bluetooth** - Bluetooth LE mode: Off (default), [Ad hoc](remote.md#ad-hoc-protocol), [CAT TS-2000](remote.md#kenwood-ts-2000-cat-protocol), [FM-DX](remote.md#fm-dx-protocol), HID, or Unpair All. Ad hoc, CAT TS-2000, and FM-DX expose the selected [remote control](remote.md) protocol over BLE. HID makes the receiver act as a BLE HID central and connect to supported Bluetooth remotes/keyboards so their buttons can control tuning and menu actions. Unpair All clears all saved Bluetooth bonds and then switches Bluetooth to Off. WARNING: it is not recommended to enable both Bluetooth and Wi-Fi at the same time (the receiver might become unstable).
* **Wi-Fi** - Wi-Fi mode: Off (default), Access Point, Access Point + Connect, Connect, Sync Only. More details on that below.
* **Quick Tour** - Replays the four introduction screens shown after the first-boot setup.
* **About** - Informational screens (Help, Authors, System). When Wi-Fi is connected, the Help screen's QR code opens the receiver's web interface instead of the manual. The System screen also reports whether an audio signal is present on IO11, which is factory-wired on V4B boards.

## Web interface additions

* **Remote** - Tune, change band, volume, mode, step and bandwidth, click or press the knob, and enter a frequency directly, with the current frequency, station and signal updated every second.
* **Log** - The DX log as a table, newest first, with CSV download and a clear button.
* **Config** - Region, time zone, locator and all the usual settings.

## Wi-Fi

There are a couple of modes (2.4GHz only):

* **Off** (default)
* **AP Only** - Access Point mode. The receiver creates its own access point (default name `NOVAATS`) and starts the web server on <http://10.1.1.1>.
* **AP+Connect** - Access Point mode + try to connect to one of the three configured access points. If the connection succeeds, the receiver will synchronize the time every 4 hours and start the web server on both <http://10.1.1.1> and a dynamic IP address it got from the configured access point.
* **Connect** - try to connect to one of the three configured access points, start the web server on a dynamic IP, then synchronize the time every 4 hours.
* **Sync Only** - connect to synchronize the clock, then disable Wi-Fi. Wi-Fi is also disabled if connection or time synchronization times out.

```{warning}
Wi-Fi is off by default. In **AP Only** and **AP+Connect** modes, anyone within range can join the receiver's access point without a password. By default, the web interface has no login. Anyone who can reach it can read saved Wi-Fi names and passwords, see which frequency you are listening to, change settings, overwrite favorite stations, or replace the receiver's firmware.

Use the receiver only on trusted networks and keep its web and TCP control ports off the public internet. After setup, select **Connect** to turn off the receiver's access point. Set both a username and a password on the **Wi-Fi** page to protect the configuration pages. The web interface uses unencrypted HTTP even with a login.
```

### Initial configuration

These steps use the default receiver name. If you renamed the receiver under **Config → Connectivity**, use its configured Wi-Fi name and mDNS address.

1. Enable the **AP Only** mode (the receiver will briefly display its 10.1.1.1 IP address).
2. Connect to the `NOVAATS` access point from your phone or computer. There is no internet connection available on this access point. When connecting from a phone, it might be necessary to switch off the mobile data connection and any VPN/firewall software.
3. Open a browser and visit the following URL: <http://10.1.1.1>. The status web page should open. Alternatively, you can try the mDNS address <http://novaats.local> in your browser.
4. Click the `Wi-Fi` link, enter the network name and password for your access point, and press `Save`.
5. Switch the Wi-Fi mode to **AP+Connect** or **Connect** (the receiver will briefly show its new dynamic IP address it got from a configured access point).
6. Connect your phone/computer to the same access point and open the receiver’s new IP address or <http://novaats.local> in your browser.

From now on you can switch the modes as you want and connect to your receiver either via the receiver’s internal access point (if enabled, mostly useful when there are no access points around), or via an external access point and a dynamic IP address. The default mDNS address is `novaats.local`.

```{hint}
When on the go, you can set up a mobile Wi-Fi hotspot on your smartphone and use it to connect the receiver to the internet.
```

### Web pages and settings

#### Status page

The `Status` page shows the network addresses, firmware version, date/time, band, frequency and mode, signal strength, signal-to-noise ratio, and battery voltage. Click `Download screenshot` to save an image of the receiver's display.

#### Memory page

The `Memory` page lets you edit slot names, bands, frequencies (in Hz), and modes. Use the up/down buttons to reorder slots, and press `Save` to apply changes to the receiver. `Export` downloads the current table as JSON; `Import` loads a previously exported file, including files from the legacy USB editor.

#### Config page

The `Config` page lets you set the UTC date/time manually or from the browser, and adjust display, radio, power, hardware, and USB/TCP/Bluetooth modes. See the [Settings menu](#settings-menu) for descriptions of shared settings.

##### Wi-Fi-only settings

* `Receiver Name` under **Connectivity** sets the Wi-Fi access point and Bluetooth name. The mDNS address uses the lowercase name with each space replaced by a hyphen, followed by `.local` (for example, `Shack Radio` becomes `shack-radio.local`). Enter up to 16 ASCII letters, digits, spaces or hyphens, starting and ending with a letter or digit. Clear the field to restore `ATS-Mini`. Save and restart the receiver to apply the name.
* `Half-step Encoder`: leave it off for the original EC11 20C20P encoder (20 clicks, 20 pulses), and enable it for an EC11 30C15P encoder (30 clicks, 15 pulses). Half-step mode is also required for the LILYGO T-Embed SI4732 hardware variant. See [discussion #87](https://github.com/esp32-si4732/ats-mini/discussions/87) for more information.
* `Audio Clamp`: disable it on receivers without an audio clamp circuit to help suppress clicks when changing bands or modes. Leave it enabled for receivers with the circuit. On LILYGO T-Embed SI4732 it defaults to disabled; the receiver uses amplifier muting regardless of this setting.
* `Splash Screen`: upload or delete an optional [splash image](_static/splash-outdoor.png) shown when the receiver starts.
* `Wi-Fi TX Power` defaults to 17 dBm and `Bluetooth LE TX Power` defaults to 0 dBm. Changes apply immediately and are saved across restarts. Lower power reduces range and may disconnect remote controls or the web interface.
* `Measured Battery Voltage` calibrates the battery ADC. Unplug USB and measure across the battery terminals with the receiver running. Under **Config → Power**, enter the reading (3.00–4.20 V) and click **Save**. Leave the field blank for other settings changes. To restore the default calibration, enter `0` and save.

##### Backup

At the bottom of the Config page, **Download settings backup** saves the settings, bands, memory slots and Wi-Fi details as one file, and **Restore** puts such a file back and restarts the receiver. The file contains your Wi-Fi passwords, so keep it private. A file that is not a settings backup is refused and nothing is changed.

#### Wi-Fi page

The `Wi-Fi` page lets you select the Wi-Fi mode, configure up to three access points the receiver will try to connect to and add optional login and password to protect the memory, settings, Wi-Fi, and firmware update pages. Enable `Scan Hidden SSIDs` only if one of the configured access points does not broadcast its network name; leaving it off makes Wi-Fi connection faster. Changing Wi-Fi mode may disconnect the browser; Off and Sync Only disable the web interface.

#### Update page

Firmware updates are available through **Settings → Update FW** or the web interface's **Update** page. See [updating over Wi-Fi](flash.md#update-over-wi-fi) for instructions.

#### Patches page

On the **Patches** page, upload and select experimental AM/SSB patches (see [discussion #377](https://github.com/esp32-si4732/ats-mini/discussions/377)):

1. Find the section for **Custom 1**, **Custom 2**, or **Custom 3** where you want to upload the patches.
2. Select **AM** or **SSB**, choose the matching `.bin` patch file (up to 32 KiB), and click **Save**. Repeat for the other mode if needed.
3. Activate the patch set on the web page or through **Settings → DSP Patches** on the receiver. Only sets with uploaded patches are selectable.

Missing modes use Default; FM is unaffected. To replace patches in the active set, activate another set or **Default** first.

To remove a patch set, check **Delete set** and click **Save**. Deletion takes priority over any selected upload.

## Schedule

The receiver can download the [EiBi](http://eibispace.de/dx/eibi.txt) shortwave schedule and use it to display broadcasting stations, allowing you to quickly tune to them. Here’s how it works:

* The schedule only needs to be downloaded once via [Wi-Fi](#wi-fi). It will be stored in the receiver's flash memory so it doesn't need to be fetched every time the device powers on.
* To display scheduled stations correctly, the receiver’s clock must be set. You can set the UTC date/time from the Settings menu or the configuration web page, or configure a Wi-Fi internet connection and use Sync Only mode for NTP synchronization. The UTC offset setting doesn’t affect the schedule. A less reliable alternative is to use RDS CT, but this requires finding a station that broadcasts UTC time (not local time).
* Once set up, the receiver will display station names currently broadcasting on specific frequencies (only scheduled times are considered; days of the week are ignored for now).
* You can quickly jump between stations using the Seek mode (marked by a clock icon). To switch between modes, short press the encoder while in Seek mode.

## Reset

To reset the receiver settings (current band, frequency, favorite stations, downloaded schedule, etc):

1. Switch off the receiver
2. Press and hold the encoder
3. Turn on the receiver
4. Release the encoder after the `Resetting Preferences` message appears


## Bands table

| Name | Min frequency | Max frequency | Default mode |
|------|---------------|---------------|--------------|
| FM   | 64 MHz (*)    | 108 MHz (*)   | FM           |
| ALL  | 150 kHz       | 30000 kHz     | AM           |
| 11M  | 25600 kHz     | 26100 kHz     | AM           |
| 13M  | 21500 kHz     | 21900 kHz     | AM           |
| 15M  | 18900 kHz     | 19100 kHz     | AM           |
| 16M  | 17400 kHz     | 18100 kHz     | AM           |
| 19M  | 15100 kHz     | 15900 kHz     | AM           |
| 22M  | 13500 kHz     | 13900 kHz     | AM           |
| 25M  | 11000 kHz     | 13000 kHz     | AM           |
| 31M  | 9000 kHz      | 11000 kHz     | AM           |
| 41M  | 7000 kHz      | 9000 kHz      | AM           |
| 49M  | 5000 kHz      | 7000 kHz      | AM           |
| 60M  | 4000 kHz      | 5100 kHz      | AM           |
| 75M  | 3500 kHz      | 4000 kHz      | AM           |
| 90M  | 3000 kHz      | 3500 kHz      | AM           |
| MW3  | 1700 kHz      | 3500 kHz      | AM           |
| MW   | 495 kHz (*)   | 1701 kHz (*)  | AM           |
| MW1  | 150 kHz       | 1800 kHz      | AM           |
| 160M | 1800 kHz      | 2000 kHz      | LSB          |
| 80M  | 3500 kHz      | 4000 kHz      | LSB          |
| 40M  | 7000 kHz      | 7300 kHz      | LSB          |
| 30M  | 10000 kHz     | 10200 kHz     | LSB          |
| 20M  | 14000 kHz     | 14400 kHz     | USB          |
| 17M  | 18000 kHz     | 18200 kHz     | USB          |
| 15M  | 21000 kHz     | 21500 kHz     | USB          |
| 12M  | 24800 kHz     | 25000 kHz     | USB          |
| 10M  | 28000 kHz     | 29700 kHz     | USB          |
| CB   | 25000 kHz     | 28000 kHz     | AM           |

(*) The FM and MW band limits follow the selected [Region](#regions-table). The values above are for the World region.

## Regions table

| Region       | FM band                    | MW band        | MW spacing | De-emphasis | RDS      | Default time zone |
|--------------|----------------------------|----------------|------------|-------------|----------|-------------------|
| World        | 64-108 MHz                 | 495-1701 kHz   | 9 kHz      | 50 µs       | PS       | UTC+0             |
| Australia    | 87.5-108 MHz               | 531-1701 kHz   | 9 kHz      | 50 µs       | ALL (EU) | AEST/AEDT         |
| New Zealand  | 87.5-108 MHz               | 531-1701 kHz   | 9 kHz      | 50 µs       | ALL (EU) | NZST/NZDT         |
| UK & Ireland | 87.5-108 MHz               | 531-1602 kHz   | 9 kHz      | 50 µs       | ALL (EU) | GMT/BST           |
| Europe       | 87.5-108 MHz               | 531-1602 kHz   | 9 kHz      | 50 µs       | ALL (EU) | CET/CEST          |
| USA          | 87.5-108 MHz, 200 kHz step | 530-1700 kHz   | 10 kHz     | 75 µs       | ALL (US) | ET/EDT            |
| Canada       | 87.5-108 MHz, 200 kHz step | 530-1700 kHz   | 10 kHz     | 75 µs       | ALL (US) | ET/EDT            |
| Japan        | 76-95 MHz                  | 531-1602 kHz   | 9 kHz      | 50 µs       | OFF      | UTC+9             |
| India        | 87.5-108 MHz               | 531-1602 kHz   | 9 kHz      | 50 µs       | ALL (EU) | UTC+5:30          |
| South Africa | 87.5-108 MHz               | 531-1602 kHz   | 9 kHz      | 50 µs       | ALL (EU) | UTC+2             |
| Brazil       | 76-108 MHz                 | 530-1700 kHz   | 10 kHz     | 75 µs       | ALL (US) | UTC-3             |

Station presets are available for Sydney, Melbourne, Brisbane, Perth, Adelaide, Canberra, Hobart, Darwin, Auckland, London, Berlin, New York, Los Angeles, Toronto, Tokyo, Mumbai, Johannesburg and São Paulo.

## Remote control

Various remote control options are documented on the dedicated [Remote control](remote.md) page.
