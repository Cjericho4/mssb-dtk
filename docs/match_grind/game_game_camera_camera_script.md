# game/game/camera/camera_script  (.text 99.61%, 48/54 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_104B20 | pending | 98.29 | Scalar copy and argument order; no variant beat the current form |
| fn_3_101CC4 | pending | 99.48 | Inlined filter and rotation registers |
| fn_3_1000D8 | pending | 99.43 | Inlined filter and rotation registers |
| fn_3_FDB30 | pending | 99.71 | Initialisation and captain lookup registers |
| fn_3_FCF24 | pending | 94.80 | ctx and the unkStructPtr address swap r3/r4; branch 2 loads -1.0f through addi and swaps the w1/w2 FPRs |
| fn_3_FCE38 | pending | 98.33 | ctx/count register swap; second loop does not reuse the offset register |

## fn_3_101CC4
dead ends:
- Splitting yaw and pitch into scalars, folding the trigonometry or offsets, and expanding position and view filters did not improve the pair.
- The pitch sine declared before the cosines: under 0.01 higher. Not in the source.
next: Compare the filter distance lifetime across the inlined calls. The target keeps it in f28.

## fn_3_1000D8
dead ends:
- Splitting yaw and pitch into scalars, folding the trigonometry or offsets, and expanding position and view filters did not improve the pair.
- The pitch sine declared before the cosines: under 0.01 higher. Not in the source.
next: Compare the filter distance lifetime across the inlined calls. The target keeps it in f28.

## fn_3_FDB30
dead ends:
- Reordering the captain helper locals and caching the captain slot or actor pointer did not fix the loop counters.
- The interpreter's index and result shared across both captain lookups, and the index local used for the case 47 remainder and the case 72 roster slot: 99.79. Not in the source (a 0.08 gain). The lines below were measured on that form.
- CAM_FIND_CAPTAIN initialisation: chained either way (95.80, 99.40), slot copied from result, result copied from slot (99.65), both in the `for` initialiser in either order, both before the loop in either order: none give the target's `li` for the result followed by a copy into the slot.
- Case 73 with the slot and result in other function locals: (idx, found) 99.62, (i, idx) 99.60, (found, i) 99.76, (idx, i) 99.60, (found, idx) 99.62. Cases 88 and 89 already give `li` and `mr` from the same macro and the same locals, so the variable is not the lever here.
next: In case 73 the target puts the result's `li r0, 0` before the team number's `slwi` (the team number then takes r3) and copies r0 into the slot counter; ours loads the slot's zero first and the result's last. What differs from cases 88 and 89 is the consumer: a halfword store after two zero byte stores, not a call argument. (Older note:) In case 73 the target loads zero for the result and copies that register into the slot counter. Ours loads zero twice, slot first. minigames_pickOpponentsAndLoadStats in minigame_framework has the same symptom.

## fn_3_104B20
dead ends:
- Vector assignment instead of scalar temporaries: 96.71 -> 48.57.
- Direct component copy: 41.43.
- Explicit reverse load order: 97.43 -> 96.14.
- Named vector temporary copied component by component: 96.71.
- Scalar declaration orders other than reverse (x,y,z and the other orders tried): 96.71 or 97.43 at best.
- Double scalar locals: 96.71. Double scalar inline parameters: no change.
- Vector-returning getter inlined: 0.0.
- Quaternion-size scalar aggregate: 96.71.
- Helper parameters declared and passed as (z, y, x) with stores in x, y, z order: 97.43 (loads y, z, x). The same with stores in z, y, x order: same as now. (x, y, z) parameters with stores reversed: 97.29. Locals declared z, y, x and assigned x, y, z: 97.43. A two-level helper with locals, or a statement macro with its own temporaries: 96.71. In every form the value stored first is loaded last, into f0; the target loads x first into f2 and stores it first.
- Other inline argument orders: 97.43 or lower; current order kept.
worked:
- Scalar temporaries declared in reverse order, then x, y, z loaded (96.71 -> 97.43).
- Inline scalar copy helper (97.43 -> 98.29).
next: None logged.

