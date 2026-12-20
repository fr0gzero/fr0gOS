# fr0gOS

Custom Betaflight firmware and a retro-inspired on-screen display (OSD) for the **Frog Zero FPV** fleet.

Built on **Betaflight 2026.6.2**, fr0gOS keeps flight data at the edges of the picture where possible, adds expressive warnings and a little animated frog, and brings an arcade-style personality to everyday freestyle flying.

![LCARS / DS9 OSD preview](fonts/hdzero-ds9/ds9_osd_preview.png)

## Project status

The [changelog](CHANGELOG.md) documents development through **v1.4 r40 (10 November 2026)**. The firmware files and source patches currently checked into this repository are older than that milestone.

| What's available | Revision |
| --- | --- |
| Latest documented development milestone | v1.4 r40 |
| Latest checked-in analog HEX (MK4-1) | v1.3 r30 |
| Latest checked-in HDZero HEX (MK4-2 and MK5-1) | v1.3 r36 |
| Latest checked-in cumulative source patch | v1.3 r30 |

There is no r40 HEX or cumulative r40 patch published in this repository at present. The files below are the repository snapshot, not a claim about which build is currently installed on each quad.

## Fleet / firmware targets

The table describes the hardware configurations represented by the checked-in builds. Physical hardware and installed firmware may have changed since these builds were archived.

| Craft | Recorded configuration | Betaflight target | Video | Repository HEX |
| --- | --- | --- | --- | --- |
| MK4-1 | Air65 rebuild / BETAFPV Matrix 1S 5-in-1 II | `BETAFPVG473_V2` | Analog | [v1.3 r30](builds/mk4-1/fr0gOS_v1.3r30_mk4-1_BETAFPVG473_V2.hex) |
| MK4-2 | Mobula6 HDZero / SPI ELRS 4 | `CRAZYBEEF4SX1280` | HDZero Eco | [v1.3 r36](builds/mk4-2/fr0gOS_v1.3r36_mk4-2_LCARS_CRAZYBEEF4SX1280.hex) |
| MK5-1 | Mobula8 / HDZero Whoop V2 + Nano 90 V2 | `CRAZYBEE473` | HDZero | [v1.3 r36](builds/mk5-1/fr0gOS_v1.3r36_mk5-1_LCARS_CRAZYBEE473.hex) |

## What fr0gOS changes

Features vary by firmware revision, OSD layout and video system. See the [changelog](CHANGELOG.md) for details of individual builds.

- **HUD / telemetry:** battery, current, radio link, flight mode, timer, RPM and G-force, laid out to leave the flight picture clear.
- **Animated frog mascot:** the original hopping DOS mascot evolved into a fixed, expressive 16-bit portrait that reacts to flight events.
- **Arcade scoring:** event log, tricks, combos and post-flight high scores, including personal flight records.
- **Boot and warnings:** BIOS-style startup checks, readable warnings and distinct arming/disarming states.
- **Song mode:** timed song cues and a Songbook editor, with a companion EdgeTX tone pack for the RadioMaster Pocket.
- **DVR stick data:** selected HDZero revisions encode stick positions in OSD glyphs, allowing stick overlays to be reconstructed from recorded footage.

Analog builds use a more limited text-based OSD; HDZero-specific fonts, coloured glyphs and mascot animations require compatible HDZero firmware and assets.

### Visual themes

| Theme | Assets |
| --- | --- |
| DOS / hacker terminal | [hdzero-hacker](fonts/hdzero-hacker/) |
| Mega Drive-inspired arcade | [hdzero-mega](fonts/hdzero-mega/) |
| Star Trek DS9 / LCARS-inspired | [hdzero-ds9](fonts/hdzero-ds9/) |
| Earlier HDZero boot-logo theme | [hdzero](fonts/hdzero/) |

<details>
<summary>Earlier DOS / hacker OSD previews</summary>

![Original hacker OSD](fonts/hdzero-hacker/fr0gOS_hacker_osd_preview.png)

![v1.2 arcade-style animations](fonts/hdzero-hacker/fr0gOS_v12_preview.png)

</details>

### v1.4 development notes

The latest changelog entries describe LCARS layouts, revised HDZero typography and mascot assets, and a right-side telemetry column that adapts to the goggle's reported OSD grid. These describe development through r40, not necessarily features included in the older checked-in binaries.

## Using the archived builds

These are experimental, craft-specific builds, not universal firmware. Before choosing one, identify the actual board revision, gyro, video system and receiver configuration. The HEX, CLI configuration and goggle font must all correspond to the same revision. A newer font or CLI file is not automatically compatible with an older HEX.

Keep a backup of your existing configuration and the original firmware. Review the relevant [Betaflight documentation](https://betaflight.com/docs/) and [changelog](CHANGELOG.md) before using any archived build.

- [MK4-1 firmware](builds/mk4-1/) and [configuration archive](quads/mk4-1/)
- [MK4-2 firmware](builds/mk4-2/) and [configuration archive](quads/mk4-2/)
- [MK5-1 firmware](builds/mk5-1/) and [configuration archive](quads/mk5-1/)

The MK4-2 CLI was shared with the ELRS binding UID removed. Keep personal binding information private.

## Source and tools

The checked-in cumulative patch, [fr0gOS v1.3 r30](patches/fr0gOS-v1.3-r30_betaflight-2026.6.2.patch), is based on upstream [Betaflight 2026.6.2](https://github.com/betaflight/betaflight/tree/2026.6.2). [Patch history](patches/history/) contains earlier revisions and incremental changes. The checked-in source patch does not reproduce the later r36 HEX files or the r40 changelog state.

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
builds/              archived craft-specific HEX files
quads/               configuration backups and CLI archives
patches/             cumulative source patch and history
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
- ELRS packet-rate names follow ExpressLRS 4.x.

Not affiliated with Betaflight, HDZero or ExpressLRS.

**Frog Zero FPV** · [YouTube](https://www.youtube.com/channel/UCaMbE1TOFQS-5a2QIa6XXbg)
