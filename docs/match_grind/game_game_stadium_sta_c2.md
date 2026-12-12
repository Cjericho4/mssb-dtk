# game/game/stadium/sta_c2  (.text 98.82%, 83/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 94.49 | The stack size matches. The target spills the placement flag at 0xE0. |
| chainChomp_colveSpringForces | pending | 99.02 | The target keeps links in r31, the cursor in r30 and count in r29. |
| fn_3_CD968 | pending | 94.16 | params w/h in f31/f29 (target f29/f31) |
| palaceMinigameObjectLoading | pending | 96.90 | The target saves one more GPR and uses a 0x70 frame. |
| fn_3_CBC18 | pending | 99.33 | The target loads g_Minigame into r30. Our code uses r31. |

## loadWarioPalace
dead ends:
- `-0.017453292f * x`: removes an fneg, adds a pool constant (.rodata 99.82 -> 99.64).
- Tail-loop guard `if (count > idx)`: +0.36 but +12 B.
- Stack map: target spills ~9 values across the anim-index block and link loop; ours keeps them in registers. No lever found.
worked:
- `lbl_3_bss_A8D0` split into static `lbl_3_bss_ABD0[8]`, `lbl_3_bss_A9D0[8]`, `lbl_3_bss_A8D0[4]` (in that order), so the section base is pooled: 89.97 -> 91.09.
- .data split 0x182C0-0x188E4 with real initialisers: 83.04 -> 88.89.
- Each terminator flag (`done`) is a separate u8.
worked:
- Split the sun and star placement tables. Use ActorObjectTable entries, a common placement flag and separate object and entry pointers.
next: Compare the lifetimes of the model indices across the loader loops.

## chainChomp_colveSpringForces
dead ends:
- `==` / `!=` operand flips, decl swaps, `for (i = count - 1 ...)`: failed.
- fcmpu operand order: target has mag first, ours emits the constant first.
worked:
- Loop 3 `i++, links++` (walks the links parameter).
- `spring` declared after `amount`: 98.91.
worked:
- Walk the first loop with a separate cursor. Test the lengths directly.
next: Check whether the spring and damping terms come from a force helper.

## fn_3_CD968
dead ends:
- Decl sweeps (182 variants), statement orders, half-local forms, z-test and corner store orders: no gain.
- `(Vec*, h, w)` parameter rename: 94.24, but semantically wrong; rejected.
next: w and h land in f31/f29. No lead logged.

## palaceMinigameObjectLoading
dead ends:
- Tail loop wrapped in `if (idx < objectCount)`: 87.23 with +12 B. `u16 idx`: 85.35.
worked:
- `u8 done` flag instead of BOOL (clrlwi.).
- `shadowBit = 0; if (hasShadow && triangles) shadowBit = 1; o->_90b1 = shadowBit;` (a ternary gave neg/or/srwi).
- .bss split (see loadWarioPalace): 90.53 -> 94.16.
worked:
- Use ActorObjectTable entries. Count models and stadium objects separately. Store the head pointer before configuring a spinner.
next: Check whether the placement count stays live during model loading.

## fn_3_CBC18
dead ends:
- CC1D4 decl swap: no change. CC1D4 walking-pointer form: catastrophic.
worked:
- Inlined CC1D4 fixes: `0.017453292f * -ang` with `ang` un-negated (99.13 -> 99.23); `obj++, first++` (99.23 -> 99.28).
- A PalaceChompObj callback local adds a move and reduces the score to 98.60.
next: Check the input type of the inline fn_3_CBAFC call.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
