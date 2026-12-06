# Per-state file coverage with Dolphin

`tools/dolphin_coverage.py` records which functions run in which game state, then maps
them to source files through the splits. The result is a file-by-state table that shows
what each file is actually used for, which helps with folder organisation and naming.

## How it works

Dolphin's GDB stub lets the script arm a breakpoint on every function entry (from
`config/GYQE01/**/symbols.txt`). Each breakpoint is removed on its first hit, so overhead
drops quickly. REL functions are armed at their runtime address: the script walks the OS
module list (`0x800030C8`) every few seconds to find each REL's `.text` base. Module ids
are game=3, menus=2, debug=1.

You type a state label in the terminal when the game state changes. Coverage is
first-hit per label, and every label re-arms all breakpoints, so revisiting a state under
a new label works.

## Running it

1. Start Dolphin with the stub enabled. `-C Main.General.GDBPort=` does not turn the stub
   on, so the `launch` subcommand sets `GDBPort` under `[General]` in `Dolphin.ini`, runs
   Dolphin, and restores the old value when Dolphin exits:
   ```
   python tools/dolphin_coverage.py launch --dolphin <path to Dolphin> --iso <path to MSSB iso>
   ```
   `DOLPHIN_EXE` and `MSSB_ISO` environment variables work in place of the flags. On macOS
   the executable is `Dolphin.app/Contents/MacOS/Dolphin`. The ini is found in the usual
   per-OS user directory (a portable install's `User/Config` first); pass `--ini` if yours
   is elsewhere. The game boots straight in and the stub accepts a single client, so start
   the script right away. If you disconnect, restart Dolphin.
2. In a second terminal:
   ```
   python tools/dolphin_coverage.py run --out coverage.json
   ```
   `--modules dol,game,menus,debug` selects what to arm (default excludes the DOL).
3. Play. Type a label plus Enter at each state change (`menu`, `exhibition`,
   `challenge`, `toy_field`, ...). Type `quit` to save and exit.
4. `python tools/dolphin_coverage.py report coverage.json > coverage.md`

## Gotchas

- The stub sends an extra empty packet after an interrupt; `Rsp.settle()` drains it.
  Without that every later reply is shifted by one.
- Reported PC comes from the stop reply's register `0x40`; `g` uses a different layout.
- Files that are not yet split show as `(unsplit)`, since only the split ranges map to a
  source file.
- Coverage shows when code runs, not why it exists. A file that runs in every mode is
  probably generic glue; one that only runs in a single mode belongs to it.
