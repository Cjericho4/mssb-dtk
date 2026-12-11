# main/C3/control/frustum  (.text 99.85%, 2/3 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| checkPlaneIntersection | exhausted | 99.58 | 4-plane test: the `cross` walker takes r30 (target r26); hoisted &v[3], &cross[1..3] shift down by one |

## checkPlaneIntersection
dead ends:
- renaming the three loop counters (any i/j/k combination): no change
- loop-1 statement order (sides before dists, split sides, anyNeg first), `dists[i] = dist = ...`, do-while: equal or lower
- `p++` inside the call argument, anyNeg in the for-init: lower or equal
- inner test as break + `if (k == 4)`, condition in the for header, while form: lower (goto kept)
- subtract/cross calls as loops: much lower (target is not unrolled)
- `cross + k`, `% 4`, `u32 k`, `denom != 0.0f`, k declared first/second: equal or lower
- user walker `Vec* c` (any declaration position) or reusing `p` for the inner loop: hoisted addresses then match but the walker lands in r21 (98.95-99.37)
- inner test as a static inline helper returning BOOL: 95.08
- per-iteration temps in the 4-plane test (`Vec* nxt`, `s32 n` index, reusing `p` for either operand, dot result into `dist`): identical
- `v + n` / `cross + n` spellings of the subtract/cross calls: identical
- flattened `if (!denom) continue;` or fully nested side/denom tests: equal or lower
- whole subtract/cross/4-plane block as a static inline taking v and cross as parameters: 95.08 (caller re-tests the result)
- edge loop through `return -1` as a static inline returned directly (`return edgeHit(...)`), table passed or read inside, `cross`/`hit` local or passed, 10 local orders, reversed params: 96.8-97.0; no tail-return hop, but every saved register recolours (face r30 vs r19) and the target's own `addi r0; mr r21` edge setup disappears, so the target's edge loop is not an inline
- removing the one-use `t` (99.43) or `denom` (equal); `anyNeg` as an if-set flag: 96.87
worked:
- loop 1 walks the points with a user pointer `p = pts; ... p++;` (fixes the loop-1 walkers)
- `s32 i;` declared first (fixes anyNeg / i swap)
next: none untried; reopen only with new information.

## Open questions
- frustum.h declares fn_800B806C with generic argument names (arg1..arg7). The body uses bottom, top, left, right, nearZ, farZ and dist (it builds an off-centre perspective matrix); proposals only, header not changed. fn_800B806C (setFrustum-like) and lbl_803CB1FC are still placeholder names.
- checkPlaneIntersection takes `face` as Vec*, but the body indexes it as a four-element array. That matches the target, so it is left as is.
