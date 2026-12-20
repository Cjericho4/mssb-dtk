# game/game/minigame/minigame_effects  (.text 99.96%, 124/125 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| piranhaPanic_updateBombExplosion | pending | 97.21 | In both size ramps the target computes the subtrahend's table row first but loads the minuend's entry first. |

## piranhaPanic_updateBombExplosion
dead ends:
- Naming the divisor in each branch or at function scope made no difference. A table pointer and a per-particle size helper both moved more loads.
- Split the size endpoints into local variables or use a separate alpha target. Neither form restored the missing address calculation.
worked:
- Use the ten-entry row offset separately for each table read.
- Shape found: in both branches the target computes the row (`li 10; bne; li 0`) for the subtrahend ([4] in the first ramp, [5] in the second) before the minuend's row, then loads the minuend's entry first. The current source computes the minuend's row first. The two ramps share registers, so changing one moves the other.
- `-([lo] - [hi])` in the first ramp: row order fixed, loads swapped, extra fneg, 96.35; in both ramps 95.81. `-(lo) + hi`: fneg/fadds, 94.52. `/ -len` 95.93, `* -scale` 92.27, `hi + -(lo)`: same as base.
- row or pointer locals (`lo = row(p); hi = row(p);`, `lo = 4 + row(p)`, `s32* lo = &params[...]`): 82.85-95.00 (one ramp), 86-87 (both). `from`/`to` float locals: 75.43.
- mgFxTableRow as a ternary, if/else with two returns or if/else assignment: 56.76.
- `s32 mgBombParam(p, index)` table helper for the size entries (81.93) or for every entry (81.16).
- ramp helpers taking the endpoints as arguments (`(to - from) / len`, with or without scale, or a difference helper): 75.39.
- literal 100000.0f in one or both ramps, non-const static sizeScale, index spellings (`row + 5`, `(params + 5)[row]`, `*(params + 5 + row)`), extra parentheses, dropping the casts, `scale *` first: identical code.
next: the subtrahend's row inline is expanded first while the expression is still evaluated left to right; look for a source form (a macro, an inline with the row computed in a different place, or the index helper taking the offset) that makes MWCC expand the right-hand row call first. needs a fresh reader.
