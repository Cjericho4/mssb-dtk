# menus/menus/rep_1028  (.text 98.53%, 81/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_8FD14 | exhausted | 99.69 | loop stride registers r28/r29 swapped, same instructions |
| fn_2_8FE9C | exhausted | 88.56 | flags pointer and magic-double block scheduled differently; anonymous lbl_2_rodata_10A0 |
| fn_2_9007C | exhausted | 88.06 | same residual as fn_2_8FE9C in the first half; tail register allocation |
| fn_2_904A8 | exhausted | 99.86 | stb of 0xFF picks a different preloaded register (r0 for r3) |
| fn_2_90538 | exhausted | 99.91 | same stb register residual as fn_2_904A8 |
| fn_2_90EC4 | exhausted | 99.41 | f0/f1/f2 rotation in the sin-wave block |
| fn_2_91D74 | exhausted | 96.94 | register relabeling across the 9 else-if blocks; logic matches |

## fn_2_8FD14
dead ends:
- Caching the loop bound `lbl_2_bss_340140->unk3078` before the loop (u16 or int): 73.49 / 73.62.
- Dropping the `o` local and writing `&lbl_2_bss_1A8248->objs[i]` inline in each use: 48.26.
- Rewriting the loop as `i = 0; while (...) { ...; i++; }`: tie, no gain.
worked:
- `arr` and `o` declared at function scope, in that order, with the loop bound still re-read each iteration: 98.41 -> 99.69.
next: none. The log records the function as exhausted.

## fn_2_8FE9C
dead ends:
- Inlining the `port`/`rec` locals into each stick read: 85.08.
- Hoisting the `port`/`rec` computation above the `diff.x`/`diff.z` negations: 69.92.
- Storing the stick bytes in `s8` locals before the float conversion: 87.19.
- Inlining `rec` but keeping `port`, on top of the winning multiply: 85.94.
- Field-first multiply (`diff.x * lbl_2_rodata_1090`), with or without a De Morgan guard rewrite: regresses. The first mismatch row moves earlier.
- Guard rewrites, extra parentheses, a nested block, direct `AtBat_ButtonInput1` byte indexing, `+=` form, declaration-order swap: no change.
worked:
- Constant first in the `diff.x`/`diff.z` negation (`lbl_2_rodata_1090 * diff.x`).
next: none. The log records the function as exhausted.

## fn_2_9007C
dead ends:
- Moving `Mtx m; Vec v;` into the `if` block: tie.
worked:
- The constant-first negation from fn_2_8FE9C, applied to the first half.
next: none. The log records the function as exhausted.

## fn_2_904A8
dead ends:
- Caching `Unk1A8248 *base = lbl_2_bss_1A8248;` before the loop: 67.97.
- Running pointer `o++` in place of the indexed `objs[i]`: 66.67.
- Counter as `u32`: tie.
- Spelling `unkAE` and `unkB2` as `-1` instead of `0xFF`: tie.
worked:
- Index, unk7C and unk92 stored from the running counter `i`, not literal 0: 93.75 -> 96.11.
- `UnkObjBC *o` declared at function scope, before `int i`: 96.11 -> 99.86.
next: none. The log records the function as exhausted.

## fn_2_90538
worked:
- Same function-scope `o` declaration as fn_2_904A8: 97.37 -> 99.91.
next: none. The log records the function as exhausted.

## fn_2_90EC4
dead ends:
- Inlining `-(f32) sin(...)` with no named `s`: 99.31.
- `s` at function scope (before or after `val`), or split into a separate declaration and assignment: tie.
- Reordering `unk88 +=` around the `val =` statement, or computing `s` as `f64` with an `(f32)` cast: no gain, one order at 97.0.
worked:
- `DrawingSceneStruct *item = currentDrawingItem;` cached at function top and used for `item->state = 0`: 80.2 -> 93.0.
- `if (unk43BE < 999)` takes the `insertGraphicDrawingFunction` arm; the `else` arm stores `lbl_2_bss_1A824C[...] = 1`: 93.0 -> 97.8.
- Tail guard is `obj->unk4 >= lbl_2_rodata_1080`: 97.8 -> 99.4.
next: none. The log records the function as exhausted.

## fn_2_91D74
dead ends:
- Fresh `obj->index` reload at each block entry, a block-local copy, or a separate chain variable driving the if chain: identical code, no change.
- Reading `obj->index` directly in the `unkC[...]` subscript: no change.
worked:
- `idx = obj->index;` written again right before the shared epilogue, after the if/else-if chain: 62.1 -> 96.9.
next: none. The log records the function as exhausted.

## Open questions
- The unit can flip to Matching only after the TU that defines `lbl_2_rodata_1078`, `lbl_2_rodata_1080` and the other shared float constants is built. These are declared `extern` here.
- `lbl_2_rodata_10A0` (f64 magic-double bias) is named in the target. This TU emits an anonymous pool entry instead. The `extern` declaration that fixed the f32 constants was not tried for this f64.
- `lbl_2_data_30900` holds 6 function pointers followed by debug-menu strings. Its consumer is in the unit after this one, `auto_00_00092394_text.s`. No function is labeled. The file is inferred as a per-object animation state machine with a lighting fade and stick-driven anchor movement.
