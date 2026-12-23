# Changelog

All builds are on Betaflight 2026.6.2.

Radio: `radio/` has the EdgeTX tone pack for the Pocket (deadmau5-style synth tones instead of voice). v3, 2026-11-08: half the volume, darker, shorter, single echo.

## Live AR 2.0 - 2026-12-23 - the monsters fight back

Tested on recorded flights and on a PC. Not flown yet.

- Monsters teleport in and burn away, instead of popping in and out in one frame.
- They throw fireballs. Dodge them, shoot them down or lose health.
- New rules: start with the shotgun, earn the chaingun, then shells and bullets drop half and half.
- New ammo and health panels, and new pickups for shells, bullets and the chaingun.
- The frog reacts: gritted teeth when you shoot, a grin for a kill, a big smile for ammo, seeing stars when you're hit.
- Two or four markers can now hold one monster, which keeps it much steadier. When only one of them can be read, the game looks for its partner where it should be.
- Faster drawing: 1.3 to 4.4 ms for a picture with monsters in it, down from 8 to 12. Measured on the goggles one build before this one, so without the new effects.

## 4.3 (MK5-1) - 2026-12-23 - front lights and a muzzle flash

- **Front LEDs** on the LED pad (PB9). SC picks the light: up off, middle high beams, down police. SE fires a white muzzle flash, held for one burst per shot at the pace of the gun in the goggles.
- Betaflight's own LED code does all the timing and sending. fr0gOS only picks the colours. Earlier test builds (3.7 to 4.1) sent the LEDs their data a different way, and the LEDs froze a second or two after power-up. The exact cause isn't known.
- The lights read the switches and nothing else. They don't affect how the quad flies.
- Settings are in `quads/mk5-1/fr0gOS_4.3_front_leds_cli.txt`. Full source: `patches/fr0gOS-4.3_mk5-1_betaflight-2026.6.2.patch`.

Releases between v1.4 r40 and 4.3 aren't written up here yet.

## v1.3 — summary

Fleet on **r30**; Four Dash Two is on **r31** (goggle-frog mascot). Four Dash Two's goggles need the **r31 mascot font** (`fonts/hdzero-mega`); the rest need the **r27+** font. Quads: Four Dash Two (Mobula 6 HDZero, CRAZYBEEF4SX1280), Five Dash One (Mobula 8 HDZero, CRAZYBEE473), Four Dash One (Air65 analog, BETAFPVG473_V2).

What v1.3 is, across all the point releases:
- **DOS / hacker HDZero OSD** — craft name, black-bar telemetry, phosphor-green/amber/red colour map.
- **Event log + combo system** — rolling feed, combo meter kept to 5 cells (count line + a `=====`/`COMBO` time-left bar under it), crash breaker animation, BEST COMBO, high-score screen.
- **Trick / crash engine** — FLIP, ROLL, SPIN, LOOP, ZOOM, PERCH, CLIP. Tricks must be *flown* (stick-confirmed). Crash and perch run on physics — contact force = accel − prop thrust (from RPM) — and **CRASH only fires when the quad actually stops flying**. ORBIT and TRIPY removed (need GPS). `debug_mode = FROG` logs it all to blackbox for tuning.
- **The frog** — hops the side bars, drops to the low-battery spot at 3.44 V/cell, acts out events, ARMED-style transitions.
- **Song mode** — cues on AUX5 (count-in, drops, choruses, text), plus the **Songbook** tool: zoomable timeline, type-anywhere notes, multi-line cues, title/artist intro, overlapping cues on their own lines, and an EdgeTX radio pack.
- **Stick code** — the four stick positions written into the bottom OSD bars as dim glyphs, read back off the DVR by `tools/stickcode_decode.py` for a later stick overlay.
- **Analog (Four Dash One)** — the log, combo, tricks, crash, song cues and high-score, minus the frog, colour and stick code (NTSC 30×13).

The **goggle-frog mascot** (r31, Four Dash Two): a smiling HDZERO-goggled frog that lives as a fixed 2×2 block top-left and animates in place — idle blinks/glances/breathing, and reactions to what you fly (FLIP→pumped, ROLL→whoa, SPIN→dizzy, PUNCH/ZOOM→excited, PERCH→grin, CRASH→KO then seeing stars, turtle→upside-down). 17 frames baked into the goggle font (`fonts/hdzero-mega/`, 68 glyphs, round-trip verified); it replaces the old hopping frog. Needs the `fonts/hdzero-mega` font on the goggle SD card.

