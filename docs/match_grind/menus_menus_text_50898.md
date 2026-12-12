# menus/menus/text_50898  (.text 97.69%, 16/23 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_52690 | pending | 98.81 | case 1 menuNumber / lbl_800FEF70 scheduling; state 9 store order; extra `b` after the state 11 switch |
| fn_2_52198 | pending | 91.40 | lbl_800FEF70 row address add operand order; old8 / nv register swap |
| fn_2_5163C | pending | 99.93 | `lbz r8` vs `lbz r0` for the (s8) cursor reread |
| fn_2_51470 | pending | 85.24 | no open item recorded; it inlines fn_2_513E8 |
| fn_2_513E8 | pending | 89.09 | no open item recorded |
| fn_2_5135C | pending | 55.78 | lis/addi scheduling of the three tables; target loads before the base addi |
| fn_2_512C0 | pending | 85.39 | base + 0x7294 in a register with idx*2 separate (lhax/sthx); target has an extra dead `b` |

## fn_2_52690
worked:
- Redrafted from the asm. Cases in target order (11, 14, 13, 12, 15 and up).
- State 6 is a sub-switch on `B33_U16(2)`: 0 calls fn_2_51890 and inserts fn_2_89F70, sets 0x22 = 0x51; 1 calls fn_2_51C58 unless 0x22 == 0x51; 2 and 3 set 0x22 = 0x52, 0xE = 1, sub = 0; 4 calls fn_2_51A1C. The sub-switch is fn_2_520A4, which is inlined byte-identical.
- State 8 is the exitMenu switch with an empty case 0 and cases in order 1, 3, 2, 4. State 9 reads `s16 choice` (extsh.).
- Behaviour fixes: the old draft called fn_2_520A4 in state 6 (the target never calls it), and state 9 cleared the u16 at B33 +2 instead of offset 0.
- `inningSetting + 0x58/0x5A` replaced by `g_MenuControl.sceneMode` / `sceneState` (DOL symbol 0x800E877C).
next: case 1 menuNumber / lbl_800FEF70 scheduling.

## fn_2_52198
worked:
- It is the standalone state 1 prologue of fn_2_52690. fn_2_52690 calls it, inlined, byte-identical. 91.0 -> 91.4.
dead ends:
- Five address spellings of the lbl_800FEF70 row address: no gain.
next: lbl_800FEF70 row address add operand order and the old8 / nv register swap.

## fn_2_5163C
worked:
- Arrays indexed directly, no walker locals.
- Behaviour fix: `captainSelectedID[0] = g_Challenge[0x441D]` is one store before the loop (the draft stored every iteration).
dead ends:
- Cursor reread as `((s8 *)..)[i]`: 91.8. Inline expression: 96.4.
next: `lbz r8` vs `lbz r0` for the (s8) cursor reread. An s8 local gives 99.93; the load register is the remaining difference.

## fn_2_51470
dead ends:
- `textBanks[..]->strings[idx]` typed in both branches: 72.3. Kept the raw form.
next: none recorded.

## fn_2_5135C
worked:
- Direct casts instead of three pointer locals: 46.1 -> 55.3.
next: lis/addi scheduling of the three tables; the target loads before the base addi.

## fn_2_512C0
worked:
- `((u16 **)(STATE_BLOCK + 0x54AC))[idx]` (add and lwz 0x54ac): 71.4 -> 82.5.
dead ends:
- Five address spellings of the 0x7294 counter: no gain. The array-cast form gives add and displacement, 77.3.
- Switch label orders (4 / default / 0): all equal.
next: base + 0x7294 in a register with idx*2 kept separate (lhax/sthx). None of the spellings tried did that.

## Function boundaries
- The nlopez99 rep_09B8 split extends fn_2_512C0, fn_2_513E8, and fn_2_51470 by one instruction each. The next symbol in each case already matches in this tree. Check each boundary before using those bodies.

## Open questions
- Record accesses are raw `*(u8 *)(STATE_BLOCK + off)`. See MenuScriptState in text_4D960.c for the script fields.
- The inningSetting lead also named rep_0788 fn_2_20D08. Not checked here.
