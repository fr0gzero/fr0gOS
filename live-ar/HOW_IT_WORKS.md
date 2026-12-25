# How fr0gOS Live AR works

![Two whoops, a printed marker, a RadioMaster Pocket and the HDZero Goggle 2](media/gear.jpg)

I fly a tiny drone around my house, and monsters show up on my real walls, live in my goggles. I shoot them while I fly.

There's no PC, no phone and no headset. It all runs on the FPV goggles I already owned, an HDZero Goggle 2. The game is only a picture. It never flies, steers or aims the quad.

| | |
| :---: | :---: |
| [![Rocket launcher](release-8.2/media/rocket.webp)](release-8.2/media/rocket_launcher.mp4) | [![Monsters come apart](release-8.2/media/gore.webp)](release-8.2/media/monsters_come_apart.mp4) |

**[Watch a full flight](https://www.youtube.com/watch?v=okwWBhOR-U4)** (music and sound effects are added, the monsters aren't)

## Why I built it

I wanted to turn flying into a game: real drones, real rooms, and something to shoot at. HDZero publish their goggle firmware as open source, so I could change it.

I'm a pilot, not a programmer. I come up with the ideas, print the markers, fly it, break it and say what's wrong. AI writes most of the code. Every change gets flown on a real quad before I call it working.

## What's in it

| Part | What I use |
| --- | --- |
| Goggles | HDZero Goggle 2. Two small ARM cores at 1.1 GHz, and they were already busy |
| Quad | Happymodel Mobula 8, an 85 mm whoop. Also flown on an analog 65 mm Air65 |
| Camera | HDZero Nano 90 V2, facing straight ahead |
| Radio | RadioMaster Pocket |
| Markers | AprilTags (36h11) on plain paper, 170 mm across |

The quad doesn't need anything special to see monsters. The clever part is all in the goggles.

## One picture, start to finish

This happens 60 times a second.

1. **Borrow the picture.** The goggles' video recorder already gets every camera picture, so the game takes a copy from there. That's why it only runs while the DVR is recording.
2. **Find the markers.** If it already knows roughly where a marker should be, it only looks there, which is quick. If it's lost, it searches the whole picture, which is slow.
3. **Work out where the camera is.** The real size of the marker is known, so its four corners give the distance and the angle. The camera has a fisheye lens, so I had to measure how it bends the picture. Without that, monsters slide off the wall.
4. **Look ahead.** By the time a drawing reaches my eyes, the quad has moved. So the game works out where the monster *will* be.
5. **Draw it.** The monsters are made of little cubes, 24 or 48 tall. They're drawn at 640 x 360 by the main processor, then doubled in size.
6. **Mix it in.** The drawing goes over the live video, together with the flight display. The live video is never held back to wait for the game.

Finding the markers and working out the position usually takes about 6 ms. In a bad moment it can take more than 20.

## The hard part: making them stay on the wall

Drawing a monster was easy. Making it stay still on a wall, seen from a whoop that never stops shaking, took most of the work.

**Follow the spot, not the camera.** At first the game guessed where the *camera* would be next. A tiny mistake in the angle turned into a big jump on the wall. Now it follows the *spot on the wall* where the monster hangs, and that shook about 40% less.

**Use two markers.** One flat square looks nearly the same tilted left or right, so the game sometimes picked the wrong one. With a marker on each side of the monster, it can tell.

**Let it measure its own delay.** This is my favourite bit. Every drawing carries a number, hidden as eight tiny squares in the side bar. The goggles see their own drawing come back in the next pictures and read that number. So they know exactly how long a drawing takes to show up, which is two pictures, and they look that far ahead.

Before that last one, about 1 picture in 9 was missed, and you could see monsters freeze and jump. After it, no more than 3 in every 600.

## Pulling the trigger

The trigger is a switch on my radio. The goggles find out about it in one of two ways:

- **Straight from the radio.** This needs modified ExpressLRS firmware.
- **From the on-screen text.** Betaflight can print your switch positions on the screen, and HDZero sends that text separately from the video. The goggles read the numbers, hide them from view and fire. It's all stock firmware, but nobody has tried this one on a real quad yet. [Here's the setup](STOCK_TRIGGER.md).

On my Mobula 8, the LEDs on the front can flash with the gun and light up the real room.

## What went wrong

- **Everything went black.** I tried giving the game its own layer in the display chip. It passed every test on the PC. In the air, the layer ignored see-through, so the whole view went black whenever a monster showed up: about 6 seconds of a 13 second flight. I went back to the old way straight after.
- **The monsters hid their own markers.** Seen from below, they covered them up, and the goggles could only read them about half the time. Now they hang lower and closer to the wall.
- **Two builds did nothing at all.** The code was fine. The SD card was damaged and had locked itself, so the recorder never started, and neither did the game.
- **Coloured markers made it slower.** I wanted to print in pink and blue, so it now reads the green part of the picture. That works, but copying each picture went from about 1 ms to nearly 4, and the flight display dropped from about 42 pictures a second to 36. I haven't fixed that one yet.

## What still isn't good

- The flight display runs at 33 to 49 pictures a second in the air, with the odd pause. The monsters stay at 60.
- It only runs on the HDZero Goggle 2.
- Only one camera lens has been measured properly. On others, monsters may drift or look the wrong size.
- It needs decent light to read the markers.

## Try it or help

- [Download it and set it up](release-8.2/README.md). That's 8.2. The timings and the coloured markers on this page come from newer test builds.
- [Goggle source code](https://github.com/fr0gzero/fr0gzero-Goggle/tree/fr0g-ar) (the game is in `src/ar`)
- [How to help](../CONTRIBUTING.md). If you've got goggles or a camera I haven't, you're the person I need.

It's free and open source, and I'm not selling it.

## Thanks

- [HDZero](https://github.com/hd-zero/hdzero-goggle) for open goggle firmware
- [AprilTag](https://april.eecs.umich.edu/software/apriltag) for the marker design
- [Freedoom](https://freedoom.github.io) for the free monster and weapon art
- Betaflight and ExpressLRS

**Fly it, break it, fix it, send it again.**
