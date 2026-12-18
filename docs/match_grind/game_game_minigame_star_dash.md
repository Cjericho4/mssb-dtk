# game/game/minigame/star_dash  (.text 99.96%, 70/71 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| sD_UpdateStar | pending | 99.02 | The source Z load precedes reflection. The target loads it after the last path store. |

## sD_UpdateStar
worked:
- Keep the source Z in a separate local when the star reflects.
dead ends:
- Move the position stores across reflection or use probe.src.z directly. Both change register allocation.
- A pointer to the star position or the sweep start does not defer the Z load.
- Expanding reflection or wrapping the position stores in a helper and reversing path stores did not defer the load without regressing the standalone reflection.
- Direct `SD.starPos.z = probe.src.z` after the reflection (96.69): the load and store move into the middle of the reflection and its float registers change. Reading it through a cast, a Vec pointer or a float index, storing through a cast, or a local assigned after the reflection: same code.
- Direct read with the X value in a local before the reflection 95.95, X store before the reflection 94.21, Z statement before X 96.11, both values in locals after the reflection 96.98, Z stored both before and after the reflection 97.88.
- Without any Z statement the reflection's registers match the target exactly, so the late Z read is what moves them. A saved and restored Y in place of Z takes f31 the same way the early Z local does.
- The Z value read through a static inline that takes a Vec or probe pointer (a getter, a setter, or one helper for both stores): 96.69 to 96.82, the same code as the direct read.
next: Find what keeps the Z read and store after the last path store in the target. In ours nothing stops them moving up into the reflection.
