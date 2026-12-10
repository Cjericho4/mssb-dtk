Mario Superstar Baseball
========================

[![Build Status]][actions] ![Code Progress] ![Game Code Progress] ![Menus Code Progress] ![Data Progress]

[Build Status]: https://github.com/LittleCoaks/mssb-dtk/actions/workflows/build.yml/badge.svg?branch=main
[actions]: https://github.com/LittleCoaks/mssb-dtk/actions/workflows/build.yml
[Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FLittleCoaks%2Fmssb-dtk%2Fbadges%2Fcode.json
[Game Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FLittleCoaks%2Fmssb-dtk%2Fbadges%2Fcode_game.json
[Menus Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FLittleCoaks%2Fmssb-dtk%2Fbadges%2Fcode_menus.json
[Data Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FLittleCoaks%2Fmssb-dtk%2Fbadges%2Fdata.json

A work-in-progress decompilation of Mario Superstar Baseball (GameCube), built
with [decomp-toolkit](https://github.com/encounter/decomp-toolkit). This
repository is a fork of [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk).

This repository does **not** contain any game assets or assembly. You need your
own copy of the game.

Supported versions:

- `GYQE01`: Rev 0 (USA). This is the main target and the default.
- `US_DEMO` and `JP_DEMO`: demo discs. These have configs and can be selected
  with `python configure.py --version <VERSION>`.

Repository layout
=================

| Path | Contents |
|---|---|
| `src/game` | `game.rel`: the baseball match, minigames, practice and challenge play. See [docs/file_map.md](docs/file_map.md). |
| `src/menus` | `menus.rel`: the menus and their scenes. |
| `src/debug` | `debug.rel`: the game's unused developer debug menu. |
| `src/Dolphin`, `src/Musyx`, `src/C3` | SDK, sound and engine libraries in `main.dol`. |
| `src/Unknown`, `src/text`, `src/challenge` | Game code in `main.dol`. Files under `src/Unknown` are named by address until their purpose is known. |
| `include` | Headers, mirroring `src`. |
| `config/<VERSION>` | `config.yml`, `splits.txt` and `symbols.txt` for each version. |
| `docs` | Project notes: splits and symbols, matching notes, file maps and per-file match checkpoints (`docs/match_grind`). |
| `tools` | Build, matching and Ghidra helper scripts. |

Dependencies
============

Windows:
--------

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

macOS:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):
  ```
  brew install ninja
  ```
- Install [wine-crossover](https://github.com/Gcenx/homebrew-wine):
  ```
  brew install --cask --no-quarantine gcenx/wine/wine-crossover
  ```

After OS upgrades, if macOS complains about `Wine Crossover.app` being unverified, you can unquarantine it using:
```sh
sudo xattr -rd com.apple.quarantine '/Applications/Wine Crossover.app'
```

Linux:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).
- For non-x86(_64) platforms: Install wine from your package manager.
  - For x86(_64), [WiBo](https://github.com/decompals/WiBo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Building
========

- Clone the repository:
  ```
  git clone https://github.com/LittleCoaks/mssb-dtk.git
  ```
- Using [Dolphin Emulator](https://dolphin-emu.org/), extract your game to `orig/GYQE01`.
![](assets/dolphin-extract.png)
  - To save space, the only necessary files are the following. Any others can be deleted.
    - `sys/main.dol`
    - `files/aaaa.dat`
- Decompress the RELs. The game stores `game.rel`, `menus.rel` and `debug.rel`
  compressed inside `aaaa.dat`. This writes them to `orig/GYQE01/files` and only
  has to be done once:
  ```
  python decompress.py
  ```
- Configure:
  ```
  python configure.py
  ```
- Build:
  ```
  ninja
  ```
- To see how much of the game matches:
  ```
  ninja progress
  ```

Visual Studio Code
==================

The repository includes Visual Studio Code settings in `.vscode`.

Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

![](assets/objdiff.png)

Contributing
============

- [docs/file_map.md](docs/file_map.md) describes what each source file is for.
- [docs/matching_notes.md](docs/matching_notes.md) collects compiler behaviour and
  patterns found while matching.
- [docs/matching_priority.md](docs/matching_priority.md) lists which files are
  closest to matching.
- [docs/splits.md](docs/splits.md) and [docs/symbols.md](docs/symbols.md) explain
  the `config` files.
- [CLAUDE.md](CLAUDE.md) describes the agent-based matching workflow and the
  per-file checkpoints in `docs/match_grind`.
