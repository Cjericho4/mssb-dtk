# main/Unknown/File_0x80058050  (.text 73.29%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| scoutFlagMenu | pending | 73.29 | loop body codegen: target reloads the aiPosSwapInputs bytes through r3 (base + 0x10000 - 0x3080) each iteration with lwzx; ours hoists the pointers. The home_AwaySetting == 1 compare shape (xori/cmpwi vs cmplwi/bne) |

## scoutFlagMenu
worked:
- Draft from the asm: prologue, addGraphicsElementToScene, 9-player loop, slot-4 frame, opponent-captain branch: 39.06.
- SHOW-record block as a macro, duplicated per branch, and if/else instead of ternaries for the slot choice: 39.06 -> 69.14.
- Opponent captain copied to a signed s32 local before the compare (target uses cmpwi): 69.14 -> 70.26.
next: write the byte stores and loads against one base pointer; try the home_AwaySetting == 1 test in the xori-shaped form.

## Open questions
- `teamName[1]` (0x470E in Static_Stats_Tables) is used as `(x % 4) << 16` for the frame of the opponent-captain record. The codegen matches; the field name is a guess from the header and was not renamed.
- `lbl_80107688` is declared `UIRecordDescriptor lbl_80107688[]` in this file's header. The name comes from symbols.txt; the real name is unknown.
- `fn_80057CAC` is declared `void fn_80057CAC(void)` in this file's header. It is not yet in its own source file.
- extab and extabindex score 0%. Our object emits no `@etb_800062B0` / `@eti_80007F68` symbols. The target extabindex points at scoutFlagMenu with size 0x344 and its extab flags say "Large Frame, saved GPR r24-r31". The cause is probably a unit-level setting. configure.py was not checked.
