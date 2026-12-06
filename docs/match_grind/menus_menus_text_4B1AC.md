# menus/menus/text_4B1AC  (.text 95.24%, 8/16 functions matched)
readability pass pending: fn_2_4CD30, fn_2_4CB94, fn_2_4C81C, fn_2_4C3D8, fn_2_4C3C4

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_4C3EC | exhausted | 77.60 | target addresses superstarUnlocked+0xF8 as one relocation (lis, then addi sym+0xF8). Direct indexing is far worse |
| fn_2_4D378 | pending | 93.89 | per-character copy loops; with the shared save helper, 93.89 (the loops written in place scored 94.66) |
| fn_2_4D67C | pending | 94.11 | per-character copy loops, using the shared saveChallengeProgress helper |
| fn_2_4D194 | pending | 93.51 | not yet examined |
| fn_2_4C9C4 | pending | 94.64 | not yet examined |
| fn_2_4C6A8 | pending | 98.92 | no attempts logged in this file |
| fn_2_4B2D0 | pending | 95.81 | restore loop via the restoreChallengeProgress helper; per-character record pointer form |
| fn_2_4B1AC | pending | 99.45 | no attempts logged in this file |

## fn_2_4C3EC
dead ends:
- Direct indexing of superstarUnlocked[0xF8]: 51.
next: none logged. `superstarUnlocked + 0xF8` and `&superstarUnlocked[0xF8]` produce the target's sym-then-addi form, but the score stays at 77.60.

## fn_2_4D378
dead ends:
- Loops written in place: 94.66 (the shared helper form gives 93.89 here and was kept for the gain in fn_2_4D67C).
next: none logged.

## fn_2_4D67C
worked:
- Shared saveChallengeProgress inline helper, also used by fn_2_4D378: 73.46 -> 94.11.
next: none logged.

## fn_2_4B2D0
worked:
- restoreChallengeProgress inline helper with a per-iteration `ChallengeTrackingStruct *record = &characters[i]`. The direct form folds k*0x34 into displacements: 78.45 -> 95.81.
next: none logged.

## fn_2_4D194
next: not yet examined.

## fn_2_4C9C4
next: not yet examined.

## Open questions
- fn_2_68690 prototype is kept as s8. See the comment in the file.
- superstarUnlocked+0xF8 is probably a struct member in the original. No name yet.
- fn_2_4CEE0 compares a (>= 6) with 0..3. The quirk is kept as found.
