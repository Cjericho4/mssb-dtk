# game/game/stadium/sta_c2  (.text 98.97%, 86/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 94.82 | The stack size matches. The target spills the placement flag at 0xE0. |
| palaceMinigameObjectLoading | pending | 97.04 | The target saves one more GPR and uses a 0x70 frame. |

## loadWarioPalace
dead ends:
- Multiplication by -0.017453292f removes fneg and adds a pool constant.
- A count > idx guard adds 12 bytes.
- The loader keeps the animation indices and link loop values in registers. The target spills them.
worked:
- Keep the A8D0, A9D0 and ABD0 arrays separate so the compiler pools the section base.
- Use the initializers in .data from 0x182C0 to 0x188E4.
- Split the sun and star placement tables. Use ActorObjectTable entries and a byte flag for each terminator.
next: Compare the lifetimes of the model indices across the loader loops.

## palaceMinigameObjectLoading
dead ends:
- An idx < objectCount guard adds 12 bytes. A u16 index changes the loop.
worked:
- Use a u8 terminator and a conditional assignment for the shadow flag. A ternary emits neg, or and srwi.
- Split the placement arrays as in loadWarioPalace.
- Count models and stadium objects separately. Store the head pointer before configuring a spinner.
next: Check whether the placement count stays live during model loading.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
