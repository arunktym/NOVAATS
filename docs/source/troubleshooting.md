# Troubleshooting

## Weak reception, noise and interference

The radio chip is sensitive, and so it also hears the electronics around it. In our own measurements at a desk
next to a monitor and a laptop, with the antenna fully out, strong local FM stations arrived at only about 24 dBµV with a
signal-to-noise ratio of 0 to 4 dB, and scans stopped on steady interference signals between the real stations.
The firmware version made no difference to those numbers, and neither did the display being on, dimmed or asleep.
The place did.

Work through these in order:

1. **Pull the antenna all the way out.**
2. **Move away from electronics.** Monitors, computers, chargers, LED lamps and USB hubs all radiate. One metre helps; another room or a window helps more.
3. **Run on battery.** A USB cable to a computer or a cheap charger brings noise straight into the radio.
4. **Go near a window or outside**, especially for shortwave.
5. **FM hiss on a weak station:** set Settings → FM Stereo to **Mono**.
6. **Speech hard to follow:** try Menu → Sound → **Voice**, or a narrower Menu → Bandwidth.
7. **Strong station distorts, or the band is full of whistles:** raise the attenuation in Menu → AGC/ATTN.
8. **Speaker noise on weak stations:** keep Settings → Amp Class on **AB**. Class D saves power but can add noise.

Menu → Monitor draws the whole band as a waterfall. Steady vertical lines that stay when you move the antenna but fade when
you walk away from your desk are interference, not stations.

## Seek, Auto Store or ETM stop on empty frequencies

They stop where the radio chip reports a usable signal. Near strong interference that happens between real stations.

* Set Settings → Seek Sens. to **Low**, so that only strong stations count.
* Move the radio away from electronics and run the scan again.
* Remove unwanted entries with a press on the entry in Menu → Memory, or on the web Memory page.

## The scan finds nothing

* Check that Settings → Region is right. A wrong region can hide part of the FM band.
* Set Settings → Seek Sens. to **High**.
* Check the antenna and the place, as above.

## The screen says "PSRAM not detected"

The wrong firmware variant is installed. The screen names the variant to try (OSPI or QSPI). See [Firmware files](flash.md#firmware-files).

## The computer does not see the radio

* Use a USB-C cable that carries data, plugged straight into the computer, not through a hub.
* Switch the radio on.
* If it still does not appear, put the radio into recovery mode with its BOOT button. See [Recovery](recovery.md#recovery).
* If a long transfer stops part-way and the radio no longer answers, unplug the cable, switch the radio off and on, and plug it in again.

## Wi-Fi does not connect

* The radio uses 2.4 GHz Wi-Fi only.
* A red Wi-Fi symbol at the top of the screen means the radio is trying but is not connected.
* Enter or correct the network name and password on the web Wi-Fi page. To reach that page without a working connection, choose
  Settings → Wi-Fi → **AP Only**, join the radio's own network and open <http://10.1.1.1>. See [Initial configuration](manual.md#initial-configuration).
* Switch back to **Connect** afterwards. In the AP modes anyone nearby can join the radio's network.
* **The details are right but it still does not join.** The receiver's Wi-Fi antenna is small and inside the case, so it hears the router much more weakly than a phone or laptop in the same place. In our test the laptop saw the router at -58 dBm and the receiver at about -80 dBm, and joining failed until the transmit power was raised. On the web Config page set **Wi-Fi TX Power** to 20 dBm (reach the page through **AP Only** as above), or move the receiver closer to the router.
* If your home network uses addresses that start with 10.1.1, use **Connect**, not **AP+Connect**: the receiver's own network uses the same range.
* A large download, such as an update or the schedule, can time out on a weak link. It fails safely; try again closer to the router.

## HF Cond., Weather, On Air or Discover show nothing

| Feature | Needs |
|---|---|
| HF Cond. | Wi-Fi with internet access |
| Weather | Wi-Fi with internet access, and a locator set on the web Config page |
| On Air, Discover, station alarms | The EiBi schedule (Settings → Load EiBi, once, over Wi-Fi) and a set clock. Not available on FM |
| Grey Line | A set clock. A locator marks your position |

## The clock is wrong

* Choose your zone in Settings → UTC Offset. The named zones at the end of the list, such as AEST/AEDT or CET/CEST, follow daylight saving by themselves.
* The clock sets itself over Wi-Fi, or from an FM station that sends the time when Settings → RDS includes CT. You can also set it in Settings → Date/Time.

## An update over USB seems to do nothing

After an update over Wi-Fi the receiver starts from its second firmware slot. Writing only `NOVAATS.ino.bin` over USB then changes the first slot, which is not the one in use. Write `boot_app0.bin` at `0xe000` together with it, as shown in [Updating over USB](flash.md#updating-over-usb-without-losing-settings).

## Update FW cannot find a release

The radio looks for the newest release on the [releases page](https://github.com/arunktym/NOVAATS/releases). It needs Wi-Fi with internet access and a correct date and time.

## Start again from factory settings

Switch the radio off. Hold the knob down, switch the radio on, and release the knob when `Resetting Preferences` appears.
This erases the settings, the memory slots and the downloaded schedule, and the first-start setup runs again.

## Save your settings before a reset, and put them back

The settings, bands, memory slots and Wi-Fi details live in one small area of the flash memory. With
[esptool](https://docs.espressif.com/projects/esptool/) you can copy that area to a file and write it back later:

```shell
# Save
esptool --chip esp32s3 --port SERIAL_PORT read-flash 0x7e0000 0x10000 novaats-settings.bin

# Put back
esptool --chip esp32s3 --port SERIAL_PORT write-flash 0x7e0000 novaats-settings.bin
```

```{warning}
The file contains your Wi-Fi passwords and the web login. Keep it private.
```

The same backup can be made without any tools on the web Config page, under **Backup**. The memory slots alone can also be exported and imported as a file on the web Memory page.

## Things NOVAATS does not do

* **Internet radio.** The receiver's processor has no audio output of its own; the speaker is fed by the radio chip. Internet radio would need extra hardware.
* **CW, RTTY, SSTV and weather fax decoding.** These need the radio's audio wired into the processor (the IO11 modification). Settings → About → System reports whether that signal is present.
* **Narrow-band FM**, on any band. The radio chip does not support it.

## Reporting a problem

Open an issue on the [issue tracker](https://github.com/arunktym/NOVAATS/issues) with the firmware version from Settings → About, your board version and what you did.
