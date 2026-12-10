# main/C3/control/frustum  (.text 98.19%, 0/3 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| checkObjectVisibility | pending | 97.54 | corner-table setup before the second inner loop: target emits `li j=6`, `addi corners`, `li hit=0`; ours has an extra `mr r31,r0`; loop registers r27..r30 |
| fn_800B806C | pending | 97.94 | FPR allocation in the projection-matrix and corner-table block; the 1.0f/dist reciprocal and invDist multiplies are the likely source |
| checkPlaneIntersection | pending | 99.10 | loop-variable permutation in the outer edge loop and the 4-plane cross test |

## checkObjectVisibility
next: remove the `corners` temporary by reordering `hit = 0`, `corners = ...` and the for-init. Then recheck the face-building loops for register alignment. Not tested yet.

## fn_800B806C
next: write b, t, l and r inline at their use sites, since the reciprocal and invDist multiplies are the likeliest cause of the FPR swap.

## checkPlaneIntersection
next: the logic is clean. Work on the loop-variable register permutation in the outer edge loop and the 4-plane cross test.

## Open questions
- frustum.h declares fn_800B806C with generic argument names (arg1..arg7). The draft body uses bottom, top, left, right, nearZ, farZ and dist. These are proposals only, not applied.
- checkPlaneIntersection takes `face` as Vec*, but the body indexes it as a four-element array. That matches the target, so it is left as is.
