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
- difference helpers whose arguments MWCC evaluates right to left: `mgFxIdxDiff(5 + row(p), 4 + row(p), sizeScale)` gives the target's row order and load order, but the offset is added before the shift (addi + lwzx) instead of folding into the displacement, 95.00 (ramp 1 only); `mgFxRowDiff(row(p), row(p), sizeScale)` with the offsets in the body folds them, 94.42 on ramp 1 but 87.16 on both ramps; a `key` argument (`[key + 1 + to] - [key + from]`) 87.16; pointer arguments `&params[5 + row(p)]` 93.25; `(to, from)` endpoint values 93.36.
- `mgFxIdx(p, n)` returning `n + row` 93.49; `MGROW` / `MGIDX` ternary macros 84.58; `mgRowPtr(p)[5]` 91.88; `mgFxSize(v)` float helper 87.16.
- row inline returning or holding u32/int: same; s8/s16/u8/u16: 79-89. Taking `p->kind` as a u8/u32 argument: same; s32 or s8: 93-95. Making it plain `static` or extern: same.
- casts on one operand: `(f32)(s32)`, `+()`, `(f32)()` wrapper, `(s32)row`: same; `(f64)` 91-93; `/ (f32)sizeScale` on the subtrahend 97.15 but loads sizeScale twice.
- alpha without the alphaFrom local (`[8] - [7]`, `-[7] + [8]`, `-([7] - [8])`): 93.2-93.5. Reusing alphaFrom as an int local for the size subtrahend in both ramps: 83.61.
- literal 100000.0f in one or both ramps, non-const static sizeScale, index spellings (`row + 5`, `(params + 5)[row]`, `*(params + 5 + row)`), extra parentheses, dropping the casts, `scale *` first: identical code.
- checks: types fixed (s32 table, typed MGParticle fields); no twin, since the barrelBatter and releaseRing ramps index their tables with constants; helpers tried above; pairs: the right-to-left helper on both ramps and with the alpha local scored lower.
- permuter, 30 minutes at -j 1 (private copy with the ast_util patch, about 3,600 candidates): nothing below the base score of 730.
next: the right-to-left argument order of an inline call is the only form found that reproduces the target's row order with minuend-first loads; look for a helper shape where the arguments are the rows (so the offsets still fold into the displacement) and that fits both ramps and the alpha lines, perhaps one helper computing size and alpha steps for a key. Otherwise needs a fresh reader.
