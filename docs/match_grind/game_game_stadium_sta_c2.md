# game/game/stadium/sta_c2  (.text 98.03%, 73/88 functions matched)
| function | status | pct | what is left |
|---|---|---|---|
| loadWarioPalace | exhausted | 92.46 | 17 instrs long; target spills ~9 values (frame 0x1d0 vs 0x1c0) |
| fn_3_D6514 | exhausted | 99.77 | objectCount in r4 vs r3 in the size product |
| processPalaceObjectCollisions | exhausted | 98.91 | view register r24 vs r29 |
| fn_3_D511C | exhausted | 99.41 | second inlined fn_3_D501C copy: link and index regs swapped |
| fn_3_D4780 | exhausted | 93.54 | 8 B long; 7.0f/7.125f pool order swapped (only .rodata diff) |
| chomp_attack | exhausted | 99.05 | table stack slots swapped, reg relabels, 4 B short |
| chainChomp_colveSpringForces | exhausted | 98.91 | callee-saved rotation (links r31, walk r30, count r29) |
| palaceNadoLogic | exhausted | 99.32 | obj/ctrlBlock callee-saved numbering |
| fn_3_CFD58 | exhausted | 99.19 | hoisted loop constant registers |
| fn_3_CF278 | exhausted | 97.62 | ang coalescing (f30/f31), early -pos->y |
| fn_3_CD968 | exhausted | 94.16 | params w/h in f31/f29 (target f29/f31) |
| palaceMinigameObjectLoading | exhausted | 95.22 | one more callee-saved GPR (stmw r15 vs r16) |
| maybeChainChompSprintCTRLRelated | exhausted | 98.76 | walking pointer copy per iteration (mr r29,r25), 4 B |
| fn_3_CBC18 | exhausted | 99.33 | inlined CC1D4 strided offset in r30 vs lowest |
| fn_3_CB8A8 | exhausted | 99.44 | inlined CC1D4 strided offset in r30 vs lowest |

## loadWarioPalace
dead ends:
- `-0.017453292f * x`: removes an fneg, adds a pool constant (.rodata 99.82 -> 99.64).
- Tail-loop guard `if (count > idx)`: +0.36 but +12 B.
- Stack map: target spills ~9 values across the anim-index block and link loop; ours keeps them in registers. No lever found.
worked:
- `lbl_3_bss_A8D0` split into static `lbl_3_bss_ABD0[8]`, `lbl_3_bss_A9D0[8]`, `lbl_3_bss_A8D0[4]` (in that order), so the section base is pooled: 89.97 -> 91.09.
- .data split 0x182C0-0x188E4 with real initialisers: 83.04 -> 88.89.
- Each terminator flag (`done`) is a separate u8.
next: target spills propCount and tornadoCfg to the stack (0x108/0x10c). Find the source shape that keeps them live across calls.

## fn_3_D6514
dead ends:
- Twelve term orders, sizeof forms, count local, size types, last-two-terms swap (98.56): no gain.
worked:
- Plain call to fn_3_D62F0 (inlined): 95.66 -> 98.39.
next: none logged beyond the objectCount register swap.

## processPalaceObjectCollisions
dead ends:
- `for (i = objectCount - 1 ...)` with obj from i: 98.34 (1404 B). obj declared first: 98.18.
- obj computed from objectCount: `mr r6,r4` appears but the view register flips: 97.80.
worked:
- Loop 1 `obj = &objects[objectCount - 1]; i = objectCount - 1; count = 0; p = order;` with obj declared before count: 98.45 -> 98.88.
- Comparators need a cast `(s32(*)(const f32*, const f32*))`.
next: view register is r29 in the target, r24 in ours. No lead logged.

## fn_3_D511C
dead ends:
- `u8* base = &lbl_3_bss_A018` with offsets: 45.43 (712 B).
- Pointer locals `p` and `links`: +0.8 here but loaders -1.07 and -0.38.
- `StadiumLink[20]` retype alone, or direct call args without the split: 70.42.
worked:
- bss split of the StadiumLink arrays (see loadWarioPalace): 84.51 -> 99.41.
next: second inlined fn_3_D501C copy has link and index registers swapped. No lead logged.

## fn_3_D4780
dead ends:
- `amp` before loop 1: size exact, rodata worse. `amp` inside loop 2: no change.
- `0.5f * mag`, `t = (f32)i / 7.0f` local: no change. Fused fnmsubs forms: failed.
worked:
- `near = lbl_3_rodata_24E8[0]; memcpy(...)` and the `end = 1.0f` local are load-bearing. Keep both.
- `-=` compound assignment keeps fused fnmsubs and RHS-first order: 82.53 -> 84.23.
- Hand-unrolled link init replaced by `for (i = 0; i < 8; i++)`: 84 -> 92.
- `amp = -0.5f * mag + 7.125f;`: 92.09 -> 92.40.
next: 0.5f address is CSE'd with addi (target folds `lfs 26A0@l(rX)`). Pool order of 7.0f and 7.125f is swapped.

