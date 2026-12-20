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
- A block boundary is what holds the Z statement back: the X store and reflection in one `if (collision == WALL)` and the Z store (direct `probe.src.z`) in a second `if` on the same test gives exactly the target's order and registers, 99.12, but keeps the second `cmplwi; bne`. A flag set in the first `if` and tested by the second 99.02, collision reset to 0 and retested 98.78, the second test nested inside the first 98.99, a static inline doing the wall test and returning TRUE 98.77.
- Forms that leave no branch all merge the block: `do {} while (0)` or `for (;;) { ...; break; }` around the reflection, `goto L; L:`, an extra block scope, `if (TRUE)`, an empty `if`, a `while` with break, a switch on collision 96.28, an empty then-arm with the body in the else, `return;` at the end of sD_ReflectStarArc, static inline wrappers around reflection and X store (with or without Z, nested inline): 94.21 to 96.69.
- A volatile read or store of Z: 96.69, so the order is not decided by memory dependences.
- sD_ReflectStarArc's two reflections as a two-pass loop: not unrolled (60.72 standalone).
next: Find a source form that ends the reflection block without emitting a branch. Note: the permuter base for this function scores far from the real build (frame 0xA0 vs 0x90) even with sD_ReflectVec, sD_ReflectStarArc and sD_NewStarArc pasted in as static inline; that needs fixing before a run means anything.
