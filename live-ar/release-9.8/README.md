# fr0gOS Live AR 9.8

**Classic Doom-style monsters in your own house, live in your goggles, while you fly a real drone.** Free and open source. I'm not selling this.

It's only a picture in the goggles. The game doesn't fly, steer or aim the quad. Watch where you're flying: the walls are real.

## Download

| Your goggles | File | State |
| --- | --- | --- |
| **HDZero Goggle 2** | `fr0gOS_9.8_HDZero_Goggle_2.zip` | Earlier builds have flown on mine. This exact one hasn't flown yet. |
| **HDZero BoxPro** | `fr0gOS_9.8_HDZero_BoxPro_UNTESTED.zip` | **Never run on real goggles. Testers wanted.** |
| **HDZero Goggle** (the original) | `fr0gOS_9.8_HDZero_Goggle_1_UNTESTED.zip` | **Never run on real goggles. Testers wanted.** |

Take the one for your goggles. Everything's in it: the game, the sheets to print and the instructions. The wrong one won't start; you just get your normal goggles.

**[Get it from the release page](https://github.com/fr0gzero/fr0gOS/releases/tag/live-ar-9.8)**

## Got a BoxPro or an original HDZero Goggle?

I don't own either, so you'd be the first. It runs off the SD card and nothing gets flashed. If it goes wrong, take the files off the card and you're back to normal.

Try it with the props off, then [open an issue](https://github.com/fr0gzero/fr0gOS/issues) and tell me:

1. Which goggles, and which HDZero firmware version.
2. Did they start? Did the start-up screen say **9.8**?
3. Did you get a picture, and a monster on a marker?
4. The files `show.txt`, `alive.txt` and `swap_log.txt` from the `AR` folder on your card.

"It didn't work" is just as useful as "it did".

## What's new since 8.2

- **Nine guns, all of them from the start.** Chainsaw, shotgun, super shotgun, minigun, rocket launcher, plasma rifle, lightning gun, railgun and BFG.
- **A weapon wheel.** Turn a dial on your radio and pick your gun, marker in view or not.
- **A proper game.** Get a kill with every gun and the boss comes out under the roof cube. Shoot its blue orbs back at it, ram it when it staggers, finish it, take the blue key, open the locked door and fly home.
- **Full-size monsters** that stand in your doorways and against your walls.
- **16 kinds of enemy**, boss included, each with its own health, speed and attack.
- **Chainsaw and Berserk.** Get in close and the saw cuts by itself. Berserk drops now and then and gives you 12 seconds of one-hit kills.
- **Works with a stock quad.** Stock Betaflight and stock ELRS, trigger and gun wheel included. [Set it up](SETUP.md).
- **LED muzzle flash on stock Betaflight** too, if your quad has LEDs.
- **Three goggles instead of one.**

## What I fly it with

| | |
| :---: | :---: |
| ![HDZero Goggle 2](media/gear/goggles_front.jpg) | ![RadioMaster Pocket](media/gear/radio_angle.jpg) |
| **HDZero Goggle 2** | **RadioMaster Pocket** |
| ![5-1](media/gear/mk5-1_front.jpg) | ![4-2](media/gear/mk4-2_front.jpg) |
| **5-1**, my Mobula 8 build | **4-2**, a Mobula 6 HDZero |

**[What each bit does and how to use it, start to finish](GEAR.md)**

## Install

1. **Update your goggles to the latest HDZero firmware**, and back up your SD card.
2. Unzip the download. Copy `HDZGOGGLE`, `develop.sh` and the `AR` folder to the **root** of the card. Had an older version? Replace everything.
3. Turn the goggles fully off and on. The start-up screen should say **9.8**.
4. **Start the DVR recording.** The game only runs while the goggles record.

**To go back:** take those three off the card and restart.

## Print and hang the markers

Print `fr0gOS_marker_sheets_A4.pdf` at **100%** on plain matt paper. The black squares must measure 170 mm (160 mm on the cube).

**Just trying it? Print page 2, tape it to a wall and shoot.** Add the rest when you feel like it:

| Pages | Marker | What you get | Where it goes |
| --- | --- | --- | --- |
| 2 to 5 | 7, 6, 9, 8 | One monster per sheet | Any wall |
| 6 to 9 | 58+59, 60+61 | Full-size monster standing in the opening | Either side of an **open** doorway. 1.5 m apart, 1.6 m up |
| 10 to 13 | 16+17, 20+21 | Full-size monster against a wall | 1.5 m apart, 1.6 m up |
| 14, 15 | 12+13 | Monster floating in a gap | Either side of a gap, 1 m apart |
| 16, 17 | 4, 5 | Small openings. **4 is the locked door** | Just above the opening |
| 18 to 22 | 48 to 52 | The roof cube: ammo, the boss, the key | A light 20 cm box, hung so it can't spin |

- Measure from the middle of one sheet to the middle of the other, and from the floor to the middle. 5 cm out is fine.
- Tape them flat, right way up, in good even light. Leave the white edge on.
- **Doorway and gap sheets only go where there's really nothing in the way.** Never on a wall, a window or glass, because you'll end up flying at them.
- No cube? Everything still works, except the boss and the ending.

Different sizes or distances? Change the numbers in `AR/room.txt`. It explains itself.

## Set up your radio and Betaflight

**[Do this once: SETUP.md](SETUP.md)**. The short version, on a RadioMaster Pocket:

![Where SE and S1 are on the RadioMaster Pocket](media/radiomaster_pocket_controls.jpg)

- **SE** (button, top left) on **AUX 5** fires.
- **S1** (wheel, top right) on **AUX 6** picks the gun.
- ELRS **Switch Mode** on **Wide**.
- Paste four lines into Betaflight.

LEDs and starting the game from your radio with the ELRS backpack are in there too.

## Classic Doom monsters

The game comes with its own monsters. If you want the classic Doom ones, add **[Voxel Doom by Cheello](https://www.moddb.com/mods/voxel-doom-ii/downloads)**: open `Add-Voxel-Doom-monsters.html` from the zip, drop his file on it, and put the `voxels.bin` you get in the `AR` folder.

## What else will work

| Your gear | What to expect |
| --- | --- |
| HDZero Nano 90 V2 camera (540p90, 4:3) | What the game is set up for. |
| Any other camera | Should work, but monsters may drift or look the wrong size. |
| Analog quad | Monsters yes. Shooting needs [modified ELRS](SETUP.md#analog-quads). |
| Skyzone, Fat Shark, Orqa, Walksnail, DJI | No. I found no way to run the game on them. |
| Caddx Ascent VRX Pro with fpvOS, OpenIPC receivers | Not yet. They're open, so it could be done, but it's a full port. **If you know them, come and help.** |

## Known issues

- Nobody has flown it on a stock Betaflight quad yet. The trigger will lag a little.
- Without the Voxel Doom pack, several enemies share a look.
- Monsters on a single sheet wobble more than ones on two.

## Credits

Built on [HDZero's goggle firmware](https://github.com/hd-zero/hdzero-goggle) (MIT). Monsters, guns and sounds from [Freedoom](https://freedoom.github.io/) (BSD), [LibreQuake](https://github.com/lavenderdotpet/LibreQuake) (BSD) and [Xonotic](https://xonotic.org/) (GPL v2 or later). Licences are in the zip. Source: [`fr0g-ar`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar). Markers are AprilTag 36h11. Voxel Doom is by Cheello and isn't included. Not affiliated with HDZero, id Software, Betaflight, ExpressLRS or RadioMaster.

**fr0gzero** · [Project page](https://github.com/fr0gzero/fr0gOS) · [Patreon](https://www.patreon.com/c/fr0gzero) (optional, everything here is free)
