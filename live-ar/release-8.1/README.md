# fr0gOS Live AR 8.1 for HDZero Goggle 2

> **There's a newer release: [8.2](../release-8.2/README.md).** It has everything here, and you can shoot with stock ELRS.

**Doom-style monsters on your real walls, live in your goggles, while you fly a real drone.** Free and open source. I'm not selling this.

This is a big one. The monsters are now built out of hundreds of little cubes, they come apart when you shoot them, there are four kinds, and you've got three guns. They also stick to the wall far better than in 7.2.

It's still an experiment. It was built around one quad, one camera and one set of goggles (mine), so expect rough edges. It runs off the SD card and doesn't flash the goggles.

It's only a picture in the goggles. The game doesn't fly, steer or aim the quad. Watch where you're flying: the walls are real.

**[Download the zip](https://github.com/fr0gzero/frogos/raw/main/live-ar/release-8.1/fr0gOS_Live_AR_8.1_HDZero_Goggle_2.zip)**

## What's new since 7.2

### Monsters you can take apart

- **Made of cubes.** They used to be flat pictures. Now they have real depth, so they look solid when you fly past. Pick small cubes or big ones.
- **They get wrecked where you hit them.** Skin first, then meat, then bone. Hit one spot enough and that piece comes off: a horn, a claw, an arm, half a face.
- **They burn away when they die.** The fire eats them from the last wound outwards until there's only embers.
- **Rockets blow them into chunks.** Three big meaty ones that tumble, bleed and burn out.

### Two new monsters

- **The skull** flies and throws lightning.
- **The guard** stands on the floor. He's armoured with a skeleton underneath, throws acid and takes two rockets to put down.
- They join the eye and the maw. You can set any monster's size and position, so a guard can stand in a real doorway.

### Three guns, and reasons to use them

- **Rocket launcher**, along with the shotgun and minigun. You start with all three loaded.
- **Empty gun? It swaps** to the next one with ammo, and goes back when you pick up ammo for your first choice.
- **Ammo drops** only for a gun that's empty, so you get what you need.
- **Health packs.** Under 50 health, monsters drop them, and sometimes one appears instead of the next monster. Each gives you 50.
- **LOW HEALTH** stays on the screen when you're under 30.
- **Pickups disappear** if you fly off and leave them, and monsters never spawn on top of one.

### Much steadier

This took the most work. In 7.2 the monsters shook and slid around on the wall.

- **It follows the spot on the wall** where the monster hangs, instead of guessing where the camera is.
- **It allows for how a small quad shakes.** That part is fitted to recordings of real flights.
- **It draws once for every camera picture**, at the same moment each time, so monsters don't freeze and jump.
- **It measures its own delay.** Every drawing carries a tiny number in the left side bar. The goggles read it back to see how long it took to reach the screen, then aim exactly that far ahead.

On my last flights, about 1 picture in 9 was missed before that last change. After it, no more than 3 in every 600.

### Flight display

- Much lighter to draw, so it stays smooth while you're fighting.
- The sticks, motors and log get out of the way during a fight.
- The frog's face lights up with your muzzle flash.
- Stick trails and motor numbers are gone, to keep it fast.

### Fixed

- Tiny see-through holes in the ammo boxes.
- Monsters jumping when the goggles were busy.
- The game now logs what went wrong if it crashes or can't hear the quad or radio.

The full list, version by version, is in the [goggle changelog](https://github.com/fr0gzero/fr0gzero-Goggle/blob/fr0g-ar/docs/fr0gos/CHANGELOG.md).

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

1. **Back up your goggle SD card.** If the card has ever given you trouble, check it for errors first. A damaged card stops the DVR, and the game with it.
2. [Download the zip](https://github.com/fr0gzero/frogos/raw/main/live-ar/release-8.1/fr0gOS_Live_AR_8.1_HDZero_Goggle_2.zip) and unzip it.
3. Copy `HDZGOGGLE`, `develop.sh` and the `AR` folder to the **root** of the card. **Coming from 7.2? Replace everything.** Old and new files don't mix.
4. Print markers 0 to 3 from `markers/fr0gOS_markers_A4.pdf` at **100%** on matte paper. The black squares must measure 170 mm.
5. Stick each one flat on a wall, right way up, out of view of each other if you can.

   | Marker | Monster |
   | --- | --- |
   | 0 | Eye |
   | 1 | Maw |
   | 2 | Skull |
   | 3 | Guard. Put the middle of this one 1.18 m off the floor and he'll stand on it. |
6. Turn the goggles fully off and on. The start-up screen should say **8.1**.
7. **Start the DVR recording.** The game only runs while the goggles are recording.
8. Do your first try with the **props off**: point the camera at a marker from 1 to 3 metres.

**Monsters hold much stiller with a marker on each side.** Print `fr0gOS_monster_sheets_A4.pdf` for that. Each sheet says which monster it's for and where it goes.

**To go back:** take `HDZGOGGLE`, `develop.sh` and `AR` off the card and restart.

## Set it up your way

Open `AR/room.txt` in any text editor.

| Line | What it does |
| --- | --- |
| `wall 2 skull` | Marker 2 gets a skull. Use `eye`, `maw`, `skull` or `guard`. |
| `wall 3 guard 0.25 0.2 0 -0.03` | The same, with a size and place in metres: 25 cm tall, 20 cm below the black square, 0 to the right, 3 cm back into a doorway. |
| `cubes 48` | Small cubes. `cubes 24` for big ones. |
| `fireballs 1` | `0` if you'd rather they didn't fight back. |
| `respawn_ms 5000` | How long until the next monster, in thousandths of a second. |
| `shade 0` | `1` puts a shadow on the wall behind them. |

## Making the trigger work (advanced)

The goggles need to see your radio's switches. On my setup that takes two modified ExpressLRS builds: one on the radio's internal 2.4 GHz ELRS module, and one on the ELRS backpack inside the goggles. The source is on the [`fr0g-elrs-tx`](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-elrs-tx) and [`fr0g-backpack`](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-backpack) branches.

They aren't in the zip on purpose: ELRS firmware has to match your exact radio, and the wrong one can stop it working. Only try it if you've built ELRS before and know how to recover your radio.

**8.1 also has an early version that needs none of this**, using stock ELRS and a few Betaflight settings. It's switched off, because nobody has tried it on a real quad yet. [See how it works and help test it](../STOCK_TRIGGER.md).

Once your trigger works:

- **Trigger:** channel 9 (AUX 5)
- **Guns:** channel 10 (AUX 6), about 1190 for the shotgun, 1500 for the rocket launcher and 2000 for the minigun
- **Fly in close** to grab ammo and health.
- **Dodge the fireballs** or shoot them down. A hit costs 20 health and cracks your visor. A kill gives 10 back.

## If it doesn't work

- **No monsters:** check the DVR is recording, the marker is flat, well lit and printed at 100%, and `room.txt` is in the `AR` folder.
- **No monsters and no recording:** the SD card may be damaged. Check it for errors on a computer.
- **Monsters wobble:** use two markers each, and more light.
- **Tell me either way:** [open an issue](https://github.com/fr0gzero/frogos/issues) with your goggles, quad, camera and what you saw. A DVR clip is gold. `show.txt`, `alive.txt` and `swap_log.txt` in the `AR` folder help too.

## Known issues

- **The game's sound effects** come from the goggles' own little speaker and sound rough. They'll be off in the next release.
- Monsters on a single marker still wobble a bit, more so from far away or in poor light.

## About this build

It's the build I flew on 24 December 2026. The only thing changed is `room.txt`: mine is laid out for my house, and this one is set up for the marker sheets in the zip.

Built on HDZero's goggle firmware 9.6.0-rc1 (MIT). Monsters, weapons, health packs and sounds from [Freedoom](https://freedoom.github.io/) (BSD licence). Markers are AprilTag 36h11. Not affiliated with HDZero, Happymodel, Betaflight or ExpressLRS.

**fr0gzero** · [Project page](https://github.com/fr0gzero/frogos) · [Patreon](https://www.patreon.com/c/fr0gzero) (optional, everything here is free)
