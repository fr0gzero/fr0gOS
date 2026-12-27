# fr0gOS

**Free and open source. I'm not selling this.** Anyone can use it, change it, share it and help build it. Nothing here is locked behind a payment.

fr0gOS is custom FPV firmware by **FR0GZERO**. It gives real quads an arcade-style flight display, and now a live monster game you play in the goggles while you fly around your house.

## Why this exists

I want to turn flying drones into a game: real drones, real rooms, and a game on top that you play while you fly.

I'm not selling it. I want everyone to have it for free, and I want us to build it together and make it as cool as it can be. It's built with AI, so you don't need to be a programmer to join in. If you've got an idea, a drone or a bit of time, [you can help](CONTRIBUTING.md).

I work on this full time, and I only own so much gear. The plan is to get it running on everyone's whoops, and that takes other goggles, cameras and quads to test on. You can help in two ways:

- **Fly it on your gear and tell me what happens.** That's worth as much as money. [Here's how](CONTRIBUTING.md).
- **[Chip in on Patreon](https://www.patreon.com/c/fr0gzero).** It pays for test hardware and gets you direct access to me. You don't have to join. The software is free either way.

## fr0gOS Live AR

Monsters teleport onto your real walls, live in the goggles, while you fly. You hunt them with the trigger on your radio, and they throw fireballs back. The monsters aren't added to the video afterwards. **[Here's how it works](live-ar/HOW_IT_WORKS.md)**, and what went wrong along the way.

