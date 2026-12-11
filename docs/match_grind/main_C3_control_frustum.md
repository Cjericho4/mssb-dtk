# main/C3/control/frustum  (.text 99.62%, 1/3 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| checkObjectVisibility | pending | 99.49 | first face loop setup: ours builds the table address in r0 then `mr r31,r0`; target `addi r31` directly |
| checkPlaneIntersection | pending | 99.58 | 4-plane test: the `cross` walker takes r30 (target r26); hoisted &v[3], &cross[1..3] shift down by one |

## checkObjectVisibility
dead ends:
- final `if (hitB == 0) return 2; return 0;`, ternaries, if/else into result: all fold to cntlzw/branchless
- both face loops as a static inline helper: ending matches but two face arrays (+0x30 frame) and the first call's result is re-tested
- first loop hand-written, second as the inline helper: still two face arrays
- integer index `lbl_80111688[i][k]` with `i < 6`: counts up (addi/cmpwi), no subic.
- separate `cornersB` pointer for the second loop, at several declaration positions: lower
- first-loop init permutations, for-init comma forms, `(u8*)` / `&[0][0]` / `*lbl` / row-pointer `u8 (*)[4]` spellings, block-scoped pointer: none remove the `mr`
worked:
- one loop counter `j` and one `corners` pointer for both face loops
- second loop's `return 1` as `result = 1; goto end;` with `if (hitB == 0) result = 2; else result = 0; end: return result;` (gives the target's branchy ending)
- first loop init order `j = 6; corners = ...; hit = 0;` then `for (; j != 0; j--)`
- match_sweep: `s32 hit;` first, and its declaration permutation
next: the leftover `mr r31,r0` in the first loop setup; try a match_sweep --perm run seeded from a version with a separate second-loop pointer, or check whether the face copy is a struct copy from an inline Vec getter.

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
worked:
- loop 1 walks the points with a user pointer `p = pts; ... p++;` (fixes the loop-1 walkers)
- `s32 i;` declared first (fixes anyNeg / i swap)
next: the inner-loop strength-reduced `cross` walker is coloured before the hoisted loop-invariant addresses; try a static inline for the whole hit-point/side test only if it can keep one v/cross array set, or an alternative spelling of the dot-product arguments (e.g. a `Vec* next` temp per iteration).

## Open questions
- frustum.h declares fn_800B806C with generic argument names (arg1..arg7). The body uses bottom, top, left, right, nearZ, farZ and dist (it builds an off-centre perspective matrix); proposals only, header not changed. fn_800B806C (setFrustum-like) and lbl_803CB1FC are still placeholder names.
- extabindex is 97.22%: follows from checkObjectVisibility being 4 bytes longer than the target (the extra `mr`); expected to clear when that function matches.
- checkPlaneIntersection takes `face` as Vec*, but the body indexes it as a four-element array. That matches the target, so it is left as is.