## chomp_attack
dead ends:
- Scan pasted at function scope: 88.10. Nested-block paste: 96.06.
- Pasting the fn_3_D2220 body: catastrophic (pool shift). Unused Vec locals: worse.
worked:
- Call form, with fn_3_D255C and fn_3_D24E8 retyped to PalaceChompObj*: 96.60.
- `prevVy > 0.0f && obj->velo.y <= 0.0f` with `f32 prevVy` (a BOOL local emits mfcr).
- `if (fn_3_D249C((StadiumObject*)obj))` instead of the pasted chain-stretch check: 98.64 -> 98.68.
next: table stack slots (sel right/left at 0x20/0x2c). The extsh before processFielderKnockout (4 B) shares its gap with fn_3_D24E8 and needs a shared prototype change.

## chainChomp_colveSpringForces
dead ends:
- `==` / `!=` operand flips, decl swaps, `for (i = count - 1 ...)`: failed.
- fcmpu operand order: target has mag first, ours emits the constant first.
worked:
- Loop 3 `i++, links++` (walks the links parameter).
- `spring` declared after `amount`: 98.91.
next: callee-saved rotation (target links r31, walk r30, count r29). No lead logged.

## palaceNadoLogic
dead ends:
- Decl moves and `stadiumID` scope, type and order: no change.
worked:
- Callback `void f(StadiumObject* o) { PalaceNadoObj* obj = (PalaceNadoObj*)o; }`: 97.21 -> 99.32.
- `-(rng(2) * 2) + 1`, `spread = 360.0 + spread`, int stadiumID: 95.38 -> 96.16.
next: sound block gives stadiumID r31 in the target. Only an invented helper would match it, so untried.

## fn_3_CFD58
dead ends:
- `(...) * 0.017453292f`; 360.0 expression variants: failed.
worked:
- `p->sizeA = p->sizeB = ...`: 99.03 -> 99.19.
next: hoisted constants (target 360.0 f23, bias f24, 5.0 f25, pi/180 f26; ours loads pi/180 first). No lead logged.

## fn_3_CF278
dead ends:
- pos.x / pos.y order, shared ang, negY local, 720-permutation sweep: failed.
next: branch-local `ang` coalescing (f30/f31) and early `-pos->y`. No lead logged.

## fn_3_CD968
dead ends:
- Decl sweeps (182 variants), statement orders, half-local forms, z-test and corner store orders: no gain.
- `(Vec*, h, w)` parameter rename: 94.24, but semantically wrong; rejected.
next: w and h land in f31/f29. No lead logged.

## palaceMinigameObjectLoading
dead ends:
- Tail loop wrapped in `if (idx < objectCount)`: 87.23 with +12 B. `u16 idx`: 85.35.
worked:
- `u8 done` flag instead of BOOL (clrlwi.).
- `shadowBit = 0; if (hasShadow && triangles) shadowBit = 1; o->_90b1 = shadowBit;` (a ternary gave neg/or/srwi).
- .bss split (see loadWarioPalace): 90.53 -> 94.16.
next: target keeps one more callee-saved GPR (stmw r15 vs r16) and does not fold `idx = 1`. No lead logged.

## maybeChainChompSprintCTRLRelated
dead ends:
- Index scan instead of walking pointer; `if (i < count)` after the loop: failed.
- `found = obj` local (copy-propagated); `cur = obj++` (98.39); `cur = obj` at loop top: no change.
worked:
- Inlined CC1D4 fixes: `0.017453292f * -ang` with `ang` un-negated (98.23 -> 98.31); `obj++, first++` (98.31 -> 98.39).
next: copy the walking pointer into a local used as the inlined mPalaceObjHandling object (target `mr r29,r25`, 4 B).

## fn_3_CBC18
dead ends:
- CC1D4 decl swap: no change. CC1D4 walking-pointer form: catastrophic.
worked:
- Inlined CC1D4 fixes: `0.017453292f * -ang` with `ang` un-negated (99.13 -> 99.23); `obj++, first++` (99.23 -> 99.28).
next: target has the strided offset in r30, right after the counter. No lead logged.

## fn_3_CB8A8
dead ends:
- `0.017453292f * -shortAngleToRad(...)` without the temp: 97.45. Compound `ang *= 0.017453292f`: worse.
worked:
- `0.017453292f * -ang` with `ang` un-negated (99.01 -> 99.17); `obj++, first++` (99.17 -> 99.34).
- Switch case 3 written before case 1 (block layout).
next: strided offset in r30 in the target (same as fn_3_CBC18). No lead logged.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- lbl_3_bss_A820[3..5] (chomp-hit ball location) and lbl_3_bss_A898[1] (chain-chomp-knocked-ball flag) are unnamed.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
