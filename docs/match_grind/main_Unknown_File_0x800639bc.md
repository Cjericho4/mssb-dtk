# main/Unknown/File_0x800639bc  (.text 100.00%, 4/4 functions matched)

Status: complete

## Open questions
- Animation ids are raw numbers (0xD, 0x1D-0x20, ...). No enum in the repo for fielder animation states.
- fn_80064534 (resets the mini-game records `lbl_803616CC` from default tables) has no tie to this unit's code: no shared literal pool, and its tables are in the first .data block (0x800E869C-0x800E8AA8), not this unit's .data. Placement here is the default rule only (docs/splits.md, 2026-12-10); it may belong to its own unit or to minigame code.
- `MinigameRecords` is typedef'd both here and in src/game/minigame/minigame_framework.c; it belongs in include/game/minigame/minigame_framework.h.
