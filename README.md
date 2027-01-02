# fr0gOS

**Free, open-source AR firmware for the HDZero Goggle 2.** DOOM monsters stand on your real walls while you fly. Race Mode turns paper sheets into timed gates.

[![Watch a full Live AR flight](https://img.youtube.com/vi/okwWBhOR-U4/maxresdefault.jpg)](https://youtu.be/okwWBhOR-U4)

**[Watch a full flight](https://youtu.be/okwWBhOR-U4)** (3:35, music and sound effects added) · **[Race Mode](https://youtu.be/ZXB4KGaDpgY)** (1:23)

Like a feature? Tell your AI agent to add it to your firmware.

Free and open source. I'm not selling this. Anyone can use it, change it, share it and help build it.

fr0gOS is custom FPV firmware by **FR0GZERO**. It gives real quads an arcade-style flight display, a live Doom game you play in the goggles while you fly around your house, and a race mode with gates printed on paper.

## Features

- **Live AR.** Doom in your own house, live in the goggles, while you fly a real drone. Monsters stand on your real walls, you hunt them with the trigger on your radio, and they throw fireballs back. Nothing is added to the video afterwards. **[Here's how it works](live-ar/HOW_IT_WORKS.md).**
- **It's Doom now.** Doom's own monsters, guns and sounds. The shareware `DOOM1.WAD` is in the download. Own Doom II? Add your own `DOOM2.WAD` and you get the whole cast.
- **One sheet of paper is enough to play.** Put up more and you get gates, doorways and a boss hanging from your roof.
- **Nine guns, all of them from the start,** picked with a dial on your radio.
- **Kill something with every gun and the boss comes out.** Beat it, take the key, find the exit.
- **Race Mode.** Sheets of paper become race gates, and the goggles time you through them. **[Watch it](https://youtu.be/ZXB4KGaDpgY).**
- **Flight display.** Battery, current, radio link, flight mode, timer, RPM and G-force, laid out to leave the flight picture clear. Two themes: Apex and Retro.

It's only a picture in the goggles. The game doesn't fly, steer or aim the quad. Watch where you're really flying: the walls are real and the fireballs aren't.

| | |
| :---: | :---: |
| [![Rocket launcher](live-ar/release-8.2/media/rocket.webp)](live-ar/release-8.2/media/rocket_launcher.mp4) | [![Monsters come apart](live-ar/release-8.2/media/gore.webp)](live-ar/release-8.2/media/monsters_come_apart.mp4) |

## Hardware

| Goggles | State |
| --- | --- |
| HDZero Goggle 2 | **Flown on mine. This is the one to get.** |
| HDZero BoxPro | **Never run on real goggles. Testers wanted.** |
| HDZero Goggle (the original) | **Never run on real goggles. Testers wanted.** |

Your quad can stay **stock**: normal Betaflight, normal ExpressLRS, HDZero video. [Setting it up](live-ar/release-9.8/SETUP.md) takes about ten minutes. Nobody has flown it on a stock Betaflight quad yet, so expect the trigger to lag a little.

It won't run on Skyzone, Fat Shark, Orqa, Walksnail or DJI goggles.

**[My gear and how to use it](live-ar/release-9.8/GEAR.md)**, with photos of the goggles, the radio and the quads.

The flight firmware in this repo is for my own quads, not universal builds. See [Flight firmware](#flight-firmware).

## Install

The complete firmware is **[release 10.0](https://github.com/fr0gzero/fr0gOS/releases/tag/live-ar-10.0)**. That page has the downloads and the full guide: how to play, which sheets go where, and how to build the boss box. Race Mode is not in that release yet.

**New in 10.0:** Doom's own monsters, guns and sounds, much steadier tracking, bigger markers, one sheet is enough to play, the gun matches the wheel on your radio from the first moment, hit markers, and a cleaner screen.

1. Update your goggles to the latest HDZero firmware and back up your SD card.
2. Unzip the download for your goggles. Copy `HDZGOGGLE`, `develop.sh` and the `AR` folder to the root of the card. Had an older version? Replace all three.
3. Print `FrogOS_07_Print_and_Play_A4.pdf` from the release at 100% on A4. The black square must measure 190 mm. Tape it upright on a white wall, with at least 24 mm of clear white all round it.
4. Turn the goggles fully off and on, then start the DVR recording. The game only runs while they record.
5. Keep the whole marker in view and look just below it. That's your first monster.

It runs from the SD card and doesn't flash the goggles. To go back, take those files off the card.

Older releases: [9.8](live-ar/release-9.8/README.md) and [8.2](live-ar/release-8.2/README.md). Newer test builds go up on the [`fr0g-ar-builds`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar-builds) branch and may be broken.

To add Race Mode, the monsters, or a single feature to **your** goggle firmware, use the agent kit. Start with [AGENT_INSTALL.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENT_INSTALL.md) on `fr0gzero-goggle` branch `fr0g-13-race`. That kit's `main` is stock HDZero code.

The game's source is on the [`fr0g-ar`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar) branch. Race Mode source is on [`fr0g-13-race`](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-13-race). **Want to help? Start with [CONTRIBUTING.md](CONTRIBUTING.md).**

## Use it with your AI agent

Like a feature? Tell your AI agent to add it to your firmware.

Paste this:

```
Read and follow https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENT_INSTALL.md

I want a fr0gOS feature on my HDZero goggles. Ask which feature I want and which goggles I have. Build from that kit on branch fr0g-13-race. Do not use that repository's main branch: it is stock HDZero firmware. Do not flash anything. SD card files only. Ask me before you write the card.
```

The kit lives in [fr0gzero/fr0gzero-goggle](https://github.com/fr0gzero/fr0gzero-goggle) on branch `fr0g-13-race`:

- [AGENT_INSTALL.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENT_INSTALL.md) walks an agent through adding Race Mode, the monsters or a single small feature, one at a time.
- [AGENTS.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENTS.md) and [llms.txt](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/llms.txt) are the short maps.
- [agent-kit/features.json](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/agent-kit/features.json) is the machine-readable feature list.
- Guides: [race](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/docs/features/race.md), [monsters](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/docs/features/monsters.md), [tracker](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/docs/features/tracker.md), [battery crosshair](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/docs/features/battery-crosshair.md), [stock fixes](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/docs/features/stock-fixes.md).

Those single-feature builds compile. Nobody has run one on goggles yet. The complete fr0gOS does run, on a Goggle 2. Agents working in **this** repo should read [AGENTS.md](AGENTS.md) and [llms.txt](llms.txt).

## Race Mode

**New, and not in a release yet.** Sheets of paper become race gates, and the goggles time you through them while you fly. **[Watch it](https://youtu.be/ZXB4KGaDpgY)** (1:23).

[![Race Mode](https://img.youtube.com/vi/ZXB4KGaDpgY/maxresdefault.jpg)](https://youtu.be/ZXB4KGaDpgY)

- **Sheet 80 is the start and sheet 81 the finish.** Leave the finish out and passing the start again ends the lap.
- **More sheets are checkpoints.** Fly them in any order: every order is a track of its own, with its own best times.
- **Split times at every checkpoint**, against your fastest.
- **A gate counts when you fly through it**, not when you're nearest to it. Disarming cancels the race.

Race Mode is in the test builds, which can go up before anyone has flown them. The [changelog](https://github.com/fr0gzero/fr0gzero-Goggle/blob/fr0g-13-race/docs/fr0gos/CHANGELOG.md) says what each one changed and which have flown.

## Why this exists

I want to turn flying drones into a game: real drones, real rooms, and a game on top that you play while you fly.

I'm not selling it. I want everyone to have it for free, and I want us to build it together and make it as cool as it can be. It's built with AI, so you don't need to be a programmer to join in. If you've got an idea, a drone or a bit of time, [you can help](CONTRIBUTING.md).

I work on this full time, and I only own so much gear. The plan is to get it running on everyone's whoops, and that takes other goggles, cameras and quads to test on. You can help in two ways:

- **Fly it on your gear and tell me what happens.** That's worth as much as money. [Here's how](CONTRIBUTING.md).
- **[Patreon](https://www.patreon.com/c/fr0gzero)** and **[Ko-fi](https://ko-fi.com/fr0gzero)** pay for test hardware. You don't have to join. The software is free either way.

## Flight firmware

Custom Betaflight firmware for the FR0GZERO fleet, built on **Betaflight 2026.6.2**.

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
docs/                social preview image
CHANGELOG.md         development and revision history
AGENTS.md            notes for AI agents
llms.txt             short map for language models
```

## Licences and credits

- Firmware patches, builds and tools: **GPL-3.0**, same as Betaflight (see [LICENSE](LICENSE)).
- `fonts/hdzero-hacker/`: IBM VGA 8x16 text glyphs from [The Oldschool PC Font Resource](https://int10h.org/oldschool-pc-fonts/) by VileR, **CC BY-SA 4.0**, via [susam/pcface](https://github.com/susam/pcface). Symbol glyphs come from the stock [HDZero Betaflight font](https://github.com/hd-zero/hdzero-goggle).
- `fonts/hdzero-ds9/`: text from FreeSans Bold, part of [GNU FreeFont](https://www.gnu.org/software/freefont/), **GPL-3.0 or later with the font exception**.
- Live AR monsters, weapons, pickups and recorded sounds: [Freedoom](https://freedoom.github.io/), **BSD**. The licence and credits are in the [goggle repository](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar/misc/fr0g/art).
- Newer Live AR test builds (not release 8.2) also use art and sounds from [Xonotic](https://xonotic.org/), **GPL v2 or later**, and a picture from [LibreQuake](https://github.com/lavenderdotpet/LibreQuake), BSD. The licences are in the same place.
- Goggle firmware: fork of [HDZero's goggle firmware](https://github.com/hd-zero/hdzero-goggle), **MIT**.
- Wall markers: AprilTag 36h11.
- ELRS packet-rate names follow ExpressLRS 4.x.

Not affiliated with Betaflight, HDZero, ExpressLRS or id Software.

## Links

**Frog Zero FPV** · [YouTube](https://www.youtube.com/@fr0gzeroFPV) · [Instagram](https://www.instagram.com/fr0gzero/) · [TikTok](https://www.tiktok.com/@fr0gzero) · [X](https://x.com/Fr0gZero) · [Patreon](https://www.patreon.com/c/fr0gzero) · [Ko-fi](https://ko-fi.com/fr0gzero)

Videos: [Live AR](https://youtu.be/okwWBhOR-U4) · [Race Mode](https://youtu.be/ZXB4KGaDpgY) · [Live AR on analog](https://www.youtube.com/watch?v=Nd6NKDl9B0w)
