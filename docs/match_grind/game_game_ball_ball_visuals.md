# game/game/ball/ball_visuals  (.text 99.47%, 18/20 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| setupBallTrailEffect | exhausted | 98.48 | register numbering in the vertex loop; dst/counter r30/r28 swap in the copy loop |
| fn_3_67EF0 | exhausted | 97.14 | callee-saved register numbering (target: cur r31, n r30, params r29..r23) |

## setupBallTrailEffect
dead ends:
- `for` loop over the display-list fill: MWCC auto-unrolls it x8/x4 (20.49%). Explicit a/b index counters 24.37%.
- `dl[k]` with `dl += 6` body instead of `*dl++`: 20.4% on the for form.
- `for (i = 0; i < 120; i++)` reverse copy: 95.85%.
- Separate copy-loop counter `n`: 96.15%, 97.63%, 97.72%.
- Header byte via `*dl++ = 1`: 95.64%. Header byte 6 as `dl[6] = i = 1`: 97.04%.
- Counter type u8 / u32 / s16: 90.89% / 97.06% / 95.13%.
- Loop `j = 0..58` with `i = j + 1`: 91.99%. `i++` at body end with `while (i < 60)`: 97.72%.
- Local declaration order sweeps (5 permutations): no gain.
worked:
- `do { ... } while (++i < 60)` instead of `for`: 93.09%.
- Reverse copy as `i = 120; while (i-- != 0)` with `src` and `dst` pointers: 97.72%.
- `start` pointer for `DCStoreRangeNoSync(start, dl - start)`: 96.35%.
- Header byte 0 stored through `lbl_3_bss_11E0[0]`, `i = 1` before the header: 97.06%.
next: none untried. Status exhausted. Remaining diff is volatile register numbering in the vertex loop (target shares `i`'s `li r5,1` with header byte 6) and the dst/counter r30/r28 swap in the copy loop.

## fn_3_67EF0
dead ends:
- Single `Vec ab[2]` instead of a/b: 89.33%.
- Static inline helpers `projectToCommonDepth` (clip block) and `perpXY` (swaps): 96.86% to 96.87%.
- Pointer locals removed: only `pe` 95.25%; all three 95.43%; `pa`/`pb` removed with the array: 96.84%.
- Declaration order and permutations of the pa/pb/pe assignments: no effect.
- Width parameter position sweep: no effect on this function.
worked:
- Pointer locals `pa`/`pb`/`pe` for `&a`/`&b`/`&e`, pointer setup just before the loop: 91.62% (superseded).
- One array `Vec pts[4]` (`pts[2]`/`pts[3]` are a/b): 97.14%. Aliasing makes the target reload `z` after each `x` store.
next: none untried. Status exhausted. Remaining diff is callee-saved register numbering (target: cur r31, n r30, params r29..r23 descending).
