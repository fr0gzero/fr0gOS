# Setting up your radio, Betaflight and LEDs

This works with a normal quad: **stock Betaflight and stock ExpressLRS**. You don't flash anything. It takes about ten minutes, and you only do it once per quad.

You need HDZero video. On analog, see [the bottom of the page](#analog-quads).

**Take the props off first.**

| | On the RadioMaster Pocket | Channel |
| --- | --- | --- |
| **Fire** | **SE**, the button at the top left | **AUX 5** (CH9) |
| **Pick your gun** | **S1**, the wheel at the top right | **AUX 6** (CH10) |
| **LED muzzle flash** (optional) | Goes off with SE | **AUX 5** (CH9) |

![Where SE and S1 are on the RadioMaster Pocket](media/radiomaster_pocket_controls.jpg)

Another radio? Use any button you can hold for AUX 5, and any dial or slider for AUX 6. Nothing else on the quad may use those two channels.

## 1. The radio

1. Press **MDL**, then **PAGE>** until you're on **Mixes**.
2. On **CH9**, add a line: Source **SE**, Weight **100**.
3. On **CH10**, add a line: Source **S1**, Weight **100**.
4. If either channel already has something on it, delete that or use a copy of your model.

## 2. ExpressLRS

The wheel needs a finer signal than ELRS sends by default.

1. **Turn the quad off.** This setting can't change while it's connected.
2. Press **SYS** and open **ExpressLRS**.
3. Set **Switch Mode** to **Wide**. Turn the quad back on.

Keep your arm switch on AUX 1, as ELRS always wants.

*Left on Hybrid? It still works, but the wheel skips some of the guns.*

## 3. Betaflight (4.2 or newer)

Your HDZero OSD has to be working already: in **Ports**, the video transmitter's UART is set to **VTX (MSP + DisplayPort)**, and in the **OSD** tab the video format is **HD**.

Plug the quad in, save a `diff all` somewhere safe, then paste this in the **CLI** tab:

```
set osd_rcchannels = 8,8,9,9
set osd_rcchannels_pos = 14498
set osd_framerate_hz = 30
save
```

Betaflight now prints your trigger and wheel as four numbers in the OSD. The goggles read them, hide them and use them. That's the whole trick.

- They sit near the top left. If they cover something, drag **RC channels** to an empty spot in the OSD tab. Nothing may touch them.
- `8` is AUX 5 and `9` is AUX 6, because Betaflight counts from 0. Each is there twice on purpose, so a garbled number can't fire the gun.
- Betaflight 4.2 doesn't know `osd_framerate_hz`. Leave that line out.
- **No wheel or dial?** Use `set osd_rcchannels = 8,8,8,8`. Two quick taps on the trigger change gun.

Your own OSD stays exactly as it is.

## 4. Try it, props off

1. Turn everything on. The four numbers should **not** be in your picture. That means the goggles found them.
2. **Start the DVR recording.** The game only runs while the goggles record.
3. Turn the wheel. The gun wheel comes up on the screen.
4. Point the camera at a marker and hold SE.

## 5. LEDs: a real muzzle flash (optional)

If your quad has addressable LEDs (WS2812) on the **LED_STRIP** pad, they can light up the room every time you shoot. This is stock Betaflight too.

1. When you flash Betaflight, **LED Strip** has to be ticked in the build options.
2. Paste this in the CLI. It's for two LEDs. Add a line for each extra one.

```
feature LED_STRIP
led 0 0,0::C:1
led 1 1,0::C:1
set ledstrip_race_color = BLACK
set ledstrip_visual_beeper = OFF
adjrange 0 0 4 900 2100 30 4
save
```

Let go of SE and the LEDs are off. Hold it and they're white. `4` is AUX 5 here, because this command counts from AUX 1.

If you already use `adjrange 0` for something, change the first number to a free one. This replaces any LED pattern you had.

## 6. The ELRS backpack: start the game from your radio (optional)

The goggles have an ELRS backpack built in. With stock firmware it can start and stop the recording, and that starts and stops the game.

1. On the goggles, open the **ELRS** page, turn the backpack on and choose **Bind**.
2. On the radio, open **ExpressLRS** and press **Bind** within a few seconds.
3. In **ExpressLRS > Backpack**, set **DVR Rec** to a spare switch, say AUX 4.
4. On the goggles, in **Record Option**, set **Record Mode** to **Manual**.

Don't want to bother? Leave **Record Mode** on **Auto** and the game starts with the video.

## If it doesn't work

| What you see | What to do |
| --- | --- |
| No monsters at all | Is the DVR recording? Is there an SD card with free space? Is the marker flat, well lit and printed at 100%? |
| The four numbers are in your picture | Something is touching them, or one is missing. Move **RC channels** to an empty spot. |
| No numbers, and SE does nothing | In Betaflight's **Receiver** tab, AUX 5 should jump from about 1000 to 2000 when you press SE. |
| It fires all the time | SE is upside down. Set its weight on CH9 to -100. |
| The wheel skips guns | ELRS is still on Hybrid. See step 2. |
| The wheel does nothing | AUX 6 should move all the way from about 1000 to 2000 when you turn S1. |

Still stuck? [Open an issue](https://github.com/fr0gzero/fr0gOS/issues) with your goggles, flight controller, Betaflight version and radio. The files `show.txt` and `alive.txt` in the `AR` folder on your SD card help a lot.

## Tested so far

The trigger and the wheel read correctly through Betaflight's OSD in simulation. The commands were checked against Betaflight's source code. **Nobody has flown it on a stock quad yet, so please tell me how it goes.** Expect a small delay on the trigger.

## Analog quads

On analog the OSD is part of the picture, so the goggles can't read your trigger from it. The monsters show up, but shooting needs modified ELRS on the radio and on the goggles' backpack. The source is on the [`fr0g-elrs-tx`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-elrs-tx) and [`fr0g-backpack`](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-backpack) branches. Only try it if you've built ELRS before.
