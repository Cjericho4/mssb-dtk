# game/game/minigame/minigame_framework  (.text 99.96%, 57/59 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameCharSelectUpdate | pending | 99.85 | Participant comparison at +0x7bc and two control-flow differences in opponent selection. |
| minigames_pickOpponentsAndLoadStats | pending | 99.75 | The pool pointer, pool index and duplicate index rotate through r8, r9 and r10. |

## minigameCharSelectUpdate
dead ends:
- Reversing the comparison changes the branch but keeps the registers swapped. Splitting the continue tests leaves the branch merged.
- A two-dimensional cast changes the addressing mode. A separate index for the clear loop also changes later code.
- Nesting the two tests or using an empty positive arm before continue produces the same branch pair as the combined guard.
- The participant limit cached in a byte local for the inner comparison, and `i` used for both the clear loop and the slot loop after it: 99.93; the opponent loop then still combines the two branches after confirmedInd. Not in the source (a 0.08 gain). The lines below were measured on that form.
- Negated `&&`, De Morgan forms, a comparison of the `&&` with FALSE (99.75), a ternary (99.69), a one-case switch, `else if`, an explicit goto over the continue, and a dead statement, empty block or `do {} while (0)` before the continue: all merge the branch.
- A redundant second test (`if (confirmedInd != 1) {} else if (confirmedInd == 1) continue;`) gives `bne body; beq next` (99.96). The target has `bne body; b next`. Other second tests (non-zero, `>= 1`, the slot state, a cast) score the same or lower. Not kept: the shape is not credible source.
- Static inline predicates with early returns: one for both tests 99.00 (three shapes), one for the confirmed test alone (four shapes) same as now.
- An empty static inline call (no argument, or the slot) before the `continue`, with the tests split or combined; `pad = pad;` or `i = i;` there; a switch on confirmedInd with `case 1: continue;` alone or with a `default: break;` before or after it: same code. `case 0: break; case 1: continue;`: 99.87.
next: The target keeps a block holding only the jump to the loop increment between the second test and the body. Look for a statement on the confirmed path that leaves no instruction after register allocation, or a matched function with the same `bne; b` pair.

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
next: Only registers differ now. The target gives the pool entry pointer r8, the pool index r9 and the duplicate index r10; ours gives the duplicate index r8 and shifts the other two up.
