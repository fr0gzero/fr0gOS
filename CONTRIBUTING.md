# Helping with fr0gOS

Anyone can use this and anyone can help. You don't need to be a coder, and you never need to pay.

The goal is to turn flying drones into the best game it can be, together and for free. A lot of this is written with AI, and you can use AI to help too. Just test what it gives you and say so in your pull request.

Like a feature? Tell your AI agent to add it to your firmware. Point it at [AGENT_INSTALL.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENT_INSTALL.md) on `fr0gzero-goggle` branch `fr0g-13-race`.

## What helps most right now

- **Try it and say what happened.** Open an issue with your goggles, quad, camera and VTX, what you did and what you saw. A short DVR clip is gold.
- **Other cameras.** The live game needs to know how each lens bends the picture. So far that's only done for MK5-1 (Mobula 8, HDZero Nano 90 V2).
- **Other goggles.** 10.0 has builds for the HDZero BoxPro and the original HDZero Goggle. Nobody has run them yet. If you've got either, [that's the biggest help there is](live-ar/release-9.8/README.md#got-a-boxpro-or-an-original-hdzero-goggle). Know your way round fpvOS or OpenIPC? A port would be brilliant.
- **Whoops of every kind.** The plan is to get this onto everyone's. If you've got gear I haven't, you're the person I need.
- **Ideas.** Describe the feature well enough that an agent could build it: what you see in the goggles, what you do on the radio, and how you'd know it worked.
- **Code, art and sound.** Pull requests are welcome. Only send work you made or that has a free licence, and say which one. No commercial game art, music or song lyrics.

## Before you send something

- Leave out your ELRS binding phrase and UID, Wi-Fi passwords and home location. Check `diff all` before you paste it.
- Say what you tested on real hardware and what you haven't.
- Keep it a game. The monsters are only drawn in the goggle picture. fr0gOS Live AR doesn't fly, steer or aim the quad, and changes that make it do so won't be merged.

By contributing you agree your work is shared under the licence of the repository you send it to: GPL-3.0 here, MIT in the [goggle repository](https://github.com/fr0gzero/fr0gzero-Goggle).
