# main/Unknown/File_0x80049220  (.text 99.61%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| controlOptionsScreen | pending | 99.61 | the target keeps `&opt[0x65]` in r30 (`addi r30,r30,0x65` after the copy, final `stb r31,0(r30)`); ours keeps `opt` and stores `0x65(r30)`; also `extsb r0; mr r31` where the target extsb's straight into r31 |

## controlOptionsScreen
worked:
- local controllerInputStruct zeroed through a pointer (`in = &inputs; in->x = 0`) so it stays in memory: the target's three `sth` zeros (83 to 85)
- read the buttons as `inputs.processedInput` / `inputs.newInput` instead of copying into u16 locals (to 97.4)
- `value = (s8)opt[0x65]` before `opt[0x69] = opt[0x65]` (removes a reload)
- no hoisted `u8 *gs` local: `GS` macro so each branch rematerialises the gameSettings address (to 95.5 at that stage)
- `value` declared before `opt`; `idx = port` before `found = TRUE`; `!= GAME_TYPE_TOY_FIELD ? 4 : 2` order
- early returns for `!found` and for the currentCharacterSelectProcess guard (`beq body; b exit` shape)
dead ends:
- `u16 inputs[3]` array: optimised away, frame 0x10
- whole-struct assignment (lwz/stw copy): 81.44
- `= {0}` / `= {0, 0, 0}` initialiser, at top or in the inner block: sdata2 template copy (82.3 to 83.1; 94.57 in the final form)
- memset(&inputs, 0, 6): real call, not inlined in this unit (orderchange/options_screen also call it)
- field-by-field zeroing without the pointer: struct promoted to registers, stores vanish (93.86 final form)
- zeroing via a 3-trip u16 loop: same as the pointer at the time, rejected as less readable; inline helper taking &inputs: 93.19
- value forms: chained `value = (s8)(opt[0x69] = opt[0x65])` same; copy-then-read 97.07; `opt[0x69] = value` same; s8 value 97.86/98.07; ternary for the 4/3 wrap 96.81; pre/post inc forms same
- `opt` as `s8 *` (no cast): fixes the mr and the register roles but still has no addi, and scores 99.41
- pointer to the 0x65 byte (`&GS[idx + 0x65]`, `sel = &opt[0x65]`): 95.5 to 98.95
- index forms `GS[(u8)idx + 0x65]` with no opt: 96.01; `gameSettings.unk33[(u8)idx + 0x32]`: 98.95, gives the target's addi but swaps value/address registers (r30/r31) and keeps the mr
- typed header fields (`s8 sel[4]` at 0x65, `s8 tgt[4]` at 0x69 in GameSettingsScreenState, tried and reverted): 99.53, addi and no mr but r30/r31 swapped; u8 fields 98.95
- cast struct views `((View *)&gameSettings)->sel[idx]` (1-D, 2-D, slots[8..9]): 93.7 to 96.0
- `GameSettingsScreenState *st` local: 95.17; `u8 i = idx` index local: same
- declaration-order permutations (sweep --perm) on the opt, unk33 and typed forms: none better
next: find a form that is both an array-member access (for the addi) and keeps `value` the older register; maybe the original had a different struct nesting at 0x65 (sub-struct holding both arrays) or idx as a different type

## Open questions
- gameSettings (GameSettingsScreenState) has no named fields at 0x36 or 0x65..0x6C; File_0x800542c4.c's SetUpSelection suggests mode at 0x36, selected[4] at 0x65, target[4] at 0x69. Readers sign-extend the 0x65 bytes (here, File_0x800494cc, File_0x80049d8c), so s8 is likely.
- gameSetUpStep currentCharacterSelectProcess codes 0x30 and 0x2C have no CHAR_SELECT_PROCESS names.
- menuNumber[0], [8] and [9] hold the 0x14 and 0x6 values. These look like a menu-id enum, which the repo does not define.
- g_d_GameSettings._06 compared with 2 ("in game" per its comment) has no enum.
- sndFXRelated ids (0x8, 0x4, 0x200), the sndFXStartEx id 0x1B7 and its pan 0x3F are literals. No SND_FXID names found.
