# game/game/camera/camera_script  (.text 99.52%, 48/56 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_104B3C | pending | 99.73 | One extra move for the child evaluation pointer |
| fn_3_104B20 | pending | 98.29 | Scalar copy and argument order; no variant beat the current form |
| fn_3_101CC4 | pending | 99.48 | No lead logged |
| fn_3_1000D8 | pending | 99.43 | No lead logged |
| fn_3_FDB30 | pending | 99.71 | No lead logged |
| fn_3_FCF24 | pending | 92.80 | Bias double address folded (target keeps it in r5), so every GPR is one off; branch-2 schedule |
| fn_3_FCEB0 | pending | 94.64 | Needs symbols.txt merge with fn_3_FCF20; then a ctx/count/offset register rotation |
| fn_3_FCE38 | pending | 94.83 | Needs symbols.txt merge with fn_3_FCEAC; then a ctx/count register swap |

## fn_3_104B3C
The retail code starts interpolation scratch at stack offset 0x24C. It writes vectors at +4 and advances by 12 bytes. At .data+0x20FD0 the counts are 7, 7 and 6. The output reaches +0x58 for the first two channel types and +0x4C for the third. The child evaluation starts at stack offset 0x28C. It can reuse the tail beyond +0x40 because the last key field read ends at +0x34.

Keep the scratch union. Separate locals reproduce the address calculations but let the interpolation loop write past a 64-byte buffer. The target passes the child address directly to the initializer and the recursive call. Our code saves the address in r24.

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
- Other inline argument orders: 97.43 or lower; current order kept.
worked:
- Scalar temporaries declared in reverse order, then x, y, z loaded (96.71 -> 97.43).
- Inline scalar copy helper (97.43 -> 98.29).
next: None logged.

## fn_3_FCF24
dead ends:
- Weight statement order inside each branch (all 24 orders per branch): current order is best. The pool order also pins the first use of 3.0, -3.0, -1.0, 4.0, 6.0 in branch 1.
- Local declaration order (all 120 orders of i, j, k, total, ctx): best is ctx first.
- Weight declaration orders other than w1, w0, w2, w3, including one declaration per line: 92.03 to 92.48 (diff).
- t spellings: implicit count conversion, two float locals, t3 = t * t2 (no change or lower); t3 = t * t * t 89.86; CTX->_0038 in t 89.97 (diff).
- Equality check by direct index: no change. ctx->_0128 for the store 87.24, for the read 87.90 (diff).
- Bias double: target `lis r3; addi r5,r3,@l; lfd f1,0(r5)`, ours `lfd f1,@l(r4)`. In a standalone copy no j-loop shape changed it: while loop, swapped condition, f32 count local, compound divide, dead extra conversion, switch on _0044, total++ in the for header, CTX in the store or the outer condition, a 5-component loop (not unrolled), and dropping the else arm, the k loop or the equality check.
- Branch 2 always loads one shared constant through addi (the -1.0f of w0, or 4.0f in some orders); the target loads all of them directly.
worked:
- w0..w3 declared once at the j-loop scope and shared by both branches: 87.89 -> 92.26 (diff). The target gives each weight the same FPR in both branches.
- ctx declared first, then weights declared `w1, w0, w2, w3`: 92.26 -> 92.62 (diff), 92.80 in the report.
next: find the source that keeps the bias address in a register. Then ctx takes r3 and the other GPRs follow the target. Two in-block uses of the bias address give the addi form (straight-line code, unrolled loops), while a plain loop folds it. Look for a matched twin whose loop converts an int with addi and is not unrolled.

## fn_3_FCEB0
fn_3_FCF20 (4-byte blr, no references in any object) is this function's unreachable epilogue. Ours now equals target fn_3_FCEB0 + fn_3_FCF20 apart from registers. Fix in symbols.txt: fn_3_FCEB0 size 0x74, delete fn_3_FCF20 and its stub (docs/matching/control-flow.md, "Return-only loop one blr too long").
dead ends:
- Explicit count local: 94.64 -> 88.21.
- Count cached for both comparisons: 91.07 -> 84.46.
- Context as an inline parameter: 90.71 (old and new return form).
- No ctx local (CTX direct): 70.71. The 0.0 load also folds without the ctx local.
- i declared before ctx, or declared and assigned separately: no change. i assigned after the t test: 62.14.
- if/else tail, nested else, return through a variable: no change. for with break 46.43, for with empty body 62.14, `if (t >= 0.0)` guard 73.18.
- Swapped loop compare: 94.11. `0.0f` literal: 92.14 and breaks the pool.
- Accessor inlines for the sample distance or sample pointer: no change.
worked:
- `if (i >= count) return -1; return i;` instead of `if (i < count) return i; return -1;`: 91.07 -> 94.64. It gives the target's dead blr before the moved preheader.
next: apply the symbols.txt merge, then work on registers. Target has ctx r5 (same register as its lis), offset r6, count r7. Ours has r7, r5, r6.

## fn_3_FCE38
fn_3_FCEAC (4-byte blr, no references) is this function's epilogue. Ours equals target fn_3_FCE38 + fn_3_FCEAC apart from registers. Fix in symbols.txt: fn_3_FCE38 size 0x78, delete fn_3_FCEAC and its stub.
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
next: apply the symbols.txt merge, then work on registers. Target has ctx r5 and count r7, and both loops share the offset in r6. Ours has ctx r7 and count r5, and loop 2's offset is in r5.

## Open questions
- Check camera tracking in a replay with cloned Bowser or Petey. The table at game.rel .data+0x3B4C holds 54 part IDs. Character 9 uses part 78. Character 38 uses part 52. The other 52 slots use part 9. Slots 0 through 8 use the fielder ID at +0x17A. Slots 9 through 12 use the runner ID at +0xE2. If the model has no bone for the selected part, the camera retries with part 4.
