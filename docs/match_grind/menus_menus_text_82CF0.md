# menus/menus/text_82CF0  (.text 98.83%, 18/20 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_845A8 | pending | 98.95 | callee-saved numbering (scene r28 vs r27; loop variables permuted); lis order of lbl_2_data_2D998 in the prologue; menuCursors load scheduling in case 0x27 |
| stadiumRandomRelated | pending | 94.05 | target CSEs tbl+0x2EC into r28 only inside the cd[0] != 0 branch; ours hoists it into callee-saved regs |

## fn_2_845A8
worked:
- Cases in the target's text order: 0x27, 0x24, 0x26, 0x25, 0x31, 0x28.
- Case 0x27 rgba as `for (i = 6; i < 12; i++)`, with the cursor read once.
- Two-term counts as `count = a != 0; if (count + (b != 0) == 2)`.
- Stores to 0x954 and 0x955 go through s8 (`li -1`).
- Tail: separate `== 0x25` and `== 0x24` returns, cursor read before the screen check, `icons = tbl + 0x2EC` local, and `(s32)u16 > 0x12C` (cmpwi).
next: callee-saved numbering (scene r28 vs r27; loop variables permuted), the lis order of lbl_2_data_2D998 in the prologue, and menuCursors load scheduling in case 0x27.

## stadiumRandomRelated
dead ends:
- `icons` pointer local, and `tbl[0x2EC + i]`: both scored below the constant-address base form (diff numbers 91.45 and 90.9, against 93.92).
worked:
- Redecompiled from the asm: reset loop 6..11, nested cd[0] and cd[1] selects, s16 icon local, stadiumIsLocked as an inline BOOL, count and need zeroed before the cd[1] check (diff numbers 62.35 to 90.90).
- Icon table read as `(lbl_2_data_2D998 + 0x2EC)[i]`, prev-icon select as if/else, arg+6 record via stadiumCursorRec, and `s32 need; s32 count;` order (diff numbers 93.92).
next: the target CSEs tbl+0x2EC into r28 only inside the cd[0] != 0 branch, and re-derives `addi r3,r29,0x2ec` at each other use. Ours hoists it into callee-saved regs.

## Open questions
- objdiff unit diff and the report differ slightly. One example: fn_2_854B0 is 99.85 in the diff and 100 in the report. Use the report for percentages and objdiff for the remaining diff.