**16-bit Mega Drive palette** (r31, Four Dash Two): the DOS phosphor-green swapped for clean white text with black outlines, warnings in Mega Drive gold (#ffd400), critical in red; the craft name renders in gold as the nameplate. Baked into `fonts/hdzero-mega`. (A solid blue fill behind the nameplate would need its own 41-glyph set, which won't fit alongside the mascot in the single 256-glyph bank — gold-on-black is the nameplate for now.)

**LCARS / DS9 Ops font** (Four Dash Two, `fonts/hdzero-ds9`): the Star Trek DS9 phase, stage 1 — a condensed Starfleet-style alphabet (`build_hacker_font.py` gained a `FROG_FONT=<ttf>` + `FROG_SQUEEZE` path that renders the alphabet from a TrueType face instead of the VGA bitmap) in the LCARS "Ops" palette: amber readouts (#ffb24a), lavender accents/nameplate (#bea2e8), red critical (#e0533c). Slots/charmap identical to the other fonts, so **it runs on the current r32 hex — pure font swap, no reflash of firmware.** Mascot unchanged. Stage 2 (the LCARS elbow/rail frame drawn with block glyphs) is the next firmware step.

## v1.4 r40 - 2026-11-10 (fleet) - right column sizes itself to the goggle's grid
- **Grid-size independent right column.** The goggle reports its OSD grid at runtime (MK5-1 is **50x18**, not the 53x20 I'd assumed). The right LCARS column was hard-coded for 53 wide, so on a 50-wide grid its values ran off the edge. It now anchors to the live `frogCols`: label at `cols-7`, value at `cols-4`, so it sits in the right black bar on any goggle size. Left column already anchored at 0.
- Armed timer shortened `00:00` -> `0:00` (strip leading zero) to fit the narrow right bar.
- Clean no-outline font (FROG_OUTLINE=0) is the shipping DS9 font; complete 5-1 CLI hides the centre warnings and sets small_angle=180.

## v1.4 r39 - 2026-11-10 (fleet) - arm at any attitude + right column de-mirrored
- **Arm at any attitude, no exceptions.** `DEFAULT_SMALL_ANGLE` forced to **180** for all fr0gOS builds (was 25, or 180 only under `USE_RACE_PRO`). The angle arming gate is effectively off — toss launches, mid-air re-arms, upside-down arming all work. Live equivalent without a reflash: `set small_angle = 180` / `save`. Built for 4-1 (BETAFPVG473_V2), 5-1 (CRAZYBEE473), 4-2 (CRAZYBEEF4SX1280).
- The right LCARS column is **de-mirrored**: label inner (col 45), value after (col 48), left-aligned exactly like the left column, instead of value-inner/label-outer. Fixes the mirror collision that was eating the first letter of the labels on the goggle (`THR`→`HR`, `LQ`→`Q`, `RPM` garbled) and pushing long values back into the video. Everything now sits cleanly inside the right bar (cols 45-52). Firmware-only — same R38 font and CLI, just reflash. (HD quads only; 4-1 is analog.)

## v1.4 r38 - 2026-11-10 (MK4-2, MK5-1) - high-res anti-aliased FreeSans font; live stick overlay removed
- **New high-res font** (`fonts/hdzero-ds9`, FreeSans Bold). `build_hacker_font.py` gained a `FROG_AA=1` mode: the alphabet, numbers and colour maps are now rendered **anti-aliased** (smooth amber→black edges) instead of 1-bit, keeping the black outline for readability over video. Much cleaner, higher-res look; pure font swap, no reflash needed just for the font. Baked with `FROG_FONT=FreeSansBold FROG_SQUEEZE=0.92 FROG_AA=1`.
- **Live stick overlay removed.** The r37 custom stick boxes (`OSD_FROG_STICKL/R`) are gone — element, glyphs, CLI settings and all. In their place the **stick-data glyphs** return: the four stick positions encoded as dim three-band glyphs on the bottom OSD row (`frogStickCodeLine`), read back off the DVR by `tools/stickcode_decode.py`. `bake_v3.py` bakes the trimmed 12-frame mascot while **reserving** the 8 stick-data slots so both survive.
- `radioModes` moved back under `USE_OSD_STICK_OVERLAY`. LCARS element now emits two extra calls for the left/right stick-code lines on the bottom row.
- Note: the `RSSI!`/`LQ 0` seen on 4-2 was a genuine no-link (receiver bind), not an OSD bug — LQ reads straight from `rxGetLinkQualityPercent()`.

## v1.4 r37 - 2026-11-10 (MK4-2, MK5-1) - trimmed idle mascot, functional boot screen, custom high-res stick overlay
- **Custom high-res stick overlay** (headline). Betaflight's low-res sprite overlay is replaced by a bespoke element (`OSD_FROG_STICKL` / `OSD_FROG_STICKR`). Each stick is a 3×3 glyph box; every cell holds a dot at one of 4×4 sub-positions, so the gimbal reads to **a 12×12 grid per box** — far finer than the stock sprite. The live dot is bright cyan; the last few positions leave a **dim trace** so fast flicks show their path. Reads `rcData` every render (honours `overlay_radio_mode`); samples the trail every ~40 ms. Positioned by CLI (`osd_frog_stickl_pos` / `osd_frog_stickr_pos`); the stock overlay is turned off. New glyph set baked into the frog pool: 16 bright + 16 dim dots + 1 crosshair.
- **Mascot trimmed to 12 idle-focused frames** (was 17). Dropped the roll/spin reactions (whoa/dizzy, already unused) and the extra reaction frames (exclgrin/hurt/stars); PUNCH/CLIP/big-G now remap to pumped/KO. The freed ~20 glyph slots went to the stick overlay. The **idle loop is richer**: a ~14 s bench cycle with slow breathing, single + double blinks, a glance sweep, curious up/down looks and a quick grin.
- **Boot screen is now purely functional** — the hopping frog along the header is gone. It types out each check line, runs an **elaborate two-wheel counter-rotating ASCII spinner** while waiting, then reports OK/WAIT/FAIL in colour, line by line. Longer per-line timing and a **~3.5 s tail hold** so the full checklist sits on screen at the start of DVR clips (arming cuts it short).
- Font + headers rebuilt by `tools/bake_v2.py` (`fonts/hdzero-ds9`): frog pool exactly full at 85/85 (48 mascot + 33 stick + 4 LCARS caps). LCARS cap-block glyphs baked in (`frog_caps.h`) for the next column pass.

## v1.3 r36 - 2026-11-10 (MK4-2, MK5-1) - LCARS: right column pulled in from the cropped goggle edge; centre decluttered (CLI hides crosshair/arming, moves warnings)

## v1.3 r35 - 2026-11-10 (MK4-2) - LCARS stage 2, first flyable build
- The frog tag element is now the **LCARS driver**: two side columns, one reading per row (label + value), the right column mirrored (labels outer / values inner). Left = mascot + craft + power group (VBAT/CELL/mAh/AMP/TEMP) + combat log + combo. Right = flight (MODE/AIR/ARM) + link (LQ) + motion (THR/RPM/G). Temp coloured by the 75/90 thresholds; labels in the accent colour.
- Live stick boxes are Betaflight's stick overlay, placed in the column bottoms via CLI (`lcars_setup_cli.txt`): hide the old separate elements so they don't double-draw, position the two overlays.
- **Not in this build yet** (next iteration): RATE / VTX / VTX-power values (need the ELRS rf-mode + VTX reads), the solid colour caps/dividers (need block glyphs baked into the font), and the quiet critical-battery red-alert scheme. Positions will get nudged from flight test.
- Reuses the existing mascot, combat-log feed, combo and colour-map helpers; the old stick-code and song-cue drawers are retired (kept, unbuilt).

## v1.3 r34 - 2026-11-10 (MK4-2, MK5-1) - FLIP-only tricks, boot-hop entry fix
- Trick detection now posts **FLIP only** (pitch). ROLL and SPIN are removed, so orbits and rolls no longer throw false ROLL/SPIN events. PERCH, CLIP, LOOP and CRASH are unchanged.
- The boot frog **skips the CRT power-on** and just hops in — the power-on glyphs (0xA0-0xA7) are overwritten by the goggle mascot and were glitching on entry.
- Firmware only; same font.

## v1.3 r33 - 2026-11-10 (MK4-2, MK5-1) - core-temp out of the warnings line, static colour readout
- Core temperature no longer flashes "HOTxx" in the shared warnings line (it was crowding out every other warning). Clear it from the warn bitmask: `set osd_warn_bitmask = 794495` (drops bit 7, the core-temp warning).
- The **core-temp element is now a static colour readout**: green under 75°, orange 75-90°, red over 90° — via the severity colour map, no blinking. Show it with `set osd_core_temp_pos = 2432` (left column under the pack group; drag it in the Configurator OSD tab to taste). On the DS9 font the "orange" band renders as the DS9 lavender accent, red stays red.
- Firmware only (new hex for both quads); the colour comes from the existing glyph colour map, no font change.

## v1.3 r32 - 2026-11-10 (MK4-2) - boot-frog bleed fix (firmware only, no font change)
- The boot frog hops across the header as before, then **exits** instead of sitting and playing its idle / blink / celebrate poses. Those pose glyphs live in slots the goggle mascot now overwrites, so the old end-animation was drawing mascot fragments ("bleeding out"). CRT power-on and the hop are untouched.
- Same hdzero-mega goggle font as r31 — just reflash the hex.

## v1.3 r31 - 2026-11-10 (MK4-2) - goggle-frog mascot; needs the hdzero-mega goggle font
- **Goggle-frog mascot** replaces the hopping frog: a fixed 2×2 block top-left (HD only) that animates in place. Idle plays blinks, left/right/up/down glances and breathing on a ~6 s loop (slower, happier on the bench while disarmed). Events drive reactions for ~1.4 s: ROLL→whoa, FLIP→pumped, SPIN→dizzy, LOOP/ZOOM→pumped, PUNCH→excited grin, PERCH→grin, CLIP / big-G→hurt. CRASH plays KO then "seeing stars" (~2.2 s). Turtle mode (crash-flip active) shows the upside-down frame for as long as it's active.
- 17 frames are baked into the goggle font as 68 unique glyphs (identical cells, like the goggles, share a glyph); `src/main/osd/frog_mascot.h` maps each frame to its 4 cell glyphs. Round-trip verified against the baked font.
- The event log shifts down one row to sit under the mascot; combo, stick code and song cues follow. The old `frogTick` hopping code is retired (kept in-tree, unbuilt) — no bar-hopping, low-batt drop or ledge wandering while the mascot is up.
- **16-bit palette**: `build_hacker_font.py` gained a `FROG_PALETTE=mega` switch — base text white, warnings gold (#ffd400), critical red (#ff3b3b), scramble a dim blue-grey. `fonts/hdzero-mega` is rebuilt on this palette (slots/charmap identical to the green font, so no firmware charmap change). The craft-name element now sets WARNING severity so the nameplate renders gold (on the green builds that reads as amber — harmless).
- **Flash the `fonts/hdzero-mega` font to the goggle SD card** — the mascot glyphs live in the frog slot pool and the text is now white, so the old r27+ green font won't match. Four Dash One and Five Dash One keep the green font + r30.

## v1.3 r30 - 2026-11-08 (MK4-1, MK4-2, MK5-1) - same goggle font, MK4-1 CLI adds debug_mode FROG
- **CRASH only when it actually stops flying** (r29 went off mid-flight on MK4-2). After a hit it's a CRASH only if it comes to rest upside down / on its side, comes to rest at all after a tumble, or you disarm / turtle while it isn't upright. Tumbles you fly out of, hard hits and "still pressing on something" no longer count; a hit you fly away from is a CLIP.
- The prop thrust estimate now goes through the same 25 Hz filter as the accel, so a punch or a throttle chop can't open a gap between them that looks like a hit.
- Hit threshold 3 G of contact (was 2.5) or 700 deg/s unasked rotation (was 600); tumble needs 0.3 s (was 0.2); 3 s to settle.
- Simulated flights: 18 / 18 (adds a tumble you recover from and a bump followed by sloppy fast cruising).

## v1.3 r29 - 2026-11-08 (MK4-1, MK4-2, MK5-1) - same goggle font and CLI as r27
- **Crash, perch and the new CLIP are worked out from physics, not G alone.** The accelerometer feels everything pushing on the quad except gravity; in the air that's only the props, and their thrust follows RPM squared (bidirectional DShot). So *contact force = accel - prop thrust* sits near 0 G the whole time it flies, however hard you fly, and anything left over is something touching it. The thrust scale is learned in flight. The other tell is rotation the sticks didn't ask for.
  - Hit: 2.5 G+ of contact, or 600 deg/s+ of rotation you didn't ask for. Then within 2 s it's a **CRASH** (tumbles, comes to rest upside down or on its side, rests after a 6 G+ hit, stays jammed against something, or you disarm / turtle while it isn't sitting upright), a **PERCH** (comes to rest upright: a firm landing) or a **CLIP** (the props carry it again with no contact: you hit something and flew on).
  - Soft PERCH: upright, still, 1 G with the props near idle for 0.5 s. In the air idle props mean free fall, so that can only be something holding it up. Hovering no longer looks like a perch.
- **ORBIT and TRIPY are gone** (without GPS they can't be told from a wide turn).
- **Tricks have to be flown:** the sticks must be asking for that axis for most of the 360, so crash tumbles never count as FLIP / ROLL / SPIN.
- `set debug_mode = FROG` logs the detector to blackbox (thrust G, contact G, hit G, unasked deg/s, state, learned scale, accel Z, events) for tuning on real flights. `tools/sim/frog_physics_test.c` runs the detector against 16 simulated flights (hover, cruise, dive, punch, flips with snap stops, clip, perch, firm landing, crashes, disarms): all pass.

## v1.3 r28 - 2026-11-08 (MK4-1, MK4-2, MK5-1) - same goggle font as r27, no CLI changes
- **Combo meter keeps to 5 cells.** The time-left meter moved off the count line (it ran out into the picture). It now sits on the line under the count: `=====` below X5, and from X5 the letters of `COMBO` itself, one cell burning off the right every 0.8 s, red in the last second.
- **ORBIT actually fires.** The patient orbit counter follows the compass heading instead of the yaw gyro: leaned into an orbit, the yaw axis only sees cos(lean) of the turn, so it never reached 330. "Banked" is now any lean of 12-78 degrees (forward pitch counts), slow orbits count from 20 deg/s, and TRIPY needs 60 degrees of lean (was 45, which grabbed leaned-in orbits).

## v1.3 r27 analog - 2026-11-08 (MK4-1)
- MK4-1 moves from v1.2 r03 to r27 on analog (MAX7456, NTSC 30x13). New `tools/make_analog_cli.py` builds the analog CLI the way `make_hd_cli.py` does the HD ones.
- Runs: event log (rows 0-4), combo meter + COMBO + breaker (rows 5-6), tricks / ZOOM / PERCH / LOOP / ORBIT / TRIPY, crash detection, song cues (AUX5), battery stages, high-score + best combo, glyph-noise transitions. Not on analog: the frog, colour, stick code.
- Layout C squeezed into 13 rows: power 7-9 and links 10-12 on the left, THR / RPM / G / VTX power bottom right.

## v1.3 r27 - 2026-11-08 (MK4-2, MK5-1) - needs the r27 goggle font
- **Stick code.** The four stick positions are written into the bottom OSD row (5 cells each side, in the black bars) as dim three-band glyphs, 3 bits a cell, 6 bits a stick, with a frame count and a checksum. The goggles' DVR records them, and `tools/stickcode_decode.py` reads them back off the video into a CSV of stick positions over time, for a stick overlay. Tested on a synthetic DVR at H.264 CRF 32: 75 of 75 OSD frames read exactly.
- Peekaboo's glyphs are gone from the font (unused since r15); their slots and the last free ones hold the 8 stick-code glyphs. **The frog glyph slots moved: update the goggle font with r27, and older builds will show the wrong frog.**

## v1.3 r26 - 2026-11-08 (MK4-2, MK5-1)
- **A crash clears the slate:** every event under `CRASH` in the log disintegrates straight away, top to bottom, along with the combo breaker.

## v1.3 r25 - 2026-11-08 (MK4-2, MK5-1)
- **Combo breaker:** a crash shakes the count red, crumbles it left to right into debris that falls onto the line below, then `BREAK` flashes there (1.5 s).
- **Time-left meter** after the count: four cells, one second each (`====` -> `=-`), in the count's colour, red in the last second.
- The chain window is now **4 s from the last event** (was 5 s after it left the log).
- Event log lines stay **7 s** (was 4 s) before they disintegrate.

## v1.3 r24 - 2026-11-08 (MK4-2, MK5-1)
- **New tricks, told apart by how you fly them:**
  - `LOOP`: a pitch 360 that took 0.7 s+ with the throttle up (45%+ on average). A quick one off the throttle is still `FLIP`.
  - `ORBIT`: a yaw 360 while banked 12-45 degrees, under 250 deg/s. A patient second counter catches slow orbits too (down to 30 deg/s, up to 15 s).
  - `TRIPY` (trippy spin): a yaw 360 while way off level (45 degrees+) or rolling / pitching hard at the same time for most of it. Flat and fast is still `SPIN`.
- **A crash breaks the combo** (it disintegrates; the crash doesn't count).
- PERCH is easier to land: throttle under 25%, gyro under 70 deg/s, 0.7-1.4 G, upright within ~53 degrees, for 0.5 s.

## v1.3 r23 - 2026-11-08 (MK4-2, MK5-1)
- **Song cues.** A song's drops, choruses and build-ups are baked into the build and called on the OSD, centred in the upper middle, decoding in and out like ARMED. Drops count in (`DROP IN 3 2 1`, one bar apart at the song's BPM) so you can time the send. Cue types: DROP, BIGDROP, CHORUS, BUILD, END (OUTRO), TEXT (your own words). See `songs/README.md`.
- The **SONG switch** (Betaflight mode USER1, AUX 5) starts the cue clock; the radio starts the track on the same switch (EdgeTX Play Track), so they stay in sync.
- **fr0gOS Songbook** (`tools/songbook/`): a page that analyses a track (BPM, drops, choruses, builds, outro), lets you fix the cues against the waveform with a live goggle preview, sends the cue sheet to Dax, and makes the EdgeTX radio pack (32 kHz mono WAV).
- `tools/make_song.py`: cue sheet -> `frog_song.h`. This build carries `songs/test.txt` (no music: flip the switch and watch).
- CLIs add `aux ... 40 4 1700 2100` (SONG on AUX 5).

## v1.3 r22 - 2026-11-08 (MK4-2, MK5-1)
- **New event: `PERCH`** when you set down softly on something: upright, throttle under 20%, gyro under 40 deg/s and about 1 G for 0.7 s. Once per landing (it has to fly again before the next one counts). The frog smiles; it counts for the combo.
- **CRASH is decided, not guessed.** A hit of 3.8 G+ opens a 0.5 s look: CRASH only if the hit was 7 G+, or the quad tumbled (500 deg/s+), or it ended up tilted past about 45 degrees. A hard touchdown that stays upright just shows the G (`4.6G!`) and then PERCH.

## v1.3 r21 - 2026-11-08 (MK4-2, MK5-1)
- HISCORE.EXE: `BEST LAP` is gone; **`BEST COMBO`** takes its place, with `THIS FLIGHT` under it (and `OLD RECORD` when you beat it). A new best combo flashes and brings up the NEW HIGH SCORE banner, same as G. Stored with the other high scores (`frog_best_combo`, added to the end of the stats so nothing gets reset).
- The in-flight `RECRD` event is gone (the score screen does the celebrating).

## v1.3 r20 - 2026-11-08 (MK4-2, MK5-1)
- **Easier tricks.** FLIP / ROLL / SPIN now need 300 degrees one way (was 330), turning at 100 deg/s+ (was 150), within 3 s, and a slow patch of up to 0.5 s mid-trick no longer cancels it. Detection moved from the OSD (which only looks 10-20 times a second, and threw the count away whenever a frame took over 0.2 s) to the IMU task at 100 Hz.
- **More sensitive crash.** CRASH uses the peak G since the last OSD frame, captured on every accelerometer sample (short hits used to fall between OSD frames), at 3.8 G (was 4.5 G sampled). The `3.xG!` message uses the same peak.
- **New event: `ZOOM`** when the throttle is held at 95%+ for more than a second (once per hold). Counts for the combo; the frog does its punch.

## v1.3 r19 - 2026-11-08 (MK4-2, MK5-1)
- **Side bars stay up.** The ARMED message and HISCORE.EXE are now drawn over the live side bars instead of blanking the whole screen (HD). Only the boot screen takes over the screen.
- Matrix rain screensaver off, so the telemetry stays visible while disarmed.
- **Transitions like ARMED everywhere.** Things appearing or vanishing (after boot) and value changes (mode, AIR, rate, VTX power, ARMED/SAFE) now use the ARMED rhythm: glyphs, then the characters land left to right 45 ms apart; going away they turn to glyphs and drop out left to right. Before, the appear effect was over in under 0.3 s and showed as a frame or two of random junk on the goggles; the mode change's colour chase is gone.
- VTX power readout: `25MW` instead of `25 MW` (the table labels are space-padded).

## v1.3 r18 - 2026-11-08 (MK4-2, MK5-1)
- **Fix: stuck on R1.** When the VTX couldn't reach the FC at power-up (the r10-r12 link flooding), it fell back to its own last channel, R1, then reported R1 back to the FC with MSP_SET_VTX_CONFIG. Betaflight adopts that and saves it (the high-score save on disarm writes it to flash), so every boot after agreed on R1. Now settings coming from the VTX's own port are ignored and the FC sends its own (R8) back to the VTX. The Configurator's Video Transmitter tab and the OSD menu still change the channel as normal.
- Same settings and goggle font as r17. After flashing, set R8 back once if the FC already saved R1: `set vtx_band = 5`, `set vtx_channel = 8`, `set vtx_freq = 5917`, `save`.

## v1.3 r17 - 2026-11-08 (MK4-2, MK5-1)
- Combo meter: the word `COMBO` appears under the count once the chain reaches X5 (decodes in, same colour as the count).
- Layout C left side moved down for it: feed rows 1-5, combo 6-7, blank 8, voltage / mAh / current 9-11, blank 12, links 13-16. Paste the r17 CLI (or `quads/mk4-2/layouts/layout_C.txt`).

## v1.3 r16 - 2026-11-08 (MK4-2, MK5-1)
- **Combo meter** on the line under the event log. Every event that lands within 5 s of the previous one disappearing keeps the chain going: `X2`, `X3` ... up to `X99`. Each step up decodes in from glyphs. X2-X4 green, X5-X9 amber, X10+ red with a `!`. A gap or disarming ends it (it disintegrates). Only counts while armed; ARMED itself doesn't count.
- Red/amber flashing is now the whole word at once, never alternate letters: crash flip (`TURTL` and the centre `>CRASH FLIP<`), battery LAND stage, G at 3.5+, RPM past your record.

## v1.3 r15 - 2026-11-08 (MK4-2, MK5-1)
- No peekaboo in the idle any more: the frog just rests (blink, look around, smile) between wanders.
- MK5-1 CLI: crash flip (FLIP OVER AFTER CRASH) moved to AUX 4.
- Same settings and goggle font: flash without Full chip erase.

## v1.3 r14 - 2026-11-08 (MK4-2, MK5-1)
- The frog only runs to the voltage when it's getting real: average cell 3.44 V or less for 1.5 s (a punch that sags it for a moment doesn't count). It goes back to wandering once the pack is above 3.52 V for 3 s. The voltage colours and warnings are unchanged (3.50 V / 3.35 V).
- Same settings and goggle font as r13: flash without Full chip erase (or with it, then paste the r13 CLI).

## v1.3 r13 - 2026-11-08 (MK4-2, MK5-1)
- **Fix: no HDZero video at power-up, or the VTX coming up on channel 1.** The MSP displayport has no flow control, and Betaflight silently drops any MSP frame that doesn't fit in the UART TX buffer, including the one message that gives the VTX its band, channel and power (and it never resends it). fr0gOS's busier OSD could fill the 115200 link: on MK5-1 from r10 (the G474 draws fast), on MK4-2 once r12 sped the OSD up. That is also why the r11 DVR only showed the OSD changing about twice a second (most writes were being dropped).
  - The OSD waits for the TX buffer to mostly drain (900 of 1280 bytes free) before it starts a frame, and the boot screen redraws the same way. The link never fills, so there's always room for the VTX's messages.
  - The VTX config is retried every 200 ms until it actually goes out, instead of being marked sent when it was dropped.

## v1.3 r12 - 2026-11-08 (MK4-2, MK5-1)
- **OSD frame rate fix.** The MK5-1 DVR showed the whole OSD only refreshing about twice a second (so the hop, RPM and throttle all stepped). Cause: Betaflight schedules each OSD element by the longest time it has ever taken, and only decays that by a hair per draw. The frog's ledge search was slow (it checked every element against every other) and ran every second, so the feed / frog element looked slow forever and had to wait its turn six times a frame.
  - Ledges are now one pass over the layout, and only worked out on the ground (the layout doesn't change in flight).
  - Element timings decay about 1% a draw instead of a fraction of a microsecond, so a one-off slow frame doesn't hold the OSD back for minutes.
- Same settings and goggle font: flash without Full chip erase, or with it and paste the r12 CLI.

## v1.3 r11 - 2026-11-08 (MK4-2, MK5-1)
- Slower, smoother hop. Each phase of a hop (crouch, three arc frames, land) now lasts 100 ms, two OSD frames at 20 fps, so every frame is actually shown. One cell takes 0.5 s (was 0.32 s, which skipped frames and looked jerky).
- Same settings and goggle font as r10: flash without Full chip erase, no CLI needed.

## v1.3 r10 - 2026-11-08 (MK4-2 test build)
- RPM stays green almost all the time. Amber only from 90% of your best RPM (was 60%), red from 97% (was 85%), red/amber flicker only when it beats your record (was 97%).
- Same settings and goggle font as r09: flash without Full chip erase, no CLI needed.
- **MK5-1 moves to v1.3 r10** (from v1.2 r03): layout C, the event log, the full frog, craft name `MK5-1`, battery warnings 3.50 V / 3.35 V per cell like MK4-2.

## v1.3 r09 - 2026-11-08 (MK4-2 test build)
- Renamed FrogOS to **fr0gOS** everywhere (boot header `FR0GOS V1.3 R09`, default craft name `FR0GOS`).
- **The full Big Eyes frog set** in the goggle font: 80 glyphs, taking the retired boot logo (0xA0-0xCF) and symbols a whoop never draws (GPS, compass, AH, units). Full-resolution motion, DOS pixels at rest. Built by `tools/frog_glyphs.py`, which also writes `src/main/osd/frog_anim.h` (the animation tables the firmware plays).
- **Ledges and hops.** The frog sits on the free row above a group of readouts, over the inner edge of the readout below (the `T` of `THR`, the `V` of `3.71V`). Ledges come from the live layout. It moves one cell at a time with a proper hop (crouch, arc across two cells, land). To change row or side it hops off the outer edge of the screen and comes back in from the edge on the new row. The old glyph-puff teleport is gone.
- What it does, most important first:
  - Upside down (turtle, or inverted for 0.4 s+, so a quick flip trick doesn't count): spins onto its back, holds at least 1 s looking around and kicking, spins back.
  - Pulling 2.5 G+: squashes flat, holds, springs back.
  - Feed events: `ARMED` snaps to attention, `SAFE` closes its eyes and keeps them closed until the next arm, mode / air changes hop-dance, `PUNCH` speed lines, `FLIP` / `ROLL` roll over and back, `SPIN` front-side-back-side, `CRASH` splat and dizzy stars, `RECRD` star eyes and gold sparkle. A stronger reaction cuts in over a weaker one.
  - Low battery (LOW and below): goes to the voltage ledge and jumps there, arms up, red `!`.
  - Otherwise: rests (blink, look left / right / up, smile), sometimes peekaboo, and wanders to another ledge every 15-20 s.
  - Croak, signal glitch, sweat and the `3.6G!` reaction are gone.
- **Boot:** the logo is gone. The frog powers on like an old CRT at the start of the header, hops along it and stops on the last letter of the version, fills any spare time with random little animations (a different mix every boot), then celebrates (spin, star eyes, smile) once the checks are done. The boot screen holds about 7.5 s (sticks still skip it).
- `HISCORE.EXE`: the frogs either side of `NEW HIGH SCORE` have star eyes.
- The visual beeper's `* * * *` no longer shows in the warnings or the event log.
- **Needs the r09 goggle font.** Older fr0gOS builds still run on it, but their frog and boot logo will show the wrong glyphs (MK5-1 until it gets r09).

## v1.3 r08 - 2026-11-08 (MK4-2 test build)
- Layout C (corners) chosen. Left: frog row 0, event log rows 1-5, power 7-9, links 13-16. Right: name 0, time 1, warnings 2, ARMED / mode / AIR 3-5, THR + RPM + G cluster in the bottom corner 12-16.
- Event log is 5 lines. A new message pops in at the top and pushes the older ones down. Each disintegrates into glyphs 4 s after it appears, then disappears.
- Core temp and flight counter removed from the layout.
- Screensaver back on (Matrix rain in the bars after 5 s idle; text shimmer on analog).

## v1.3 r07 - 2026-11-08 (MK4-2 test build)
- No more glyphs across the picture. The arm screen is a centre message only: `ARMED` (plus the crash flip text when flipping) glyphs in for 0.4 s, holds, then glyphs out (1.6 s total). The noise sweep, strays, Matrix rain / shimmer screensaver and HISCORE fireworks are gone. Glyphs stay on side-column changes (feed, mode changes, appear/vanish).
- The frog hops around the black bars. On events (arm, crash flip, mode / air changes, tricks, warnings) it jumps to a random free spot worked out from the live layout. Never sooner than 12 s after the last hop, 50/50 between 12 and 20 s, certain after that, so roughly every 15-20 s of flying. A hop is a glyph puff where it was, a puff where it lands, then the frog.
- Removed from the layout: RSSI dBm, ESC temp, `HDZRO` and the camera lines (and battery % from r05).
- Three layout options (`fonts/hdzero-hacker/fr0gOS_layout_v14_options.png`): A mirrored (default), B eye line, C corners. `quads/mk4-2/layouts/layout_A|B|C.txt` swap between them without reflashing.

## v1.3 r06 - 2026-11-08 (MK4-2 test build)
- `THR` label above throttle and `RPM` label above RPM. Each readout draws its own label on its row and the value on the row below.
- Right column: THR 9, throttle 10, RPM 11, RPM value 12, G 13, ESC temp 14, core temp 15, flights 16.

## v1.3 r05 - 2026-11-08 (MK4-2 test build)
- Activity feed lines glyph away 5 s after they appear, like chat history.
- The frog moves top left (row 0) with the feed under it (rows 1-2). The arm hop goes right to left and lands it there. The craft name is plain `MK4-2`.
- `FLOAT` and `CHOP` removed. `ROLL` / `FLIP` / `SPIN` only fire on a full 360 on that axis (gyro integrated while it keeps turning one way).
- Throttle to a tenth of a percent (`45.3%`), no icon, heat colours (amber 80%+, red 95%+). RPM as the whole number (`38214`), still heat-coloured.
- `ARMED` instead of `[ARM]` (readout and arm screen).
- Battery % retired (the voltage carries the stage colours). The left column moves down: power rows 4-6, links 8-12, video 13-16.

## v1.3 r04 - 2026-11-08 (MK4-2 test build)
- **Activity feed**, top left, two lines (`osd_frog_feed_pos`, replaces `osd_frog_tag_pos`). It shows what the pilot is doing, for the viewer. The newest event types in through glyphs and stays; the previous one drops to line 2.
  - Switches: `ANGLE` `HORZN` `ACRO`, `AIR` `NOAIR`, `ARMED` `SAFE`, `TURTL`, `BEEP`, packet rate and VTX power changes.
  - Flying: `PUNCH` (throttle past 90%), `CHOP` (60%+ to under 8% within 0.3 s), `ROLL` / `FLIP` / `SPIN` (about 85% of max rate), `FLOAT` (under 0.35 G for 0.25 s).
  - Hits: `3.6G!` (3 G+), `CRASH` (4.5 G+), `RECRD` (beats your best G).
  - Warnings: every new warning except battery and temperature.
- Battery noise in the black bars removed completely (`osd_frog_noise_pos = 0`).
- Six battery stages, per cell, from the live sag voltage (about 5 Hz), so a hard punch drops it into the low stages and it comes back when you ease off (0.02 V hysteresis):
  - FULL 4.00 / GOOD 3.80 / MID 3.65: green; bar glyph 4 / 3 / 2.
  - LOW 3.50: amber breathing; bar 1.
  - LAND 3.35: red/amber pulse; bar blinking.
  - DEAD under 3.35: red flicker, % scrambles, bar strobes.
  - The bottom three animate all the time. Voltage, % and bar follow the stage on HD. Analog: the % blinks (LAND) and scrambles (DEAD); the voltage stays plain.
- The frog sweats from LOW down. Betaflight warnings line up with the stages: `vbat_warning_cell_voltage = 350`, `vbat_min_cell_voltage = 335`.
- RPM is livelier: always one decimal (`38.2K`), and on HD it heats up against this quad's own best RPM: amber from 60%, red from 85%, red/amber flicker at 97%+.

## v1.3 r03 - 2026-11-08 (MK4-2 test build)
- Battery noise, Matrix rain and HISCORE fireworks use 5 columns each side on HD (was 6), so they stay in the black bars instead of creeping over the picture.
- The frog is the dash in the craft name: `MK4`, frog, `2`. The arm hop lands it there.
- `FR0G` + cursor tag top left removed for now (`osd_frog_tag_pos = 0`).

## MK4-2 CLI update - 2026-11-08
- Battery warnings were set far too low in MK4-2's battery profile (LOW 3.20 V, LAND 3.10 V), so the warning came when the pack was already dead. Now LOW 3.50 V and LAND 3.30 V (Betaflight defaults). `quads/mk4-2/battery_warning_fix_2026-11-08.txt` applies it without reflashing.
- `tools/make_hd_cli.py`: per-quad extras that set something already in the diff now replace it in place.

## v1.3 r02 - 2026-11-07 (MK4-2 test build)
- Crash flip gets the glitch treatment. Arming into crash flip plays a red sweep that travels up the screen. `[ARM]` decodes in, then the crash flip text decodes in from red noise and keeps glitching red/amber.
- The `TURTL` warning no longer blinks. On HD it chases red/amber with scrambles; on analog, one character of its own text scrambles now and then.
- Core temp warning at 75 C (`osd_core_temp_alarm = 75`, was 70).
- Test flight note: if the upside-down frog shows as an `E`, the goggles still have the v1.1 font. Copy the current `BTFL_000.bmp` / `BTFL_FHD_000.bmp` to the SD card.

## v1.3 r01 - 2026-11-07 (MK4-2 test build)
- **New layout**, ordered by what matters in flight (see `fonts/hdzero-hacker/fr0gOS_layout_v13_proposal.png`):
  - Left column: power top, then links (LQ, dBm, packet rate, VTX channel and power), then video (`HDZRO` + camera mode) at the bottom.
  - Right column: time and warnings top (warnings moved up from the bottom, empty until something's wrong), then state (ARM, mode, AIR), then performance (throttle, RPM, G), then system (ESC and core temp, flights).
- G meter heats up: green, amber from 1.5 G, red from 2.5 G, red/amber flicker with glitches from 3.5 G. Holds the peak 0.5 s. Shows `!` and a colour chase while beating your all-time best G.
- Appear/vanish: readouts decode in and dissolve out through brief glyph flashes. The whole OSD does it when it comes back after boot, arming, HISCORE or the screensaver.
- Analog effects scaled back so nothing lands in empty space: battery % glitches at LAND / DEAD, no arm sweep or fireworks, text shimmer instead of Matrix rain, plain G number.
- Boot screen `VIDEO HDZERO` (or `ANALOG`) line.
- Only MK4-2 is built so far. MK5-1 and MK4-1 stay on v1.2 r03 until the test flight.

## v1.2 r03 - 2026-11-07
- Mode-change reaction: when flight mode, air mode, ELRS packet rate or VTX power changes, the new text decodes in from coloured noise, then green/amber/red chase along it for 0.8 s before it settles (decode only on analog). Live readouts (volts, timer, G, RPM...) don't react.
- Air mode reads `AIR` when on and is blank when off (was `AIRON` / `NOAIR`).

## v1.2 r02 - 2026-11-07
- Matrix rain screensaver starts after 5 s disarmed and still (was 60 s).
- HISCORE.EXE shows best G only (this flight and the old record). Best RPM is still recorded but no longer shown.
- `BEST LAP --.--` placeholder on HISCORE.EXE, ready for the lap timer.
- The frog flips onto its back whenever the quad is upside down (tilted past 90 degrees), not just in turtle mode.

## v1.2 r01 - 2026-11-07 (arcade)
- **HISCORE.EXE replaces the post-flight stats.** Only the arcade numbers: best G and best motor RPM, with this flight and the old record, plus lifetime flights and air time. It types out like a DOS listing at 10 fps.
- **New record animation:** `NEW HIGH SCORE` decodes in from noise, then green/amber/red chase along it; frogs hop and croak either side, the record flashes amber/red, and fireworks pop in the black bars. Records only count on flights of 15 s or more and are saved with the lifetime stats (`frog_best_g10`, `frog_best_rpm`).
- **Battery noise in the black bars**, in four stages that escalate in colour and amount: SAG (0.20 V/cell+ dip under load, green, 1-4 chars), LOW (below the warning voltage, amber, 4+), LAND (below the minimum voltage, red, 8+), DEAD (0.30 V/cell under the minimum, red flood, 14). Telemetry is drawn over it so numbers stay readable. Position: `osd_frog_noise_pos`. No link-quality noise.
- **Frog moods (HD):** sweats on low battery, flips on its back in turtle mode, squashes flat when pulling 2.5 G or more.
- **Arm (HD):** after the glitch sweep the frog hops along the top bar and lands next to the craft name (arm screen 0.9 s on HD, 0.6 s analog).
- **Matrix rain screensaver:** after 60 s disarmed with the sticks still, green characters fall down the black bars. Any stick movement or arming brings the OSD straight back.
- **Boot:** lines type out with a cursor before their status, plus an `UPTIME ... FLIGHTS` line.
- **Charge-up battery:** when the OSD comes up, the battery % and bar fill from zero like a boot meter.
- OSD at 20 fps (`osd_framerate_hz = 20`). About 390 bytes a frame over MSP at 20 fps is about 7.8 KB/s, within the ~11.5 KB/s that 115200 baud carries.
- Goggle font adds sweat, flip and squash frogs and red noise blocks in the unused compass slots 0x18-0x1F. **HDZero goggles need the new BTFL_000.bmp / BTFL_FHD_000.bmp.**
- Stats PG version 5: the lifetime stats reset (a full chip erase clears them anyway).

## v1.1 r04 - 2026-11-07
- Throttle readout gets the throttle icon back (icon + `45%`) so it can't be mistaken for battery %.
- Flight-time-left estimate removed. `osd_cap_alarm` back to its previous values. Motor RPM moves up into the gap.

## v1.1 r03 - 2026-11-07
- New on every quad: flight time left (`02:10`, estimated from mAh used against `osd_cap_alarm`), average motor RPM (`38K`, one line, from bidirectional DShot), g-force (`2.1G`), and lifetime flight count (`#127`; a flight counts once armed for 15 s, `stats_min_armed_time_s = 15`). Flight count restarts at 0 after a full chip erase.
- HDZero quads also show ESC temperature (`E48`, the hottest ESC; `E--` if the ESC doesn't report it). Left off MK4-1, whose ESC firmware doesn't report temperature.
- `osd_cap_alarm` set to about 80% of the pack: MK5-1 440 (550 mAh). MK4-1 and MK4-2 assume a 300 mAh 1S (240).

## v1.1 r02 - 2026-11-07
- Top bar tag is `FR0G` (DOS-font zero, matching the other zeros).
- Camera mode on the OSD: `osd_custom_msg0`-`3` text and positions can now be set from the CLI, and unset lines show nothing (stock showed `CUSTOM_MSG1`). MK5-1 shows `540P` / `90FPS` / `CROP` middle left.
- VTX power has its own element, `osd_frog_vtxpwr_pos` (`200MW`). The VTX channel element is now just band and channel (`R8`).
- Shared HDZero block in `tools/make_hd_cli.py` gains the camera lines and VTX power. MK5-1 and MK4-2 CLIs regenerated from it.
- MK4-2 camera lines `720P` / `60FPS` / `4:3` (HDZero Eco set to 4:3).
- Layout: link moves to middle left and camera / video format to bottom left, on all three quads.
- MK4-1 (analog) gets the camera block (`ANT` / `NTSC` / `16:9`) and VTX `R8` / `200MW`. Its layout is respaced to fit rows 0-11.

## v1.1 r01 - 2026-11-07 (hacker)
- MK4-1 (analog) moved to v1.1: decoding warnings, BIOS boot, arming glitch and `[ARM]` in mono. `FROG` with a blinking `_` top left, `MK41` top right.
- HDZero hacker font (IBM VGA 8x16, phosphor green) with per-character amber and red copies of the alphabet. The logo shrinks to 24x2.
- New setting `osd_frog_hd_font`. Colour and glyphs only apply on MSP displayport.
- Elements in warning or critical state draw amber or red.
- New warnings decode in from noise.
- New elements: `osd_frog_tag_pos` (FROG + blinking cursor) and `osd_frog_craft_pos` (animated frog + craft name).
- Battery bar glyph. The receiver shows `SCAN` with a spinner until linked.
- `[ARM]` when armed. Arming plays a glitch sweep with `[ARM]` decoding in.
- Boot checks tick in one at a time with coloured status.
- Glitch rows are sent in MSP-sized chunks, because MSP displayport caps one write at 30 characters.
- OSD config PG version 13 to 14.
- MK5-1 moved from Betaflight 2025.12.1. VTX power fixed from 25 mW to 200 mW.
- MK4-2 CLI regenerated with the shared HD block, so its OSD is identical to MK5-1's.
- Top bar names: `FROG`, `MK51`, `MK42`. Four characters plus the cursor or frog fits the 5-character bar.

## v1.0 r03 - 2026-11-06
- Icons and unit glyphs stripped so nothing creeps past the black bars.
- Air mode reads `AIRON` / `NOAIR`.
- All warnings 5 characters; core temp warning is `HOT70`.

## v1.0 r02 - 2026-11-06
- Edge justification anchors to the element's own column, fixing MK4-2's right column landing off the goggle screen.
- MK4-2 canvas 50x18. Layout grouped by category top to bottom.

## v1.0 r01 - 2026-11-06
- First fr0gOS build for MK4-1 and MK4-2.
- Live boot status block. ARM / SAFE. Separate flight mode and air mode. ELRS 4 packet rate. Battery %. LQ as `LQ99`. CPU temp as `C45`. Edge justification. Default rates baked in.
- MK4-2 built with `-DUSE_ELRSV4` for its SPI receiver.
