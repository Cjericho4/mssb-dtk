# game/game/minigame/star_dash  (.text 99.79%, 68/71 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| sD_UpdateStar | pending | 99.02 | The source Z load precedes reflection. The target loads it after the last path store. |
| sD_SegmentHitsCircle | pending | 99.82 | Two pairs of floating-point registers differ in the projection. |
| sD_UpdateAI | pending | 98.56 | The loop spills a second g_Minigame base pointer at stack offset 0x434. |

## sD_UpdateStar
worked:
- Keep the source Z in a separate local when the star reflects.
dead ends:
- Move the position stores across reflection or use probe.src.z directly. Both change register allocation.
- A pointer to the star position or the sweep start does not defer the Z load.
next: Compare the two inlined path stores in sD_ReflectStarArc with the standalone function.

## sD_SegmentHitsCircle
worked:
- Use a VecXZ for the segment delta. Declare ez before ex.
dead ends:
- Reuse the input coordinates. Reverse the X and Z calculations. Group the edge, normal or squares in vectors.
- A helper that returns the delta by value leaves the two register pairs reversed.
next: Compare the projection with the distance calculation in sD_ThwompPlace.

## sD_UpdateAI
worked:
- Use a pointer to the AI state and a tangent helper that takes a signed angle offset.
dead ends:
- Add an input pointer or a local player record. Group the coordinates in a VecXZ. Call sD_ClearAIInputFlags for the first loop.
next: Check whether grouping the input arrays under one pointer removes the second base register.