**[Watch a full flight](https://www.youtube.com/watch?v=okwWBhOR-U4)** (3:35, with music and sound effects added), or [the same game on analog](https://www.youtube.com/watch?v=Nd6NKDl9B0w).

| | |
| :---: | :---: |
| [![Rocket launcher](live-ar/release-8.2/media/rocket.webp)](live-ar/release-8.2/media/rocket_launcher.mp4) | [![Monsters come apart](live-ar/release-8.2/media/gore.webp)](live-ar/release-8.2/media/monsters_come_apart.mp4) |

- **Four monsters:** the eye, the maw, the flying skull and the armoured guard. They're made of little cubes and come apart where you shoot them.
- **Three guns:** shotgun, minigun and rocket launcher, all loaded from the start.
- **Fly in close to grab ammo and health packs.** Leave them and they're gone.
- **Dodge the fireballs.** A monster rears up before it throws. Move, or shoot the fireball down. Each hit costs 20 health, each kill gives 10 back, and at zero you start again.
- **The frog in the corner plays along.** His face lights up with your muzzle flash.
- On MK5-1, the quad's own front LEDs fire as the muzzle flash.

It's only a picture in the goggles. The game doesn't fly, steer or aim the quad. Watch where you're really flying: the walls are real and the fireballs aren't.

**What it runs on today**

| Part | Supported now |
| --- | --- |
| Goggles | HDZero Goggle 2 |
| Camera and quad | HDZero: Nano 90 V2 on a Mobula 8 (MK5-1). Analog: Caddx Ant on an Air65 (MK4-1). Other lenses need measuring first. |
| Trigger | AUX 5 (channel 9). Stock ELRS on HDZero, modified ELRS on analog |
| Weapon | AUX 6 (channel 10): low for the shotgun, middle for the rocket launcher, high for the minigun |
| Walls | A printed AprilTag 36h11 marker, black square 170 mm wide |

**Try it: [download release 8.2](https://github.com/fr0gzero/frogos/raw/main/live-ar/release-8.2/fr0gOS_Live_AR_8.2_HDZero_Goggle_2.zip)** ([everything that's new, my drone and hardware, and what will work on yours](live-ar/release-8.2/README.md))

**New in 8.2:** shooting with stock ELRS, and it runs on analog. Also new since 7.2: monsters made of cubes that you can shoot to pieces, two new monsters, a rocket launcher, health packs, and monsters that hold far steadier on the wall. [Release 7.2](live-ar/release-7.2/README.md) is still there if you want it.

It runs from the SD card and doesn't flash the goggles. It's experimental and has only been tested on one set of goggles, so do your first try with the props off.

1. Back up your goggle SD card.
2. Unzip the download and copy `HDZGOGGLE`, `develop.sh` and the `AR` folder to the root of the card.
3. Print markers 0 to 3 from the [marker sheets](live-ar/fr0gOS_markers_A4.pdf) at 100% on matte paper. Check the black squares measure 170 mm, then stick each one flat on a wall, right way up, anywhere you like. A monster hangs under each. Marker 3 is the guard: put its middle 1.18 m off the floor and he'll stand on it. For steadier monsters, use the sheets in the next section instead.
4. Turn the goggles fully off and on, then start the DVR recording. The game only runs while the goggles are recording.

**Shooting on HDZero works with stock ELRS.** Put your trigger on AUX 5 and your gun switch on AUX 6, then paste three lines into Betaflight. It prints your switches in the OSD, and the goggles read them from there. It's brand new and hasn't been tried on a real quad yet, so expect some lag. [Set it up here](live-ar/STOCK_TRIGGER.md).

**Shooting on analog still needs modified ELRS** on the radio and the goggles' backpack. [Details here](live-ar/release-8.2/README.md#shooting-on-analog).

To go back, take the `AR` folder, `HDZGOGGLE` and `develop.sh` off the card and put back anything you had there before.

Newer test builds are on the [`fr0g-ar-builds`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar-builds) branch. They can go up before I've flown them and may be broken.

**Steadier monsters: two or four markers each**

With one marker, the monster is only as steady as that marker looks from where you are. Put markers around it and it holds still much better.

1. Print the [labelled monster sheets](live-ar/fr0gOS_monster_sheets_A4.pdf). Each one says which monster it's for and where it goes.
2. **Monsters A to D** use two sheets, left and right, level with each other and 1 m apart, middle to middle.
3. **Monster E** uses four sheets: 1 m across and 0.9 m down, middle to middle.
4. Within about 5 cm is close enough. The game works out the rest while you fly.

Leave gaps between the monsters, and don't put the same marker up twice. `room.txt` already has all of these set up. To change a monster or the spacing, edit its `ring` line. To play without fireballs, set `fireballs 0`.

The game's source is on the [`fr0g-ar`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar) branch. **Want to help? Start with [CONTRIBUTING.md](CONTRIBUTING.md).**

## Flight firmware

Custom Betaflight firmware for the FR0GZERO fleet, built on **Betaflight 2026.6.2**.

![The Apex and Retro flight displays](live-ar/release-8.2/media/theme.webp)

The goggles draw the flight display now, in two themes: Apex and Retro. That part lives in the [goggle repository](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar). The firmware here runs on the quads.

| Craft | Recorded configuration | Betaflight target | Video | Newest HEX here |
| --- | --- | --- | --- | --- |
| MK5-1 | Mobula8 / HDZero Whoop Lite + Nano 90 V2 | `CRAZYBEE473` | HDZero | [4.3](builds/mk5-1/fr0gOS_4.3_mk5-1_CRAZYBEE473.hex), flown 23 December 2026 |
| MK4-1 | Air65 rebuild / BETAFPV Matrix 1S 5-in-1 II | `BETAFPVG473_V2` | Analog | [v1.3 r30](builds/mk4-1/fr0gOS_v1.3r30_mk4-1_BETAFPVG473_V2.hex), older than the quad |
| MK4-2 | Mobula6 HDZero / SPI ELRS 4 | `CRAZYBEEF4SX1280` | HDZero Eco | [v1.3 r36](builds/mk4-2/fr0gOS_v1.3r36_mk4-2_LCARS_CRAZYBEEF4SX1280.hex), older than the quad |

These are builds for my own quads, not universal firmware. Don't flash one unless your board matches.

**MK5-1 4.3:** the [full source patch](patches/fr0gOS-4.3_mk5-1_betaflight-2026.6.2.patch) and [front LED settings](quads/mk5-1/fr0gOS_4.3_front_leds_cli.txt) are included. The [changelog](CHANGELOG.md) covers 4.3 and the older v1.x builds. Releases between v1.4 and 4.3 aren't written up yet.

## What fr0gOS changes

Features vary by firmware revision, OSD layout and video system. See the [changelog](CHANGELOG.md) for details of individual builds.

- **HUD / telemetry:** battery, current, radio link, flight mode, timer, RPM and G-force, laid out to leave the flight picture clear.
- **Animated frog mascot:** the original hopping DOS mascot evolved into a fixed, expressive 16-bit portrait that reacts to flight events.
- **Arcade scoring:** event log, tricks, combos and post-flight high scores, including personal flight records.
- **Boot and warnings:** BIOS-style startup checks, readable warnings and distinct arming/disarming states.
- **Song mode:** timed song cues and a Songbook editor, with a companion EdgeTX tone pack for the RadioMaster Pocket.
- **DVR stick data:** selected HDZero revisions encode stick positions in OSD glyphs, allowing stick overlays to be reconstructed from recorded footage.

Analog builds use a more limited text-based OSD; HDZero-specific fonts, coloured glyphs and mascot animations require compatible HDZero firmware and assets.

### Older on-quad themes

These are from before the goggles drew the display. They still work with the older builds, but they're not being developed.

| Theme | Assets |
| --- | --- |
| DOS / hacker terminal | [hdzero-hacker](fonts/hdzero-hacker/) |
| Mega Drive-inspired arcade | [hdzero-mega](fonts/hdzero-mega/) |
| LCARS-inspired | [hdzero-ds9](fonts/hdzero-ds9/) |
| Earlier HDZero boot-logo theme | [hdzero](fonts/hdzero/) |

<details>
<summary>Pictures of the older themes</summary>

![LCARS-inspired OSD](fonts/hdzero-ds9/ds9_osd_preview.png)

![Original hacker OSD](fonts/hdzero-hacker/fr0gOS_hacker_osd_preview.png)

![v1.2 arcade-style animations](fonts/hdzero-hacker/fr0gOS_v12_preview.png)

</details>

### v1.4 development notes

The latest changelog entries describe LCARS layouts, revised HDZero typography and mascot assets, and a right-side telemetry column that adapts to the goggle's reported OSD grid. These describe development through r40, not necessarily features included in the older checked-in binaries.

## Using the older builds

These are experimental, craft-specific builds, not universal firmware. Before choosing one, identify the actual board revision, gyro, video system and receiver configuration. The HEX, CLI configuration and goggle font must all correspond to the same revision. A newer font or CLI file is not automatically compatible with an older HEX.

Keep a backup of your existing configuration and the original firmware. Review the relevant [Betaflight documentation](https://betaflight.com/docs/) and [changelog](CHANGELOG.md) before using any archived build.

- [MK4-1 firmware](builds/mk4-1/) and [configuration archive](quads/mk4-1/)
- [MK4-2 firmware](builds/mk4-2/) and [configuration archive](quads/mk4-2/)
- [MK5-1 firmware](builds/mk5-1/) and [configuration archive](quads/mk5-1/)

The MK4-2 CLI was shared with the ELRS binding UID removed. Keep personal binding information private.

## Source and tools

### Build MK5-1 4.3

From the root of a fr0gOS checkout:

```sh
git clone --branch 2026.6.2 --depth 1 https://github.com/betaflight/betaflight.git
cd betaflight
git submodule update --init --depth 1 src/config
git apply ../patches/fr0gOS-4.3_mk5-1_betaflight-2026.6.2.patch
make arm_sdk_install
make CRAZYBEE473 EXTRA_FLAGS="-DUSE_LED_STRIP -DUSE_FR0G_MUZZLE_FLASH"
```

### Older source

The older cumulative patch, [fr0gOS v1.3 r30](patches/fr0gOS-v1.3-r30_betaflight-2026.6.2.patch), is based on upstream [Betaflight 2026.6.2](https://github.com/betaflight/betaflight/tree/2026.6.2). [Patch history](patches/history/) contains earlier revisions and incremental changes. The checked-in source patch does not reproduce the later r36 HEX files or the r40 changelog state.

### Build the archived r30 source

From the root of a fr0gOS checkout, start with a fresh Betaflight 2026.6.2 clone. Do not apply the top-level cumulative r30 patch on its own: it fails on this clean base. Apply the cumulative r27 patch and then the three increments in order.

```sh
(
  set -eu
  git clone --branch 2026.6.2 --depth 1 https://github.com/betaflight/betaflight.git
  cd betaflight
  git submodule update --init --depth 1 src/config
  test "$(git rev-parse HEAD)" = e0b7bb01b17b21351057e9ead2d1ab39dd44fa16
  test "$(git -C src/config rev-parse HEAD)" = 3a406c5c30c20d7c3bc7dd5ed547cca961baf0a9

  p=../patches/history/fr0gOS-v1.3
  git apply "${p}-r27_betaflight-2026.6.2.patch"
  for step in r27_to_r28 r28_to_r29 r29_to_r30; do
    git apply "$p-$step.patch"
  done
  git diff --check
)
```

Then run these from the new `betaflight/` directory. Install the Arm SDK once, then run the `make CONFIG=...` command for your target:

```sh
make arm_sdk_install
make CONFIG=BETAFPVG473_V2
make CONFIG=CRAZYBEE473
make CONFIG=CRAZYBEEF4SX1280 EXTRA_FLAGS=-DUSE_ELRSV4
```

This patch sequence was verified on a clean checkout, and all three commands produced r30 HEX files with Arm GCC 13.3.1 on Linux. No hardware was flashed or flight-tested, and these are not the archived r36 binaries.

For r36 and r40, matching source patches would need to be published before those builds can be reproduced from this checkout.

Supporting tools include:

- [Font builder](tools/build_hacker_font.py) and [mascot/glyph baking](tools/bake_v3.py)
- [HDZero CLI generator](tools/make_hd_cli.py) and [analog CLI generator](tools/make_analog_cli.py)
- [OSD preview renderer](tools/preview_osd.py)
- [DVR stick-code decoder](tools/stickcode_decode.py)
- [Songbook](tools/songbook/) and [radio assets](radio/)

## Repository structure

```text
live-ar/             printable wall markers for the game
builds/              archived craft-specific HEX files
quads/               configuration backups and CLI archives
patches/             source patches and history
fonts/               HDZero font and mascot assets
logos/               analog and HDZero boot logos
radio/               EdgeTX radio assets
songs/               song cue assets
tools/               font builders, CLI generators and previews
CHANGELOG.md         development and revision history
```

## Licences and credits

- Firmware patches, builds and tools: **GPL-3.0**, same as Betaflight (see [LICENSE](LICENSE)).
- `fonts/hdzero-hacker/`: IBM VGA 8x16 text glyphs from [The Oldschool PC Font Resource](https://int10h.org/oldschool-pc-fonts/) by VileR, **CC BY-SA 4.0**, via [susam/pcface](https://github.com/susam/pcface). Symbol glyphs come from the stock [HDZero Betaflight font](https://github.com/hd-zero/hdzero-goggle).
- `fonts/hdzero-ds9/`: text from FreeSans Bold, part of [GNU FreeFont](https://www.gnu.org/software/freefont/), **GPL-3.0 or later with the font exception**.
- Live AR monsters, weapons, pickups and recorded sounds: [Freedoom](https://freedoom.github.io/), BSD licence. The licence and credits are in the [goggle repository](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar/misc/fr0g/art).
- Newer Live AR test builds (not release 8.2) also use art and sounds from [Xonotic](https://xonotic.org/), **GPL v2 or later**, and a picture from [LibreQuake](https://github.com/lavenderdotpet/LibreQuake), BSD. The licences are in the same place.
- Goggle firmware: fork of [HDZero's goggle firmware](https://github.com/hd-zero/hdzero-goggle), MIT.
- Wall markers: AprilTag 36h11.
- ELRS packet-rate names follow ExpressLRS 4.x.

Not affiliated with Betaflight, HDZero, ExpressLRS or id Software.

**Frog Zero FPV** · [YouTube](https://www.youtube.com/channel/UCaMbE1TOFQS-5a2QIa6XXbg) · [Patreon](https://www.patreon.com/c/fr0gzero)
