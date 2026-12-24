# fr0gOS Live AR 7.2 for HDZero Goggle 2

**Doom-style monsters on your real walls, live in your goggles, while you fly a real drone.** Free and open source. I'm not selling this.

This is the first release for **HDZero Goggle 2** owners who want a go. It's an experiment: it was built around one quad, one camera and one set of goggles (mine), so expect rough edges. It runs off the SD card and doesn't flash the goggles.

It's only a picture in the goggles. The game doesn't fly, steer or aim the quad. Watch where you're flying: the walls are real.

## What will work for you

| Your gear | What to expect |
| --- | --- |
| HDZero Goggle 2, any HDZero quad | Should run, but untested on anyone else's. You get the fr0gOS flight display and monsters under your printed markers. |
| HDZero Nano 90 V2 camera (540p90, 4:3) | The game is set up for this lens, so monsters should sit right on the wall. |
| Any other camera | Monsters may drift or look the wrong size. The lens hasn't been measured yet. |
| **Shooting** | **Needs extra firmware, see below.** With a normal radio setup the monsters show up and throw fireballs, but your trigger does nothing. |

Other goggles (the original HDZero Goggle, BoxPro, DJI, Walksnail, analog) won't run it.

## The drone I fly it on

- **Quad:** MK5-1, a Happymodel Mobula 8 (85 mm whoop, 2S)
- **Flight controller:** Happymodel X14 (Betaflight target `CRAZYBEE473`)
- **Video transmitter:** HDZero Whoop Lite
- **Camera:** HDZero Nano 90 V2, 540p90 crop, 4:3, facing **straight ahead**. Tilted up, it loses sight of the markers.
- **Radio:** RadioMaster Pocket, ExpressLRS 4.1
- **Goggles:** HDZero Goggle 2

You don't need my Betaflight firmware to see the monsters. MK5-1 also has front LEDs that flash with the gun. That's optional.

## Install

1. **Back up your goggle SD card.**
2. [**Download the zip**](https://github.com/fr0gzero/frogos/raw/main/live-ar/release-7.2/fr0gOS_Live_AR_7.2_HDZero_Goggle_2.zip) and unzip it.
3. Copy `HDZGOGGLE`, `develop.sh` and the `AR` folder to the **root** of the card.
4. Print markers 0 to 3 from `markers/fr0gOS_markers_A4.pdf` at **100%** on matte paper. The black squares must measure 170 mm.
5. Stick each one flat on a wall, right way up, out of view of each other if you can. A monster hangs under each.
6. Turn the goggles fully off and on. The start-up screen should say **7.2**.
7. **Start the DVR recording.** The game only runs while the goggles are recording.
8. Do your first try with the **props off**: point the camera at a marker from 1 to 3 metres.

Monsters hold much stiller with a marker on each side. Use `fr0gOS_monster_sheets_A4.pdf` for that: 1 m apart, middle to middle.

**To go back:** take `HDZGOGGLE`, `develop.sh` and `AR` off the card and restart.

## Making the trigger work (advanced)

The goggles need to see your radio's switches. On my setup that takes two modified ExpressLRS builds: one on the radio's internal 2.4 GHz ELRS module, and one on the ELRS backpack inside the goggles. The source is on the [`fr0g-elrs-tx`](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-elrs-tx) and [`fr0g-backpack`](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-backpack) branches.

They aren't in the zip on purpose: ELRS firmware has to match your exact radio, and the wrong one can stop it working. Only try it if you've built ELRS before and know how to recover your radio. **We're working on a version that needs none of this**, using stock ELRS and a few Betaflight settings. [See how it works and help test it](../STOCK_TRIGGER.md).

Once it's working:

- **Trigger:** channel 9 (AUX 5)
- **Weapons:** channel 10 (AUX 6), about 1190 for the shotgun and 2000 for the chaingun
- You start with a shotgun. Kills drop the chaingun and ammo. Fly in close to grab them.
- Dodge the fireballs or shoot them down. A hit cracks your visor.

The channels, monsters and fireballs can all be changed in `AR/room.txt`.

## If it doesn't work

- **No monsters:** check the DVR is recording, the marker is flat, well lit and printed at 100%, and `room.txt` is in the `AR` folder.
- **Monsters wobble:** use two markers each, and more light.
- **Tell me either way:** [open an issue](https://github.com/fr0gzero/frogos/issues) with your goggles, quad, camera and what you saw. A DVR clip is gold. `show.txt` and `swap_log.txt` in the `AR` folder help too.

## About this build

It's the last version I flew before the voxel rework, picked because it was behaving. Newer test builds are on the `fr0g-ar-builds` branch and may be broken. One difference from what I flew: some old frog face art is left out, so he uses his standard faces.

Built on HDZero's goggle firmware 9.6.0-rc1 (MIT). Monsters, weapons and sounds from [Freedoom](https://freedoom.github.io/) (BSD licence). Markers are AprilTag 36h11. Not affiliated with HDZero, Happymodel, Betaflight or ExpressLRS.

**fr0gzero** · [Project page](https://github.com/fr0gzero/frogos) · [Patreon](https://www.patreon.com/c/fr0gzero) (optional, everything here is free)
