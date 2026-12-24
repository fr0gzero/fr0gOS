# Shooting with stock ELRS (in testing)

**Status: in development and not working yet. It hasn't been tried with a real quad. Our first test build with it (7.8) had a problem in the air, so from 7.9 it's off unless you turn it on. Release 7.2 can't do this.**

The first Live AR release needed modified ExpressLRS firmware on the radio and in the goggles, just so the game could see your trigger. This does it without any of that.

## How it works

1. Your trigger switch picks Betaflight's **OSD profile**. That's a stock feature.
2. Betaflight's OSD shows the profile's name: `OSD_1`, `OSD_2` or `OSD_3`.
3. HDZero sends OSD text separately from the video, so the goggles can read that name exactly. They hide it from your picture.

| On the OSD | In the game |
| --- | --- |
| `OSD_1` | Nothing |
| `OSD_3` | Fire |
| `OSD_2`, held for a quarter of a second | Change gun |
| Two quick taps of the trigger | Change gun |

A two-position or spring-back switch goes straight from 1 to 3. The goggles only read. Nothing goes back to the quad.

## What you need

- HDZero Goggle 2 with version 7.9 or newer from the [`fr0g-ar-builds`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar-builds) branch. It's a test build and may be broken.
- An HDZero quad on Betaflight with a spare switch. This won't work over analog video.

## Turn it on in the goggles

In the `AR` folder on the goggles' SD card, open `room.txt` and set `osd_trigger 1`. Add the line if it isn't there.

## Set up the quad

**1. Save a `diff all` first**, and take the props off.

**2. Put your normal OSD items on all three profiles.** In Betaflight Configurator's OSD tab, each item has a tick box for profiles 1, 2 and 3. Tick all three for everything you use.

> **Don't skip this.** Anything ticked only on profile 1 disappears while you hold the trigger. That includes your battery warning.

**3. Leave the three OSD profile names blank.** The goggles look for the standard `OSD_1`, `OSD_2` and `OSD_3`.

**4. Paste this into the CLI.** It uses AUX 5 as the trigger:

```
adjrange 29 0 4 900 2100 29 4
set osd_profile_name_pos = 14818
set osd_framerate_hz = 30
save
```

- Both `4`s are the switch, counted from 0: AUX 1 is `0`, AUX 5 is `4`.
- The first `29` is the last adjustment slot. If you already use it, pick a free one.
- `osd_framerate_hz` is 12 by default. At 30, the trigger reacts sooner. If the OSD or flight controller struggles, go back to 12.

These numbers were checked against the Betaflight 2026.6.2 source. On another version, set it in the Adjustments tab instead: choose the OSD profile adjustment and your switch.

**5. Check it before flying.** With the props off, flip the switch. The OSD should go from `OSD_1` to `OSD_3` and back, and all your other items should stay put.

## What we don't know yet

- **The delay.** The shot waits for the next OSD update and the video link. It hasn't been measured.
- **Whether it works on your quad.** [Tell us either way](https://github.com/fr0gzero/fr0gOS/issues), with your flight controller, Betaflight version and radio.
