# main/Unknown/File_0x8004c9fc  (.text 97.02%, 22/34 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8004CCC0 | pending | 97.11 | flags variable init placement (r5 vs r9); lis/addi order after text_initializeNewChannel |
| fn_8004D460 | pending | 99.39 | frame 0x20 in target, 0x10 here; i and pointer increment order |
| fn_8004D4F0 | pending | 99.43 | addi order (pointer vs index increment) in the search loop |
| challengeCaptainSelect_returnsCharID | pending | 96.96 | no open diff recorded |
| fn_8004DB90 | pending | 99.55 | hoisted &cs[0x78 + p] and &cursorPos[p] pointers in the 0x8D-indexed loop; ours folds the displacement |
| fn_8004E2EC | pending | 97.43 | target keeps lbl_800FCA60 in r26 across addGraphicsElementToScene; ours rematerialises |
| captainSelect_processCursorMovement_getCharID | pending | 88.26 | target keeps charSelectStruct and lbl_800FCA60 in r30/r31; sixth slot check of the unrolled search |
| fn_8004F10C | pending | 99.98 | one register swap: slotTeam byte in r5 vs r7 before extsb |
| fn_8004F964 | pending | 94.58 | target strength-reduces icons[i], anchors[i], slotTeam[i] to walking pointers; ours indexes |
| charGrid_moveCursor | pending | 90.20 | target keeps charSelectStruct and lbl_800FCA60 in r30/r31 across the function |
| fn_8005138C | pending | 99.98 | one register swap: slotTeam byte in r5 vs r7 before extsb |
| fn_80051D00 | pending | 93.75 | target keeps ten saved registers (graphicsRelatedArray hoisted, charSelectStruct twice); ours eight; structural |

## fn_8004CCC0
next: flags variable init placement (r5 vs r9), and lis/addi order after text_initializeNewChannel.

## fn_8004D460
dead ends:
- values[4] array with a one-iteration loop -> frame not reproduced
worked:
- `values = &value;` (the target keeps the parameter in its frame: stw r4, 8(r1)); the O2 pass took the function from 84.44 to 99.39
next: the i and pointer increment order (same as fn_8004D4F0). The 0x20 frame is still open.

## fn_8004D4F0
next: pointer-walk loop (row[i]) or reorder the increments in the search loop.

## challengeCaptainSelect_returnsCharID
dead ends:
- Local s32 slots and cursor with write-back in the up/down do-loops: 81.99%, against the 87.93% draft.
- Same with s32 n and a cursor local: 86.45%.
- s16 n only: 86.47%.
worked:
- cursor wrap loops on CHAR_SELECT_HALF(0x18); with cursorPos[0], MWCC turns the wrap into a branchless select
- timer byte read directly with (s8) casts (87.93 to 96.96 with the O2 pass)

## fn_8004DB90
dead ends:
- casts on the hoisted pointers -> no gain
- pointer expressions -> worse
next: a loop-local pointer form that keeps the displacement unfolded.

## fn_8004E2EC
dead ends:
- pointer locals for icons and anchors -> 93.32 (inline form 96.42)
- ptr++ walk -> 95.78
- CSS_SCENE_RECORD_AT(i, n) -> 87.64; item initialised at declaration, u8 mode, descriptor local -> not better
worked:
- `(challengeCaptainCharIDArray + mode * 6)[i]` and `(lbl_800FE924 + mode * 6)[i]` inline -> 96.42
- declaration order item, mode, i (sweep) -> 97.43
next: write `firstHandle + i` in the target's order, so currentDrawingItem loads straight into its saved register.

## captainSelect_processCursorMovement_getCharID
worked:
- lbl_800FCA60 + offset macros on the real objects, then sweep `u32 other` -> `s32 other` (85.21 to 88.26 over the O2 and O3 passes)
- slot search `for (n = 0; n < 5; n++) { if (slot[base + idx] < 0) break; idx++; wrap }`, unrolled by MWCC
- nav row pointer `row = NAV + (cur % 6) * 6`, hoisted
next: register allocation (target keeps charSelectStruct and lbl_800FCA60 in r30/r31 across the function).

## fn_8004F10C
next: the slotTeam byte is in r5 here and r7 in the target, before extsb.

## fn_8004F964
dead ends:
- int i, declaration permutations, `i + N` record indices -> no gain
- real objects instead of the data pointer form -> neutral (94.58)
next: walking pointers for icons, anchors and slotTeam, as the target does. Not tried in this function yet.

## charGrid_moveCursor
dead ends:
- Icon table referenced as lbl_800FCA60+0x1424 instead of characterIconsOnCSS: 67.65%, against 68.37%.
worked:
- nav cases as search then store: `for (k...) if (free) break; if (k < 12) { store; sfx }`
- conditions split as the target does: `cs[0x4C] != 0 && timer >= 0`, `slotTeam >= 0 && timer >= 0`
- lbl_800FCA60 real objects in place of the `u8 *data` form (87.56 to 90.20)
next: register allocation (target keeps charSelectStruct and lbl_800FCA60 in r30/r31 across the function).

## fn_8005138C
next: the slotTeam byte is in r5 here and r7 in the target, before extsb.

## fn_80051D00
dead ends:
- lbl_800FCA60 real objects in place of the data form -> 92.39 (objdiff), worse than 93.75; kept the data form
next: none recorded. The log calls the register count structural, not data.

## Open questions
- Names: unk01 of Unk803C5F74 is a text-popup type from 0 to 10 (7, 8 and 10 hide parts; 9 loads icon 0xCD). unk1D shows sound 0x1C2. No enum exists.
- charSelectStruct raw offsets (0x74 team CPU flag, 0x78 per-port cursor state, 0x7C-0x7E scene state, 0x7F port timers, 0x8C/0x8D mode and port, 0x8E-0x92 scene flags) are CHAR_SELECT_BYTE() views. Promote them to CharSelectState fields once the menus REL side is reconciled. The shared header include/Unknown/File_0x8004e5b4.h is not touched.
- Readability: char-ID tables compare with 0xFF, because the table is a u8 view and CHAR_ID_NONE (-1) does not apply. Timer values -1 and -2 and the 0x1B7 cursor sound have no enum.
- fn_8004DB90 re-reads cs[0x8D] on every unrolled step, which looks like an original-game quirk (wrong index variable). It is kept as in the target.
