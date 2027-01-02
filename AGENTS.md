# For AI agents

This repository is the fr0gOS project page: releases, setup, printed markers, and Betaflight builds for FR0GZERO's quads.

The goggle firmware and the **agent kit** live in [fr0gzero/fr0gzero-goggle](https://github.com/fr0gzero/fr0gzero-goggle) on branch **`fr0g-13-race`**. That repository's `main` is stock HDZero code. Do not treat `main` as fr0gOS, and do not change it.

## Someone wants a feature on their goggles

Read the kit. Do not copy it into this repo.

- Front door: [AGENT_INSTALL.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENT_INSTALL.md)
- Short map: [AGENTS.md](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/AGENTS.md) and [llms.txt](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/llms.txt)
- Features: [agent-kit/features.json](https://github.com/fr0gzero/fr0gzero-goggle/blob/fr0g-13-race/agent-kit/features.json)
- Guides: [docs/features/](https://github.com/fr0gzero/fr0gzero-goggle/tree/fr0g-13-race/docs/features)

Do not flash anything. The kit writes SD card files only. Ask the owner before writing the card. Single-feature builds compile; they have not been run on goggles yet.

## Working on this repository

Read [CONTRIBUTING.md](CONTRIBUTING.md). Goggle source is not here. Complete releases are on [GitHub Releases](https://github.com/fr0gzero/fr0gOS/releases). Race Mode is not in release 10.0.

Rules that hold either way: the game stays strictly virtual, with nothing that aims, targets or flies anything real; the live picture is never delayed to match a drawing; never call something tested that only compiled. Never commit a bind phrase or UID, passwords, footage, or anything about where someone lives.
