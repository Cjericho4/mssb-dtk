# game/game/minigame/minigame_framework  (.text 99.99%, 58/59 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigames_pickOpponentsAndLoadStats | pending | 99.75 | The pool pointer, pool index and duplicate index rotate through r8, r9 and r10. |

## minigames_pickOpponentsAndLoadStats
dead ends:
- An int loop index enlarges this function. A signed-long cursor does not change the allocation.
worked:
- Reuse the caller’s slot index for assignment, initialise it before the cursor and inline just the duplicate lookup.
- Read each candidate once per duplicate comparison.
- `cursor = i`, chained assignment (99.25, 92.21), both in the `for` initialiser, cursor first (99.54), cursor initialised at declaration (99.54): the cursor still gets its own `li`.
- s32 or u32 cursor, s32 j and k, four declaration orders of cursor, j and k: same code. Sweep, plain (41 variants) and `--perm` (108 orders of the leading locals): no gain.
- With `cursor = i = 0` the cursor's zero is loaded first and the byte offset becomes `slwi r7, r6, 2`, so the compiler no longer treats the cursor as a known zero there.
- int or s32 cursor and j, with the cursor set to 0, i, `(int)i` or `(s32)i`, before the loop or in its initialiser (31 combinations): same code. docs/matching/registers.md has no entry for this `li` then `mr` zero.
- The duplicate lookup written out in the loop (98.85, 99.01 without the candidate local), the cursor stepped in the `for` header (99.51), a `while` form (same), the cursor assigned from j after the loop (96.88).
- Use the function's `idx` local as the pool cursor: the cursor's zero becomes a copy of the slot index's (99.57 to 99.75). `count` scores the same.
- A fresh cursor local at function scope (declared last or first, or with an earlier dead `= 0`): same as the block local (99.57).
- With the reused cursor: j or k swapped in declaration order, moved to function scope (four orders) or typed s32; j or k reusing `idx` or `count`; k dropped; three orders of the locals at the top; the pool entry read into `idx` first: same code.
- With the reused cursor: lookup helper with reordered parameters, a pointer to the entry, the candidate declared in the loop or an s32 index: same code. Without the candidate local 99.71, the helper's locals swapped 99.58, `used[k]` compared first 99.65, a return inside the loop 96.63, the lookup written out 99.14 (98.98 with a candidate local), the whole search in a second helper: same code. An int slot index 96.85.
- The whole assignment loop in a static inline with its own i, cursor, j and k (24 declaration orders): 99.38; the cursor's zero is a separate `li` again.
- Duplicate lookup: condition read twice instead of a candidate local 99.71, a while loop, s32 k, `used[k] == candidate` first: same code; a return inside the loop 96.63. Lookup on `idx` instead of j 99.69; assigning `pool[idx]` after the loop 95.90. Caller testing `k == 4` 99.73; the lookup result tested directly without k, or `if (k < 4) idx++; else break;`: same code.
- decomp-permuter, 30 minutes at -j 1 (about 5,000 candidates) from the current source: nothing below the base score.
next: Only registers differ now. The target gives the pool entry pointer r8, the pool index r9 and the duplicate index r10; ours gives the duplicate index r8 and shifts the other two up.

## Open questions

- The skipped slot in minigameCharSelectUpdate has a separate jump to the loop increment. The readiness assignment reproduces that branch. It has no observable result. The original expression is unknown.