## fn_3_FCF24
dead ends:
- Weight statement order inside each branch (all 24 orders per branch, before and after the getter): current order is best. The pool order also pins the first use of 3.0, -3.0, -1.0, 4.0, 6.0 in branch 1.
- Local declaration order (all 120 orders of ctx, j, i, k, total; again with the getter): no gain.
- Weight declaration orders other than w1, w0, w2, w3 (all 24, again with the getter); weights declared again inside branch 2 (all 24 orders): 93.84 at best.
- t spellings: implicit count conversion, two float locals, t3 = t * t2 (no change or lower); t3 = t * t * t 89.86; CTX->_0038 in t 89.97; f32 count local (no change); an inline ratio helper (int, f32 or ctx parameters) 89.6 to 91.2 and keeps the folded bias load.
- Equality check by direct index: no change. ctx->_0128 for the store 87.24, for the read 87.90 (diff).
- With the getter: each single ctx-> to CTX-> or CTX-> to ctx-> swap (best 94.59); camCtx() in every CTX use, in the k loop, or for either _0128 access (no change); getter shapes (via `&unkStructPtr`, a local, a parameter): no change; a getter that returns `&unkStructPtr` or `&CTX` drops the addi bias form again (92.62); an explicit `lbl_3_common_bss_DE94_s* s = &unkStructPtr` local 91.87 (93.79 with the getter); ctx assigned after the declarations: no change.
- k-loop body as an inline point-copy helper (ctx and index): no change; helper on CamPoint/CamScriptKey pointers 67.56; `int n = i + k` 94.57.
- Whole body as a static inline taking ctx: not inlined (2.63).
- Branch 2 respellings: `(2.0f * t2 + -1.0f * t3) - t` 92.97, `t + (4.0f * t2 + -3.0f * t3)` 95.63 but evaluates w2 in another order (rounding differs), not kept; other operand orders no change.
- tools/match_sweep.py with the getter in place: no improvement (logged in the sweep file).
worked:
- w0..w3 declared once at the j-loop scope and shared by both branches: 87.89 -> 92.26 (diff). The target gives each weight the same FPR in both branches.
- ctx declared first, then weights declared `w1, w0, w2, w3`: 92.26 -> 92.62 (diff).
- `ctx = camCtx()`, a static inline getter returning CTX: the bias double is now loaded through `addi r5; lfd 0(r5)` as in the target, and ctx and the bias lis share a register (92.62 -> 94.62 diff).
next: ctx is r4 and the cached `&unkStructPtr` r3; the target has them the other way round (every later GPR follows). Look for what colours ctx before the address: a second getter use the target CSEs (e.g. CTX reloads written through another helper), or a statement before the i loop that uses ctx. Branch 2 then still loads -1.0f through addi (its lis register is reused before the load) and swaps the w1/w2 FPRs; recheck it once the GPRs match.


## fn_3_FCE38
fn_3_FCEAC (a 4-byte unreachable blr) was absorbed: fn_3_FCE38 is now size 0x78 in symbols.txt (94.83 -> 98.33).
worked:
- Explicit count local (94.14 -> 94.48).
- Body in a static inline helper that takes CTX, as fn_3_FD408 does with camSampleAt: 94.48 -> 94.83. Loop 1's offset register now matches.
dead ends:
- Count declared before the context: 94.48 -> 94.14.
- Distinct array index local: 94.48 -> 79.34. Copy of idx inside the helper: no change.
- Context as an inline parameter without the count local: 94.14.
- No ctx local (CTX direct): no change. No ctx and no count: 94.14.
- for loops with empty bodies: no change. Loops with break: 0.0. `v >= t` or `v < t` compares: 93.97. `idx >= 1`: 94.28.
- Helper variants: parameter orders, count as a parameter, ctx local in the wrapper (all no change). No count local 94.14. Separate forward and back helpers 89.31.
- Written out in the function with a context local, a count local, both in either order, or neither: 97.67 to 98.00. Helper with the count assigned after its declaration, an s32 count, the context first or last in the parameters, the context read inside the helper, the count as a parameter, a result local in the wrapper: same code. A u32 count: 97.67.
next: apply the symbols.txt merge, then work on registers. Target has ctx r5 and count r7, and both loops share the offset in r6. Ours has ctx r7 and count r5, and loop 2's offset is in r5.

## Open questions
- Check camera tracking in a replay with cloned Bowser or Petey. The table at game.rel .data+0x3B4C holds 54 part IDs. Character 9 uses part 78. Character 38 uses part 52. The other 52 slots use part 9. Slots 0 through 8 use the fielder ID at +0x17A. Slots 9 through 12 use the runner ID at +0xE2. If the model has no bone for the selected part, the camera retries with part 4.
