# game/game/stadium/sta_c3  (.text 99.56%, 31/32 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadYoshiPark | pending | 96.99 | Placement loop needs an r16 copy and a spilled constant address. |

## loadYoshiPark
dead ends:
- Passing the plant cursor to both initializers makes the correct frame but extends its lifetime across iterations.
- Indexing the placement table from zero in each loop loses the saved table pointer.
worked:
- Use ActorObjectTable entries for both model groups. Keep the one-entry idle group separate.
- Keep the placement cursor and the draw cursor distinct. The count is signed.
dead ends:
- A temporary plant pointer at the loop top, an initializer-specific cursor or synchronized increments still leave the wrong register live. The target uses r3 for the first three byte fields and r16 for both initializers.
next: Check for a helper that takes the object and plant views as separate arguments.

## Open questions
- deadBallReason values 1 and 3 (Ghidra: home run, ground-rule double) are enum-shaped, but no enum exists in the headers.
- 0xC8 is named plantType here; Ghidra calls it activePlantType.
- fn_800B4C40 is declared here as f32(void* actor). Its prototype lives outside this unit, and it has no other callers.
