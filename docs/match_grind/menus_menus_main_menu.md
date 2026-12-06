# menus/menus/main_menu  (.text 99.43%, 12/15 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDemoMatch | exhausted | 97.14 | register renumbering across the 6x54 loop and its writeback |
| fn_2_2D1C | exhausted | 96.63 | per-copy `cmpwi`/`bge` guard before each unrolled copy; register renumbering |
| mainMenuScreen | exhausted | 99.72 | 2 jumptable loads that cannot match by name; register renumbering; `lbl_803CBCD0[0x10]` relocation fold |

## loadDemoMatch
dead ends:
- cache the three loop bases (`unlockableCharacter_noDupeNoGapCharID`, `g_d_GameSettings`, `characterStaticIndexes`) at function top: 76.30 (from 96.79)
- `g_d_GameSettings[i + 0x1A]` subscript order: tied at 97.14
worked:
- full body from the recon: mode switch, 6x54 loop, roster calls, `selectRandomStadium` tail
- `int v;` instead of `u8 v;`: the `extrwi` becomes the target's `srwi 5` (96.59)
- outer loop reads `v` from `g_d_GameSettings` before `want`
- local declarations in the order `int v; u8 want; int j; int i; u8 *flags;` (97.14)
next: none logged; the log calls the rest register renumbering only.

## fn_2_2D1C
dead ends:
- cache four bases (`tbl`, `e64`, `cur`, `lineup`) at function top: 57.71 (from 62.36)
- two sequential 9-iteration loops with `lp += 0x24` between them, instead of the `t < 2` wrapper: 73.44 (from 78.53)
- `u8 *rec = &Static_Stats_Tables[slot];` hoisted into the inner loop: tied at 77.88
worked:
- per-outer-iteration pointers `slotp`, `ep`, `cp` declared at top and kept out of the inner loop: 62.36 to 77.88
- walking pointer `lp = lineUpInfoStruct`, indexed `lp[i*4+k]`, with `lp += 0x24` once per outer iteration: 78.53
next: find the source shape that makes MWCC keep the per-copy `cmpwi`/`bge` guard. Ours drops it.

## mainMenuScreen
worked:
- 13-state switch on `lbl_2_bss_20[0]` in numeric order, with the inner switch on `menuControlVariables->unk6` and the `fn_2_1D28` body copied into case 0: 0.41 to 90.39
- `u8 *tbl = lbl_2_data_180;` at function top, and the four `diskReadRelated` calls take `&tbl[0x2C4]` and so on: 90.39 to 96.30
next: none logged; the log reports no reachable source spelling for the `lbl_803CBCD0[0x10]` fold.

## Open questions
- report.json shows 100% for fn_2_1578, fn_2_1800 and fn_2_1DC8, but the log says their jumptable loads cannot match, because no menus unit has a `.data` range in `config/GYQE01/menus/splits.txt`. Recheck that cap.
- report.json shows 100% for fn_2_1A88, fn_2_2BB8 and mainMenuRelated. The log ends with them below 100% and records no change that closed them.
- Naming: fn_2_1D54 may be `moveMenuCursorWrapped` (Medium confidence, not applied; which input bit is up is unknown). No proposal exists for the other 10 `fn_2_*` names.
- No enum found in `include/` for the state values: `lbl_2_bss_20[0]` (13 states), `menuControlVariables` +4 (11 states, mainMenuRelated), `lbl_2_bss_F410[0]` (7-entry menu cursor), `menuControlVariables` +6 (values 6..15, mainMenuScreen).
- Stale prototypes, not edited: `changeScene`, `updateCharacterSelectProcessCode`, `DraftRandomTeamDemo` and `diskReadRelated` in `include/Unknown/File_0x800204cc.h`, `File_0x800625a4.h`, `File_0x80067f70.h` and `File_0x80035838.h` disagree with the asm. This unit uses local prototypes.
- Copies must stay in sync: mainMenuRelated `case 0` is a verbatim copy of the fn_2_1A88 body, and `case 2` a copy of the fn_2_1578 body. mainMenuScreen `case 0` copies the fn_2_1D28 body. Mirror any edit to the copies.
