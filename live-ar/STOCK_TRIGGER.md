# Shooting with stock ELRS

> **On 9.8 or newer? Use the [new setup guide](release-9.8/SETUP.md) instead.** This page is for 8.2.

**New in 8.2 and switched on. You don't need modified ELRS firmware.** It passed simulated tests, but nobody has tried it on a real quad yet, so you'd be the first. Expect a small delay on the trigger.

This is for **HDZero video**. On analog the OSD is part of the picture, so the goggles can't read it. Analog still needs the [modified ELRS builds](release-8.2/README.md#shooting-on-analog).

## How it works

1. Betaflight has a stock OSD item called **RC channels**. It prints the values of up to four switches.
2. HDZero sends OSD text separately from the video, so the goggles can read it exactly.
3. The goggles find those numbers, hide them from your picture, and fire when your trigger switch goes high.

The goggles only read. Nothing goes back to the quad.

If the goggles can hear the radio directly (my setup, with modified ELRS), they use that. If they can't, they use the OSD. You don't have to choose.

## 1. Set up two switches on your radio

| Switch | Channel | What it does |
| --- | --- | --- |
| **Trigger** | **AUX 5** (channel 9) | High = fire. A spring-back button is best. |
| **Guns** | **AUX 6** (channel 10) | Low = shotgun, middle = rocket launcher, high = minigun. A three-position switch is best. |

Use switches that don't do anything else on your quad. Check in Betaflight's Modes tab that AUX 5 and AUX 6 aren't used for arming or a flight mode.

## 2. Set up Betaflight (4.2 or newer)

Take the props off and save a `diff all` first. Then paste this into the CLI:

```
set osd_rcchannels = 8,8,9,9
set osd_rcchannels_pos = 14498
set osd_framerate_hz = 30
save
```

- `8` is AUX 5 and `9` is AUX 6. Betaflight counts from 0 here, sticks first, so AUX 1 is `4`. Each one is listed **twice on purpose**, so the goggles can tell a real trigger from a garbled number.
- Using other switches? Change the numbers but keep the pattern: trigger, trigger, guns, guns.
- **No gun switch?** Use `8,8,8,8`. Two quick taps of the trigger change gun.
- `osd_framerate_hz` is 12 by default. At 30 the trigger reacts sooner. Betaflight 4.2 doesn't have it, so skip that line there. If your OSD or flight controller struggles, go back to 12.

This puts four numbers, one under the other, near the top left of your OSD. If they cover something, drag **RC channels** somewhere empty in Betaflight Configurator's OSD tab. Any spot works, but nothing may touch the numbers.

## 3. Check it with the props off

1. Power up the quad and goggles and look at the OSD. The four numbers should be **gone**. That means the goggles found and hid them. If you can still see them, leave a clear space around them.
2. Start the DVR recording, point the camera at a marker and pull the trigger.

## If it doesn't work

- **You see the numbers but can't shoot:** they need all four rows, with nothing else touching them. The trigger must read about `-1000` when you let go and about `1000` when you pull it.
- **It always fires:** your switch is upside down. Reverse channel 9 on the radio.
- **Check the settings file:** `AR/room.txt` on the goggles' SD card should say `osd_trigger 1`. `0` turns this off. `2` uses only the OSD, even if the goggles can hear the radio.

[Tell me how it goes](https://github.com/fr0gzero/fr0gOS/issues), working or not, with your flight controller, Betaflight version and radio. `AR/show.txt` on the SD card helps.

## Good to know

- The Betaflight item called "Aux value" won't work. It only updates once a second.
- Release 8.1 had an early version that used OSD profiles instead. It's gone. If you set it up, remove its `adjrange` line.
