# game/game/minigame/minigame_effects  (.text 99.95%, 123/125 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| starDash_stopAllSparks | pending | 94.29 | The target seeds the loop counter with mr r31,r30. C emits two li instructions. |
| piranhaPanic_updateBombExplosion | pending | 97.21 | In both size ramps the target computes the subtrahend's table row first but loads the minuend's entry first. |

## starDash_stopAllSparks
dead ends:
- An explicit life parameter, a while loop and the second stop helper retained both li instructions. Passing a cast in the call lost 8 bytes.
worked:
- A signed byte index local keeps the target loop size.
- An int index with a signed byte test in starDash_stopSparks preserves both functions. The two zero loads remain.
- A signed byte parameter adds an extsb at +0x208 in sD_UpdateStarAndHolder. The target extends the index in starDash_stopSparks at +0x28.
- index at function scope: same; declared before i 87.40; u8 or u16 i 88.43; while with `u32 i = 0` and do/while: same; int index = (s8)i 87.40; (s32)index at the call: same; index as second counter 59.43
- body written out in the loop (no call): 93.14 and still two li; chained `life = i = 0` or a `life` local: constant-propagated back to li
- matched twins (sta_c6 fn_3_E6A48, awardScoutFlagsSequential, palace objects) get `li; mr` from a strength-reduced induction variable, but r31 here is never incremented
- index initialised to 0 at its declaration, in the `for` initialiser or chained with i: same. index assigned in the loop test 89.71; a `while` or `do` with index stepped after i 82.26; an s8 loop counter 80.06.
- life passed to a static inline copy of the stop helper from a u32, int or s16 local (set with i in the `for`, before it, copied from i, or as i's start value), or as `i * 0`: all folded back to two li. `while (1)` with a break, a goto loop, an int counter with a `(u32)` test: same. The loop in a static inline (with or without the start as a parameter) 93.14; a one-call inline wrapper taking s8 67.49, taking u32 87.40.
- `for (i = 0, index = 0; ...)`, `4U` or `(u32)MG_PLAYER_COUNT` bound with int i: same; index stepped in the for increment (`i++, index = i` or `index = ++i`): 82.26.
next: `mr r31, r30` is an IR copy, not a reused constant (MWCC rematerialises constants with li), so the source probably copies a variable that holds 0 at loop entry into the value stored to life; check whether the original loop had a derived induction variable that was later folded, or a callee with a second counter. Permuter: its C parser crashes on this unit's base.c (AttributeError in ast_util.process_decl), so it has not been run. needs a fresh reader.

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
