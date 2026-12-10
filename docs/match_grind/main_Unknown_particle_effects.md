# main/Unknown/particle_effects checkpoint

Status: Opus pass finished (check-in 59, 2026-12-09). No pending functions: 41 of 69 functions read 100% in the report, and the other 28 are marked exhausted with logged hypotheses. Unit 98.82% fuzzy; sections: .text 98.60%, .rodata 84.19%, .sdata2 43.90%, extab 42.24%, extabindex 0%, .data/.bss/.sdata/.sbss 0%.

Left before the unit can flip to Object(Matching):
- Data in C: the unit's own .data/.bss/.sdata/.sbss objects (lbl_803CBC70..lbl_803CBC84 and the tables) are not defined in particle_effects.c yet, and the float constants in .sdata2/.rodata are still compiler pool entries (`@NNN`) rather than the target's named symbols. Every remaining "pool labels only" function depends on this.
- Reverse address order: DONE 2026-12-09. Definitions are now highest address first, with static inline helpers, data and a forward-declaration block for all 69 functions above them; each function that sat in a `#pragma dont_inline` range now carries its own on/reset pair. No function score changed; .sdata2 43.9 -> 93.15, .rodata 84.19 -> 85.33, extab 42.24 -> 99.57, extabindex 0 -> 97.7. New functions must be inserted at their address position (descending).
- GX enum naming pass: most draw functions still pass raw GX numbers (GXSetTevOrder(0, 0, 1, 4), GXBegin(0x80, 0, 4), GXSetBlendMode(1, 4, 5, 0), ...). Only minigamesGXStuff, fn_80033CC8 and fn_80033B58 use the GXEnum.h names. This is codegen-neutral and should be done in one sweep.

Source: src/Unknown/particle_effects.c (header include/Unknown/particle_effects.h). Pass: redraft from target asm, two functions per check-in, lowest score first.

Baseline (HEAD 63c70c9): unit 41.02% fuzzy; .text 40.56%, .rodata 0, .data 0, .bss 0, .sdata 0, .sbss 0, .sdata2 26.7%, extab 46.3%, extabindex 0.
After check-in 14: unit 85.89% fuzzy (check-ins 1-14: 46.39%, 52.16%, 57.27%, 63.34%, 66.77%, 69.92%, 73.08%, 76.09%, 78.02%, 80.58%, 82.62%, 83.63%, 85.07%, 85.89%); .text 85.58%, extab 29.96% (baseline 46.3%; re-check after the file reorder), extabindex 0.
After check-in 59: unit 98.82% fuzzy (report); 41 of 69 at 100%. fn_8002B7F8 100% (exact); fn_80027968 marked exhausted. Opus pass finished.
After check-in 58: unit 98.81% fuzzy (report); 40 of 69 matched. fn_8002A1CC 100% (pool labels only); fn_8002AC68 99.81%; fn_8002C56C and fn_8002AC68 marked exhausted.
After check-in 57: unit 98.81% fuzzy (report); 39 of 69 matched. fn_80028628 100% (pool labels only); fn_80027968 94.5%; fn_80028F48 and spawnDaisyStarEffect marked exhausted.
After check-in 56: unit 98.77% fuzzy (report); 38 of 69 functions marked matched (the report already counted the six rows closed here at 100). fn_8003403C (the corner-quad builder) is now called, and deferred-inlined, by fn_8002A85C, fn_8002E828 and fn_8002E3DC; fn_8002A85C also uses drawQuadVerts. fn_8002A85C 99.61, fn_8002E828 99.48, fn_8002E3DC 99.46.
After check-in 55: unit 98.75% fuzzy (report). maybeTexOrSpriteRelated 98.18% (sort temp declared at function scope); fn_8002E828, fn_80031034 and maybeTexOrSpriteRelated marked exhausted.
After check-in 54: unit 98.75% fuzzy (report); 38 of 69 functions at 100%. fn_8002F5F4 100% (pool labels only); fn_8002ECA0 and fn_8002E3DC marked exhausted.
After check-in 53: unit 98.75% fuzzy (report). New static inline drawQuadVerts(node, quad) for the GX_QUADS vertex loop, used in fn_8002F9FC, fn_8002E3DC, fn_8002E828, fn_80031034 and fn_800328E0 (all gain); fn_8002D82C stack order fixed. fn_8002F9FC, fn_80026998 and fn_8002D82C marked exhausted; fn_8002E3DC and fn_8002E828 reopened (pending) because the helper moved them.
After check-in 52: unit 98.72% fuzzy (report); 37 of 69 functions at 100%. fn_80030720, fn_8002FDB8, fn_80032284 and fn_800330CC 100% in the report (objdiff shows only pool-label relocations, `lbl_*` vs `@NNN`); fn_800317C4 and fn_8002E3DC marked exhausted.
After check-in 51: unit 98.70% (unchanged; no source change). fn_80030D88, fn_80029CC8 and fn_8002E828 marked exhausted.
After check-in 50: unit 98.70% fuzzy; .text 98.70%. fn_80033CC8 100% (matched, readability done), spawnDaisyStarEffect 99.1%; fn_80030470 marked exhausted.
After check-in 49: unit 98.67% (unchanged; no source change). fn_8002B014, allocParticleEffect and fn_800332B8 marked exhausted.
After check-in 48: unit 98.67% fuzzy; .text 98.67%. minigamesGXStuff 100% and fn_80032038 100% (matched, readability done), fn_8002C56C 99.98%.
After check-in 47: unit 98.57% fuzzy; .text 98.57%. fn_8002AC68 99.6%, fn_8002A85C 98.8%, fn_80031034 98.2% (all three now at target size).
After check-in 46: unit 98.52% fuzzy; .text 98.52%. fn_80028F48 99.0%, fn_8002B7F8 99.6%, fn_8002B400 98.8%; fn_800335BC 100% (helper rewrite), fn_8002C56C 98.2% (inlines it).
After check-in 45: unit 98.42% fuzzy; .text 98.18%. fn_80027300 100% (objdiff 99.84%: sdata2 pool names only), fn_8002A1CC 99.9%, spawnPeachStarEffect 98.9%.
After check-in 44: unit 98.25% fuzzy; .text 98.02%. maybeTexOrSpriteRelated 98.2%, fn_800332B8 98.4%; fn_80031F34 and fn_8003414C marked exhausted (unchanged at 96.9% / 97.0%).
After check-in 43: unit 98.21% fuzzy; .text 97.97%. fn_80033620 100%, fn_80029CC8 98.8%, fn_80031034 97.9%.
After check-in 42: unit 98.11% fuzzy; .text 97.87%, extab 42.2% (section only). fn_80028628 99.5%, fn_8002E828 99.0%, fn_80030D88 98.8%.
After check-in 41: unit 97.92% fuzzy; .text 97.68%, .sdata2 43.9% (was 44.6; the pi pool entry is now a compiler literal). minigamesSetSomePointers 100% and minigamesSetSomePointers2 100% in the report (objdiff 99.95%: pool names only), fn_8003414C 97.0%.
Renamed (user-approved, after check-in 41): fn_80033964 -> freeParticleEffect (callers in sta_c2.c/sta_c5.c pair it with allocParticleEffect); fn_80033928 -> particleGroupTypeExists (body: does any active group have this type). Older log entries now use the new names.
After check-in 40: unit 97.81% fuzzy; .text 97.55%. fn_80032064 100% in the report (objdiff 99.93%: only sdata2 pool names), fn_8002B014 98.2%.
After check-in 39: unit 97.72% fuzzy; .text 97.46%. particleGroupTypeExists 100%, fn_80028F48 97.6%.
After check-in 38: unit 97.65% fuzzy; .text 97.39%. fn_80026E58 100% in the report (objdiff: only the identity-matrix rodata name differs); fn_80027968 unchanged.
After check-in 37: unit 97.54% fuzzy; .text 97.28%. maybeTexOrSpriteRelated 96.9%, spawnDaisyStarEffect 98.7%.
Table synced to the report (rep_pe36v) at the start of check-in 37: "now %" is the report fuzzy value, "our size" is from objdiff. fn_8002BC84, fn_8002F258, fn_8003403C, fn_80033B58 and setParticleXform read 100% in the report but still differ in objdiff by relocation names only; left pending.
After check-in 36: unit 97.25% fuzzy; .text 97.00%. fn_8002E3DC 99.1%; fn_800328E0 unchanged at 92.3%.
After check-in 35: unit 97.12% fuzzy; .text 96.87%. fn_8002F1AC 100%, fn_8002A85C 97.9%.
After check-in 34: unit 96.98% fuzzy; .text 96.72%. fn_80031F34 96.9%, fn_80029CC8 96.8% (behaviour fix: the projection depth is p.z, not an uninitialised local), fn_8002B014 95.5% (inlines fn_80031F34 twice).
After check-in 33: unit 96.76% fuzzy; .text 96.51%. fn_800297F0 100% in the report (objdiff 99.81%: only sdata2 pool names), fn_8002852C 100%.
After check-in 32: unit 96.47% fuzzy; .text 96.21%. setPeachStarEffectTarget 100%, fn_800328E0 92.3% (objdiff 91.35%).
After check-in 31: unit 96.33% fuzzy; .text 96.07%. freeParticleEffect 100%; fn_80027918 and fn_800324EC marked exhausted (unresolved).
After check-in 30: unit 96.30% fuzzy; .text 96.04%. minigamesGXStuff 98.0%, fn_8002ECA0 99.6% (report 99.86), fn_800324EC unchanged at 85.6%.
After check-in 29: unit 96.07% fuzzy; .text 95.82%, extab 36.85% (was 50.22; section only, moves with saved-register sets), .sdata2 44.6% (was 47.4). fn_8003403C 100% in the report (objdiff 99.8%: pool names only), fn_8002F9FC 99.4%; sdata2 extern constants replaced by literals in eleven functions.
After check-in 27: unit 95.37% fuzzy; .text 95.11%. Texture-index lookup lead resolved where the target uses lhz 0x20; fn_80033B58 100% in the report (objdiff 99.95%: only the `tfd` pool name).
After check-in 26: unit 95.31% fuzzy; .text 95.04%, extab 50.43%, extabindex 29.1% (was 30.9; section only, moves with function sizes). linkNewGroup register copy lead resolved for the stand-alone spawners.
After check-in 25: unit 94.66% fuzzy; .text 94.40%, extab 50.43%, extabindex 0. fn_800339F0 100%, fn_8002E828 94.7%.
After check-in 24: unit 94.38% fuzzy; .text 94.09%, extab 33.62%, extabindex 0. setDaisyStarEffectTarget 100%, fn_8002E3DC 89.2%.
After check-in 23: unit 94.12% fuzzy; .text 93.82%, extab 39.66%, extabindex 0. fn_8002AC68 95.6%, allocParticleEffect 98.2%.
After check-in 22: unit 93.60% fuzzy; .text 93.30%, extab 39.66%, extabindex 0. fn_80032284 93.1%, fn_800330CC 94.3%.
After check-in 21: unit 93.16% fuzzy; .text 92.86%, extab 39.66%, extabindex 0. fn_80033620 96.7%, fn_80028F48 94.6%.
After check-in 20: unit 92.26% fuzzy; .text 91.96%, extab 33.62%, extabindex 0. fn_80030470 98.7%, fn_80032064 91.7%.
After check-in 19: unit 91.66% fuzzy; .text 91.35%, extab 33.62%, extabindex 0. fn_8002ECA0 97.4%, fn_8002B400 95.5%.
After check-in 18: unit 90.07% fuzzy; .text 89.78%, extab 29.96%, extabindex 0. fn_80031CA4 100%, fn_80030D88 96.3%.
After check-in 17: unit 89.29% fuzzy; .text 89.00%, extab 29.96%, extabindex 0. fn_80027674 100%, fn_8003414C 93.8%.
After check-in 16: unit 88.74% fuzzy; .text 88.44%, extab 29.96%, extabindex 0. pitchingMachinePitching 100%, fn_8003403C unchanged at 60.3%.
After check-in 15: unit 88.60% fuzzy; .text 88.60%, .rodata 84.19%, .sdata2 46.9%, extab 29.96%, extabindex 0. (Check-in 15 rows in the table use the report's fuzzy values.)

Scores are objdiff symbol match_percent from the unit diff (report fuzzy values differ slightly). Sizes: target / ours.

| function | status | baseline % | now % | target size | our size |
|---|---|---|---|---|---|
| fn_8002FDB8 | matched | 10.7% | 100% | 1720 | 1720 |
| fn_80028628 | matched | 14.5% | 100% | 2336 | 2336 |
| spawnDaisyStarEffect | exhausted | 15.1% | 99.2% | 2528 | 2528 |
| fn_80031034 | exhausted | 16.8% | 98.3% | 1936 | 1936 |
| fn_80027968 | exhausted | 22.0% | 94.5% | 3012 | 3052 |
| fn_8002C56C | exhausted | 22.3% | 99.98% | 2148 | 2148 |
| fn_8002F5F4 | matched | 21.0% | 100% | 1032 | 1032 |
| fn_8002BC84 | matched | 23.9% | 100% | 1612 | 1612 |
| fn_800328E0 | exhausted | 24.3% | 92.4% | 2028 | 2036 |
| fn_80026E58 | matched | 25.2% | 100% | 1192 | 1192 |
| maybeTexOrSpriteRelated | exhausted | 28.6% | 98.2% | 1436 | 1432 |
| spawnPeachStarEffect | exhausted | 28.8% | 98.9% | 1784 | 1784 |
| fn_8002B014 | exhausted | 29.6% | 98.2% | 1004 | 1004 |
| fn_8002A1CC | matched | 29.8% | 100% | 1680 | 1680 |
| fn_80027300 | matched | 34.5% | 100% | 884 | 884 |
| fn_8002D82C | exhausted | 34.9% | 99.7% | 1084 | 1084 |
| fn_800297F0 | matched | 39.6% | 100% | 1240 | 1240 |
| fn_80030720 | matched | 40.5% | 100% | 1640 | 1640 |
| fn_8002F258 | matched | 37.0% | 100% | 924 | 924 |
| fn_80029CC8 | exhausted | 42.9% | 98.8% | 1284 | 1284 |
| fn_8002A85C | exhausted | 48.4% | 99.6% | 1036 | 1036 |
| fn_800332B8 | exhausted | 49.1% | 98.4% | 772 | 772 |
| fn_8002ECA0 | exhausted | 49.4% | 99.8% | 1292 | 1292 |
| fn_8002B7F8 | matched | 48.8% | 100% | 1164 | 1164 |
| fn_800324EC | exhausted | 51.9% | 87.1% | 1012 | 960 |
| fn_80033794 | matched | 56.8% | 100% | 56 | 56 |
| fn_80033CC8 | matched | 57.2% | 100% | 668 | 668 |
| pitchingMachinePitching | matched | 54.2% | 100% | 204 | 204 |
| fn_8002E3DC | exhausted | 59.0% | 99.5% | 1100 | 1100 |
| fn_8003403C | matched | 60.3% | 100% | 184 | 184 |
| fn_8003414C | exhausted | 60.8% | 97.0% | 212 | 212 |
| fn_80027674 | matched | 60.8% | 100% | 676 | 676 |
| fn_80031CA4 | matched | 61.7% | 100% | 656 | 656 |
| fn_8002E828 | exhausted | 62.4% | 99.5% | 1144 | 1144 |
| fn_8002F9FC | exhausted | 62.8% | 99.8% | 956 | 956 |
| fn_8002B400 | exhausted | 63.5% | 98.8% | 1016 | 1020 |
| fn_80030D88 | exhausted | 62.4% | 98.8% | 684 | 684 |
| fn_8002AC68 | exhausted | 65.2% | 99.8% | 940 | 940 |
| fn_80030470 | exhausted | 62.7% | 98.6% | 688 | 688 |
| fn_80028F48 | exhausted | 66.1% | 99.0% | 1556 | 1556 |
| fn_80032064 | matched | 64.6% | 100% | 544 | 544 |
| fn_80033620 | matched | 67.3% | 100% | 372 | 372 |
| fn_80032284 | matched | 66.9% | 100% | 616 | 616 |
| fn_800330CC | matched | 67.0% | 100% | 492 | 492 |
| allocParticleEffect | exhausted | 68.4% | 98.2% | 308 | 312 |
| fn_80031F34 | exhausted | 72.1% | 96.9% | 260 | 260 |
| setDaisyStarEffectTarget | matched | 70.0% | 100% | 124 | 124 |
| fn_800339F0 | matched | 65.4% | 100% | 52 | 52 |
| minigamesGXStuff | matched | 84.2% | 100% | 924 | 924 |
| freeParticleEffect | matched | 86.6% | 100% | 140 | 140 |
| fn_80027918 | exhausted | 38.2% | 87.5% | 80 | 72 |
| setPeachStarEffectTarget | matched | 85.0% | 100% | 124 | 124 |
| fn_8002852C | matched | 89.0% | 100% | 252 | 252 |
| fn_8002F1AC | matched | 85.9% | 100% | 172 | 172 |
| minigamesSetSomePointers | matched | 87.9% | 100% | 780 | 780 |
| minigamesSetSomePointers2 | matched | 88.7% | 100% | 772 | 772 |
| particleGroupTypeExists | matched | 78.7% | 100% | 60 | 60 |
| fn_80032038 | matched | 98.2% | 100% | 44 | 44 |
| fn_80033B58 | matched | 98.6% | 100% | 368 | 368 |
| fn_80026998 | exhausted | 8.2% | 99.6% | 1216 | 1220 |
| fn_800335BC | matched | 99.2% | 100% | 48 | 48 |
| setParticleXform | matched | 99.7% | 100% | 216 | 216 |
| fn_800317C4 | exhausted | 0.0% | 99.9% | 1248 | 1248 |
| fn_8002C2D0 | matched | 62.1% | 100% | 668 | 668 |
| fn_8002955C | matched | 64.6% | 100% | 660 | 660 |
| fn_800337CC | matched | 78.3% | 100% | 144 | 144 |
| fn_800335EC | matched | 100.0% | 100% | 52 | 52 |
| fn_800340F4 | matched | 100.0% | 100% | 44 | 44 |
| fn_80034120 | matched | 100.0% | 100% | 44 | 44 |

## File-level changes (check-in 1)

- configure.py: unit now builds with extra_cflags `-cpp_exceptions on -inline deferred`. Evidence: fn_800317C4 inlines fn_800335BC/fn_800335EC (defined later in the file) and fn_80026998/8002955C/8002C2D0 inline fn_800337CC; only `deferred` allows that. No function scored lower from the flag alone. Consequence: deferred emits functions in reverse source order, so the .c must eventually be reordered into reverse address order before flipping to Matching (extabindex 0% until then).
- `extern u8 lbl_803CBC84[8]` (was unsized): a sized-<=8 object is reached with `li rX, sym@sda21` as the target does; unsized arrays use lis/addi. Lifted several unredrafted functions by 0.2-3 points.
- include/Unknown/particle_effects.h: new ParticleNode (0x58), ParticleGroup (0x60; bitfields kind:4/count:12 at 0x14, active:1/type:7 at 0x17), ParticleSpawnParams (0x50). fn_800337CC third param renamed requireAll.
- Shared static inlines in the .c (before fn_80026998): findGroupAfter(g, type), linkNewGroup(g, update, type, priority), initSparkNodes. fn_800337CC is the inlined node-allocator (target inlines it with requireAll=1 into every spawner).
- Spawner family (same skeleton, redraft with these helpers): fn_80026998 (type 0xF), fn_8002955C (0xC, matched), fn_8002C2D0 (5, matched), and likely fn_80027674, fn_80030470, fn_80030D88. The tmp group on the stack is a full 0x60 ParticleGroup; old drafts used tempHeader[0x20] (bumped to 0x60 in the remaining drafts).

## Signature notes (callers vs this file)

- fn_80026998: star_sparks.c declares it with StarSparkParams*; here ParticleSpawnParams* (same 0x50 layout). Compatible.
- fn_8002955C: callers (rep_0610.c, pitcher_fire_effect.c, ball_contact_burst.c) declare (Vec* pos, int arg, void* emitter); defined here the same way. It calls fn_800297F0(group, pos, arg, cfg) with FOUR args (cfg in r6); fn_8002C2D0 calls fn_8002BC84(group, pos, arg, cfg) likewise (callers of fn_8002C2D0: star_swing_bowser.c passes (VecXYZ*, VecXYZ*, void*): second arg is a Vec pointer, here it is just passed through as s32).
- fn_800337CC: callers pass (scratch, count, 1) as in the target.
- fn_80032064 (second arg &lbl_80108B90 in r4): not reached yet.

## Hypothesis log

fn_800317C4
  baseline: 0% (undrafted stub 708 bytes vs 1248)
  [S1] full redraft from asm, extern lbl_ constants -> 69.8%, then -inline deferred (sin/cos inlined) -> 77%
  [S1] literals instead of lbl_ externs (pool compares by offset) -> 87.2%
  [S1] angle=((i*0x5000/count)+5)/10 (magic 0x66666667 srawi 2 is /10, not /5), /256.0 and /128.0 instead of multiplying by reciprocal literals (puts constant second in fmadd), one expression for vel (no speed temp) -> 99.2-99.7%
  [S1] sin=fn_800335EC(angle), cos=fn_800335EC(angle - 0x600) (neg-form abs inline); BC(angle+0x600) gave the wrong xor operand order -> 99.7%
  [S1] chain assignment for the two s16 stores (single lwz of cfg[6]) -> size 1248 = target
  [S1] declaration-order permutations of the f32 locals (5 orders) -> 99.7-99.8% (kept s,co,sinV,cosV,vel,theta,scale); computing cos before sin -> 93.5% (reverted); inlining sin/cos at the stores -> 71.3% (reverted)
  final: 99.8%, size 1248/1248
  next: only f20/f21 swap (sin table value lands in f21, target f20; theta/s mirror). Logic identical. Try other ways of expressing the two table lookups (separate static inline helpers, or a shared abs helper) so the allocator numbers them the other way.

fn_80026998
  baseline: 9.2% (draft 944 bytes vs 1216, wrong structure)
  [S1] redraft with ParticleGroup/ParticleNode/ParticleSpawnParams types and static inline helpers findGroupAfter/linkNewGroup/initSparkNodes -> 93.6%
  [S1] allocator replaced by fn_800337CC(g, count, TRUE) inlined (target inlines the real function) after fn_800337CC redraft -> 94.5%
  [S1] lbl_803CBC84[8] (sda21 address) + ParticleGroup 0x60 (stack frame 0xa0) -> 96.0%; sizeY/sizeX chain order and do-while node loop (target has no entry test) -> 98.7%, size 1216/1216
  [S1] tried: local copy of lbl_803CBC80 before the second fn_800337CC call -> no change
  next: second inlined allocator uses r3 for the group where target uses r8 (count in r3, taken r6); everything else identical. Probably the original had the new-group path in a different inline (e.g. allocGroup(type, update, priority, count) returning the linked group) so g is a longer-lived variable.

fn_80027918 (collateral: regressed to 0 when lbl_803CBC84 became sda21; redrafted)
  baseline: 38.2%
  [S1] while ((g = findGroupAfter(g, id)) != NULL) g->_1C = value; return g (always NULL, as the target) -> 87.5%, 72 vs 80 bytes
  next: target copies the loop variable (mr r4,r3) rather than reusing it; try expressing findGroupAfter with a separate cursor or as macro-expanded in place.

fn_800337CC
  baseline: 78.3% (152 vs 144)
  [S1] locals taken/cur/last, `if (buf != NULL) { ...; if (requireAll && count) return NULL; ... } return buf` -> 100%. (early-return forms gave bne/blr instead of beqlr.)
  readability pass: done (param renamed requireAll)

fn_8002955C, fn_8002C2D0
  baseline: 64.9%, 62.4% (both dropped ~0.03 after the sda21 change, so redrafted)
  [S1] spawner skeleton with findGroupAfter / fn_800337CC(&tmp,...,TRUE) / linkNewGroup(g, update, type, priority) -> 100%, 100%; fn_8002C2D0 also sets g->_18 = 0 before init
  readability pass: done except type ids (0xC, 5) and priorities (0x80, 0x11): no enum exists for particle group types; left as literals.

fn_8002FDB8
  baseline: 10.7% (check-in 2 start; draft 1000 bytes vs 1720)
  [S1] redraft from asm (cone-spray particle init, up x dir cross product, perspective-correct side vector via lbl_8017FFE0) -> 97.9%, 1724 bytes
  [S1] declare locals rot,xform,side,axis,cross,up,quat (reverse of ascending stack layout quat@8 .. rot@0x78), assign node after PSVECMag, sz/az locals, swap if/else polarity of the z-fixup -> 99.6-99.7%, 1720/1720
  [S1] tried for the PSVECMag(&axis) != 0 compare (fcmpu operand order): 0.0f != x, !(x == 0), local len, == form -> no change (or worse); kept plain
  final: 99.7%
  next: only fcmpu f1,f23 vs f23,f1 on the second magnitude test and an f1/f2 swap in side = (-axis.y, axis.x, axis.z). Prototype now (void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg); callers in this file cast.

fn_80028628 (fireworks burst: group type 4, priority 0x12, update fn_80027968)
  baseline: 14.5% (draft 744 bytes vs 2336)
  [S1] redraft: node count = (c[9]+2)/7+1 (min 1) * (ids header & 0x7FFF); fn_800337CC inlined + linkNewGroup; rotation from dir (quaternion or 'x' 90 deg when horizontal); per node pattern point (FireworkPoint, 8-byte records after a header; u16 low bit is a flag, 15-bit half is the origin) rotated by rot, trail ring of 4 head slots + (c[9]+2)/7 sub-nodes of 7 slots -> 82.6%
  [S1] reorder group field stores to asm order, three explicit clamped colour adds, lbl_803CBC70 if/else polarity -> 85.9%
  [S1] FireworkPoint/FireworkHeader unions with bitfields (extrwi), fromCopy by field, side by component, while (i-- != 0), cnt local -> 92.6%
  [S1] (f32)(s32)bitfield (target converts the extracted 15 bits through the signed path) -> 94.3%; cnt load before memset -> 95.5%, 2328 vs 2336
  [S1] tried: g declared first -> no change; (c8-1+c7)/c8 -> no change
  next: (1) linkNewGroup copies g (mr r10,r3 / mr r27,r10) where the target keeps one register; (2) target stores fctiwz result f26 each iteration (stfd + lwz at 0xb4) while ours hoists the load; (3) fcmpu operand order again. Caller scene_effects.c declares it with int args and u32/void* pointers; true signature (Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag). Group fields 0x18..0x47 (12 floats = 4 xyz offsets), 0x48 desc2, 0x4C/0x4D/0x4E/0x54..0x56 bytes are written but ParticleGroup does not name them yet.

spawnDaisyStarEffect (group type 0xA, priority 0x80, update fn_8002C56C)
  baseline: 15.9% (draft 724 bytes vs 2528)
  [S1] redraft: fn_800337CC inlined + linkNewGroup; group gets texture c[0], c[1] at 0x3C, u16 c[4] at 0x40, from at 0x18, to at 0x24, to-from at 0x30; per node: ten rand() ranges lo + range*r/32767 (floats) or lo + range*rand()/0x7FFF (ints), vel x then fn_800332B8 turn, alternating sign, direction scaled onto pos, sin/cos from the table scaled by 1.4142135*0.5*rand range -> 28.5% with in-loop c[i]/100000 expressions
  [S1] hoist every (lo, range) pair into locals before the loop in the stack-slot order the target shows (the target keeps them in f14..f27 plus 8 float spills) -> 83.7%
  [S1] do-while loop (no entry test), lhz reload of node+0x42, sign *= -1 -> 83.6%, 2532 vs 2528
  next: register numbering only (group register copy from linkNewGroup again, then everything shifts by one), plus fmuls operand order on radius * table. Constants: 2048.0f/360.0f degrees to table index, 0x7FFF integer rand scale, 32767.0f float rand scale.

fn_80031034 (draw/update for group type 5-style quad particles with sorting)
  baseline: 16.8% (draft 1068 bytes vs 1936)
  [S1] redraft: sort block written out inline (view matrix at lbl_8017EC00+0x13E0, NOT a call to fn_80031F34: the target addresses the matrix off the lbl_8017EC00 base while fn_80031F34 uses lbl_8017FFE0) -> 65%
  [S1] ParticleGfx overlay struct (viewA 0x1378, viewB 0x13E0, quad[4] 0x1410), field reads instead of w/h/s locals (lets MWCC fuse the *0.5 into fmadds), /2.0f instead of *0.5f (constant second), if (i >= count) {OSReport; break;} -> 82%
  [S1] init alive/blend/removed* at their asm positions, while (--count != 0) in the relink loop, node[0x4F] != 0 compare -> 84.9%, 1928 vs 1936
  [S1] tried: nested n<2,j<2 vertex loop (target runs mtctr 2) -> 84.0% and +12 bytes (reverted); kept the bitfield decrement ((ParticleGroup*)group)->count -= 1
  next: register numbering (group r27 vs r29), then vertex emission scheduling. Quad corners: type 0 (node[0x44]==0) is an axis aligned quad shifted by off (max(w,h)*s/2 negated times node[0x34]); other types rotate the quad by the direction (w/2+h/2, h/2-w/2) normalised and scaled by node[0x34]. alpha = node[0x30]*life fraction.
  Note: the sort inline and this function's PSVECNormalize/Scale use of the same helper suggests the original macro-expanded sorting in each draw function.

fn_80027968 (update/draw for fireworks groups, type 4)
  baseline: 22.0% (draft 860 bytes vs 3012)
  [S1] redraft: step counter at group[0x4D]/[0x4C]/[0x4E]/[0x4F] (only the animation advance is guarded by group+0x48 != 0), identity matrix from rodata, GX state, texture setup nested inside if (base != NULL) with the redundant inner null test the target has, then per node (life s16@0x50 > 0): scale+add velocity unless paused (lbl_80366158[0x28]), view-space eye = viewB * pos - viewB translation, trail points gathered from the 4 head slots (node+8, 12 bytes each, ring index node[0x58]) and from chained sub-nodes (7 slots each, ring node[0x59]), widths/colors/pts staged in the ParticleGfx buffers (0x0, 0x48, 0x90), triangle strip (0x98) of n+1 pairs offset in x or y depending on |eye.x| < |eye.y|, head quad, optional spawn of a fn_80030D88 sub-effect (group type 5 gets _18 = 0), then the box test against the group's box table (count at +0x50, boxes at +0x18, 0x18 bytes each) kills the node, otherwise the trail ring is advanced -> 89.0%
  [S1] pointer-walking draw loops (separate dp/dc/dw), q/7 hop loop as s32 hops with q -= hops*7 inside if (q >= 7) -> 91.1%, 3052 vs 3012
  [S1] tried: u32 q with q % 7 (mulhwu), divU32(q, 7) helper (still magic multiply) -> no change
  next: the target uses divwu with a register 7 for the hop count (unsigned divide by a non-literal) -- probably an inline helper; plus lhz 0x20(r3) after add (we emit lhzx) for the texture index, and fn_80030D88's two Vec arguments are passed as s32 here (cached address registers in ours). Register numbering after that.

fn_8002C56C (update/draw for Daisy star effect groups, type 0xA)
  baseline: 22.3% (draft 1092 bytes vs 2148)
  [S1] redraft: three-phase node timeline (0x3c fade-in, 0x3e hold, 0x40 fade-out, 0x3a delay), each phase eases t = remaining/length through a cosine table lbl_803CB808 times (easeCos inline using fn_800335BC), builds a scaled offset and a velocity delta, alpha ramps at the end from node+0x48, optional axis rotation of the delta by 0.017453292 * (u16)(node+0x34 * elapsed), quad of 4 view-space vertices with uvs from lbl_800F78C0 chosen by the four nibbles of node+0x38 -> 88.4%
  [S1] ParticleUV struct for the uv table, paused pointer assigned after the blend mode -> 92.7%, 2148 vs 2148
  next: easeCos loop decrement placement (target decrements n mid-body), lhz 0x20(r3) texture index (lhzx in ours), register numbering.
  [48] easeCos loop as `n = lbl_803CB808; while (n--)` (or a `while (n != 0) { n--; ... }`) -> 99.16; with `/ 2.0f` instead of `* 0.5f` -> 99.58 objdiff (kept). `0.5f * (...)` same as before; `n > 0` 98.01; do-while 94.02
  [48] stack objects: our layout was the exact reverse of the target's (target low to high: tlutObj, v1, delta, v2). Declared `Vec v2; Vec delta; Vec v1; GXTlutObj tlutObj;` (tlutObj last) -> layout identical, 99.63
  [48] sums written left-associative (`a + b + c`) -> 99.71; `u32 elapsed` declared before `s32 total` -> 99.78; total as 0x42 + 0x46 + 0x44 -> 99.79 objdiff / 99.98 report (kept). All 12 orders/associations of the total sum tried: 99.75-99.79
  remaining: one add with swapped operands in the total sum (target 0x44 + 0x46, ours 0x46 + 0x44); everything else is pool label names.

fn_8002BC84 (init for the type-5 ring spawner group; called by fn_8002C2D0)
  baseline: 23.9% (draft 520 bytes vs 1612)
  [S1] redraft: signature (group, Vec* pos, Vec* dir, cfg) (fn_8002C2D0's second parameter retyped Vec*, still 100%); ring of c[2] nodes spaced 360/c[2] degrees around dir (rotation from up to dir via acos(dot) + cross), special case c[2] == 1 (node velocity = dir * speed with 0.95..1.05 jitter); per node sin/cos spin, same tail as fn_800317C4 with lbl_803CB80C -> 92.8%, 1612/1612
  [S1] local Vec vs[2] = {{0,1,0},{0,0,0}} (up, v) so the 24-byte rodata blob is copied in one go and the stack order matches -> 99.5%; declare angle, base, range in that order -> 99.6%
  note: code is instruction-identical; the 0.4% left is only the rodata blob relocation (@N vs lbl_800E67A8) until the unit owns .rodata.
  next: define the unit's .rodata (lbl_800E67A8, 24 bytes) in C or accept; nothing else to do.

fn_8002F5F4 (line of trail pairs along dir; callers rep_7A28.c, pitcher_fire_effect.c)
  baseline: 23.2% (draft 560 bytes vs 1032)
  [S1] redraft: signature (Vec* start, Vec* dir, u8* hdr); c[2] steps along dir from step to step+first, two nodes per step (group type 8, priority 0x80, update fn_8002F9FC), size tapers over the last c[3] steps, grey colour from c[8], second node's texture index from hdr[9+i] -> 97.1%
  [S1] fn_8002F9FC retyped to BOOL and returns TRUE (target ends with li r3,1): fn_8002F9FC 62.8% -> 65.6%
  [S1] chain order of 0x38/0x3c stores, colour OR order, declaration order of c/col, sum = step + first computed before the take (target fadds early, fsubs later) -> 99.1%, 1036 vs 1032
  next: linkNewGroup copy again (mr r3,r5) and node/col register swap (r29/r30).

fn_800328E0 (update/draw for the spark-burst group; sprite quad from the first node's size, quaternion from the group direction)
  baseline: 24.3% (draft 1380 bytes vs 2028)
  [S1] redraft: quad corners (+-0.5 w/h of the first node) written into the ParticleGfx quad buffer and transformed by viewA, quaternion = rotation from up to the group direction at half angle (sin/cos of acos(dot) * 0.5), per node: delay s16@0x48, active (life s16@0x4A) with drag acceleration (0.001 * -vel * mass), colour channels += signed deltas clamped to 0..255, integration of accel/vel/pos, bounce damping (group+0x38) above group+0x3C, kill beyond +-300 in x/z, texture setup and a 4-vertex quad; inactive nodes respawn while group+0x34 > 0 with an elevation/azimuth from the cosine table (ParticleGfx.cosTable at +0x168 so the compiler shares the lbl_8017EC00 base), counter decremented once per frame -> 77.0%, 2032 vs 2028
  [S1] tried: nested n<2,j<2 vertex loops -> 75.3% (reverted); quad pointer assigned after node load -> unchanged
  next: vertex emission scheduling (target uses a ctr loop of 2 with pointer += 0x18 and keeps the quad pointer in a register), register numbering, and the up-vector/rodata blob relocation.

fn_80026E58 (draw for the converging-sprite group: nodes slide toward group->0x18's Vec)
  baseline: 25.2% (draft 1104 bytes vs 1192)
  [S1] redraft: if group+0x1C > 0: identity matrix from rodata, texture setup with s16 index group+0x20, target Vec copied component-wise, per node delay (s16@0x24), life (s16@0x20) progress += rate then pos = tgt + (pos - tgt) * progress, alpha from fade-in/fade-out windows (s16@0x26/0x22/0x28) scaled by group+0x1C, 4-vertex quad of half-size node+0x18; dead nodes counted; returns dead == count || group+0x1C == 0 -> 91.0%
  [S1] component-wise Vec copy, if (life > 0) {...} else dead++ polarity -> 93.5%, 1192/1192
  next: lhz 0x20(r3) texture index (we emit lhzx), FIFO write order of the corner sums, rodata relocation for the identity blob.

maybeTexOrSpriteRelated (update/draw for group type 6-style quad particles that fall and fade; priority 0x80)
  baseline: 28.6% (draft 1468 bytes vs 1436)
  [S1] redraft on the fn_80031034 skeleton: inline z-sort block (view matrix gfx->viewB), blend (1,4,6,0), per node (life s16@0x4A != 0): quad from half of node+0x38/0x3C through gfx->viewA, texture setup, 4 FIFO vertices, then size += node+0x50, alpha += node+0x54 clamped 0..255, pos += vel with y subtracted, vel += acc, life--; unlink at 0 and push the unlinked nodes back to the free list after clearing their +0x4C/+0x48 -> 77.2%, 1436/1436
  note: like the target, a node with life 0 that is still linked makes the loop re-read *link forever (kept as is).
  next: register numbering (i/alive/removedTail shuffle), quad z-store ordering.

spawnPeachStarEffect (group type 9, priority 0x80, update fn_8002D82C)
  baseline: 29.5% (draft 724 bytes vs 1784)
  [S1] redraft on the spawnDaisyStarEffect pattern: (lo, range) locals first, group fields texture/+0x30/+0x18/+0x24 (to, to), per node delay = rand % c[7], life = c[3] - delay - rand % c[8], velocity = (to - from) / (life - 1), fn_800332B8(NULL, ...) turn, alternating x sign, spread, size from the cosine table when c[17] != c[16] (radius 1.4142135 * 0.5 * rand range) else a plain size, flag byte 0x4F = 0x1B / 0xE4 or 0xB1 -> 93.8%, 1792 vs 1784
  [S1] locals in the target's stack-slot order (turn pairs c9..c12 first, then size c4/c5, then angle c16/c17) -> 95.6%
  next: linkNewGroup register copy again plus register numbering.
  [45] sweep: declare angLo first and angRange after radius (the spawnDaisyStarEffect declaration-order win) -> 97.6%
  [45] PSVECMag-style truth test `if (angRange)` instead of `!= 0.0f` -> small gain (fcmpu operand order)
  [45] lookup results in locals cs = fn_800335EC(angle - 0x600), sn = fn_800335EC(angle) before the two radius stores (target calls both, then multiplies) -> 98.7%
  [45] radius = 1.4142135f * ((lo + range * rand / 32767) / 2.0f), plain size the same expression without the factor -> 98.9% in the report (objdiff 98.71%), 1784/1784
  next: remaining FPR numbering in the size/angle block and linkNewGroupOrNull copy.

fn_8002B014 (update for the two-list group: list A at +0xC with bitfield count, list B at +0x18 with u16 count at +0x1C)
  baseline: 29.6% (draft 1340 bytes vs 1004)
  [S1] redraft: each list is sorted by fn_80031F34 (the target inlines it; it addresses the matrix as lbl_8017FFE0), nodes with life s16@0x4A != 0 either count down their delay (s16@0x48) or run the list's callback (fn_8002AC68 for A, fn_8002A85C for B); a true result unlinks the node onto a removed list, counts the list down and the removed nodes' +0x4C/+0x48 are cleared before they go back on the free list -> 74.6%
  [S1] fn_80031F34 loop shape corrected to the target's (if (i >= count) { OSReport; break; } first, while (--count != 0)): fn_80031F34 72.1% -> 90.9% and fn_8002B014 -> 83.7%
  [S1] callbacks retyped u8 (target tests clrlwi r0,r3,24), delay <= 0 branch first, count re-read at the call -> 91.8%, 988 vs 1004
  next: the inline's own count != 0 test (target keeps cmpwi after the outer test, we fold it: 16 bytes), register numbering (r23-r28 shuffle). fn_80031F34 itself: register numbering only.

fn_8002A1CC (init for the type-0xB group, fn_80029CC8 update)
  baseline: 30.5% (draft 808 bytes vs 1680)
  [S1] redraft: twelve config floats (lo/hi pairs c7..c18) turned into explicit lo and range locals, delay 0 for the first c[3] nodes then c[4]*rand/0x7FFF, life c[5] + (c[6]-c[5])*rand/0x7FFF stored to +0x4A and +0x46, fn_800332B8(NULL, ...) over a yaw/pitch grid stepping 360/(int)sqrt(c[3]) degrees (yaw wraps at 180 -> pitch += step), then six rand-driven values (boost scale, speed scale, +0x28/+0x2C and the two differences) -> 71.1%
  [S1] explicit range locals (hi - lo computed once before the loop) -> 96.7%, 1684 vs 1680
  next: register numbering only.
  [45] drop the hi locals: compute each pair as xLo = c[i] / 1e5f; xRange = c[i+1] / 1e5f - xLo; in target order speed(7), boost(9), a(11), c(15), b(13), d(17); remove eLo/eHi/fLo/fHi and the late yaw -> 99.5%
  [45] declarations start f32 step; f32 yaw; s32* c ...; pitch after dRange -> 99.81% objdiff, 99.9% report, 1680/1680
  [45] declaration swaps aRange/bLo and cRange/dLo (the two remaining FPR swaps) -> lower, reverted
  next: aRange/bLo and cRange/dLo FPR swaps only.

fn_80027300 (node init for the type-5/7 spawner groups; called from fn_80027674)
  baseline: 34.5% (draft 448 bytes vs 884)
  [S1] redraft: signature (group, Vec* pos, s32 value, cfg, f32 scale) (fn_80027674's two calls cast their first argument); group gets texture, 1.0f at +0x1C, s16 c[1] at +0x20, value at +0x18; per node a yaw/pitch grid direction through fn_800332B8(NULL, ...) stepping 360/(int)sqrt(c[2]), scaled by scale and offset by pos, x/y velocity from two lo/range pairs, +0x20/+0x22 and +0x24 lifetimes from rand ranges, config bytes/halfwords stored last (the +0x1C word is stored twice, as in the target) -> 97.4%, 884/884
  [45] same no-hi-locals recipe as fn_8002A1CC: pitchRange/lifeRange first, then xLo/xRange, yLo/yRange (range = c[i+1]/1e5f - lo), zVal after -> 99.6%
  [45] declarations step, yaw, c, node, pitchRange, lifeRange, zVal, xLo, xRange, yLo, yRange, pitch (yLo/xRange order swapped) -> 99.84% objdiff = 100% report (only sdata2 pool label names differ). MATCHED.
  readability pass: done (texture store goes through ParticleGroup->texture; the remaining raw node offsets have no node struct for this group type yet).

fn_8002D82C (update/draw for the Peach star group, type 9)
  baseline: 34.9% (draft 1240 bytes vs 1084)
  [S1] redraft: texture setup from node[0x4D] read before the base null test, identity matrix, ZMode (1,7,0), nodes with life != 0 counted alive, delay countdown or a view-space rotated quad (w/h swapped per corner, two bits of node[0x4F] pick each corner's uv from lbl_800F78C0), then unless paused: life--, colour channels clamped 0..255 (signed deltas at +0x44), accel/vel/pos integration (same loop as fn_800328E0), and node[0x47] = -256 / life once life <= group+0x30 -> 81.9%
  [S1] read node[0x4F] at each corner instead of a local copy -> 89.5%, 1084/1084
  next: lhz 0x20(r3) texture index (lhzx in ours), vertex write scheduling, registers.

fn_80030720 (cone-spray node init, sibling of fn_8002FDB8)
  baseline: 40.5% (draft 1020 bytes vs 1640)
  [S1] redraft = fn_8002FDB8's quaternion/rotation head (mirror every other node) + fn_800317C4's node tail; signature (group, Vec* pos, Vec* dir, cfg) (callers in this file cast); velocity = rotated unit axis * speed with the y component NOT scaled (as in the target) -> 98.2%, 1620 vs 1640
  [S1] one variable for the spin/quaternion scratch (angle reused as lo in the quaternion block and negated on odd nodes) -> 99.5%; declare s, co before angle/half/theta -> 99.6%, 1640/1640
  note: code is instruction-identical; the remainder is only the rodata blob relocation (@1238 vs lbl_800E6790).

fn_8002F258 (single pulse sprite spawner; callers rep_0610.c with (Vec*, id, params))
  baseline: 41.5% (draft 536 bytes vs 924)
  [S1] redraft: findGroupAfter(NULL, 6) or a new group (update fn_8002ECA0, type 6, priority 0x10) with one node taken through fn_800337CC(.., 1, TRUE); initPulseNode inline (pos twice, 0x1C = c[2]/1e5, id at +0x20, colour 0xFF x4, life s16 c[4] mirrored as a word at +0x28) -> 99.4%
  [S1] go through an s16 local so the target's extsh is emitted -> 99.9% (code identical, only the sdata2 literal relocation names differ).

fn_800297F0 (node init for the type-0xC emitter group; called by fn_8002955C)
  baseline: 39.6% (draft 680 bytes vs 1240)
  [S1] redraft: third parameter is a Vec* (optional input direction passed straight to fn_800332B8); with a direction the yaw/pitch ranges come from c[16..19] and the pitch flips (pitch = -(pitch + range)), without one a grid of 360/(int)sqrt(c[2]) degrees is walked as in fn_8002A1CC; per node delay, lifetime c[3] + (c[4]-c[3])*rand, height, speed scale, rotation fraction (c[7]/360, c[8]/360) and the byte fields from c[12..15], c[20]. fn_8002955C's second parameter is retyped Vec* dirIn (still 100%) -> 87.6%, then separate yawRange/pitchRange copies of the step -> 88.0%, 1240/1240
  next: instruction order of the lo/range conversions (target interleaves differently; lifeRange subtraction late), registers.

fn_80029CC8 (update for the type-0xB billboard group created by fn_8002A1CC)
  baseline: 42.9% (draft 1052 bytes vs 1284)
  [S1] redraft: ZMode (1,7,1), identity matrix from rodata, group origin through lbl_8017FFE0 into eye; per node delay--, else vel += acc, pos += vel, alpha = node[0x44] * life / life0; if eye.z <= -1 the node is projected (eye.xy * depth / eye.z, depth is an uninitialised stack float in the target and is read the same way here), a perpendicular strip is built from the view-space point, scaled by two width factors that grow with age (+0x28/+0x30, +0x2C/+0x34) and drawn as a 4-vertex quad with uv (0,1),(0,0),(1,0),(1,1); life--; dead nodes decrement the count the function returns (count == 0) -> 90.2%, 1280 vs 1284
  tried: five orderings of the local declarations for the stack layout (texObj lands at 0x7c, target 0x34): no change in score.
  next: stack layout (target texObj at 0x34 between eye and proj), texture-index lhz form, registers.

fn_8002A85C (per-item callback of fn_8002B014 list B: draws a quad and ages it; returns life == 0 as u8)
  baseline: 48.4% (draft 1104 bytes vs 1036)
  [S1] redraft: ZMode (1,3,0), blend (1,4,6,0), quad of half the item size written to the global lbl_80180010 and run through graphicRelatedStructMaybe.mtx, texture setup from item[0x4D], four FIFO vertices (nested i/j loops walking a Vec* by two), then size += item+0x18/0x1C (before/after item+0x24 elapsed time), y -= 0.5 * item+0x10/0x14, alpha += s16 item+0x20/0x22 clamped in two separate ifs, life-- -> 62.4%; w/h locals + nested loops with pointer step -> 70.8%, 1052 vs 1036
  next: the FIFO loop (target keeps the quad pointer in a register and does not recompute i*2 addresses), GXSetZMode argument order, texture-index lhz form.

fn_800332B8 (random direction on a lat/long window, optionally rotated onto an input direction)
  baseline: 49.1% (draft 604 bytes vs 772)
  [S1] redraft: x = cos(a), y = sin(a) from the cosine table (fn_800335EC(a - 0x600) / fn_800335EC(a)), z = x * sin(b), x = x * cos(b); a and b come from 2048*(lo/360)+0.5 plus rand() % span when hi != lo; with an input vector: copy it, rotate (0,1,0) onto it through acos(dot) / cross / quaternion (or scale by |in| if the cross is zero) -> 96.6%, 764 vs 772
  IMPORTANT: this function is now small enough that -inline deferred inlines it into its callers (spawnDaisyStarEffect, spawnPeachStarEffect, fn_8002A1CC, fn_800297F0, fn_80027300 all dropped 25-60 points); it is wrapped in #pragma dont_inline on/reset, as the target calls it.
  next: register numbering and the two table-lookup forms.

fn_8002B7F8 (effect spawner: dual-list group type 0xE, update fn_8002B014; callers File_0x800639bc.c)
  baseline: 52.4% (draft 872 bytes vs 1164)
  [S1] redraft: bail out if g_d_GameSettings[0x55]; findGroupAfter(NULL, 0xE) -> existing group: take c[18] nodes into listA, if flag && c[2] also take c[2] nodes into listB and keep (nodes, count) as list B, run fn_8002B400, append both lists and add counts; else new group (priority 0x80) with texture c[0], list B nodes + count c[2] -> 94.8%
  [S1] listA/listB declaration order (stack 0x68/0x8) and if (second == NULL) first -> 97.6%, 1172 vs 1164
  note: the third parameter is tested as a byte (clrlwi r5,24) so it is u8 here; the shared header declares int count (ABI-compatible). fn_8002B014 is now BOOL so it can be the group callback.
  next: register numbering, the 8-byte size difference (likely the second take's inline shape).
  [46] behaviour fix: in the new-group branch the target tests only `flag` (no `c[2] != 0`); the second fn_800337CC runs with c[2] as is -> 99.26; NULL result written as an early `return` before the stores -> 99.60, 1160 vs 1164. Keeping the c[2] test with the early return: 97.96
  [46] g/gb: `gb = (u8*)(g = ...)` same; no gb at all 99.26
  remaining: the target returns the first fn_800337CC inline result in r4 and copies it to r30 after the flag test (`mr r30,r4`, 4 bytes); ours allocates g straight into r30. Same family as the linkNewGroup result copy.

fn_800324EC (one-node effect at an animation coordinate, plus optional fn_8002A1CC burst; callers rep_0610.c, File_0x80062be4.c)
  baseline: 53.6% (draft 740 bytes vs 1012)
  [S1] redraft keeping the target's dead code: camera translation Vec from lbl_8017FFE0 column 3 and a 32-word array filled with an RGBA colour built from lbl_800F787C[14..16]; the array has to be volatile for MWCC to keep the stores (target: 31 stores + a one-iteration loop, ours 32 stores) -> 85.2%, 964 vs 1012
  next: reproduce the 31-store + 1-iteration fill loop shape, then the stwu on lbl_800F787C[0] = lbl_803CBD0C.

fn_80033794 (append a node chain to the free list)
  baseline: 56.8% (draft 48 bytes vs 56)
  [S1] while (tail != NULL && tail->next != NULL) tail = tail->next; if (tail != NULL) { tail->next = lbl_803CBC74; lbl_803CBC74 = head; } -> 100%
  readability pass: done (no literals; node type is the file's raw u8* chain; no enum applies).
  note: the same sequence is hand-expanded in the update functions here (fn_80031034, maybeTexOrSpriteRelated, fn_8002B014, ...); the target inlines it from this function, so those could call fn_80033794 instead.

fn_80033CC8 (draw one textured quad node; callers in ball_fielder_collision.c and the sta_c* files)
  baseline: 57.2% (draft 688 bytes vs 668)
  [S1] texture index kept as s32, Vec* walked by two across the nested i/j loops -> 65.0%
  [S1] FIFO writes through GXPosition3f32 / GXColor1u32 / GXTexCoord2f32 (include/Dolphin/GX/GXFifo.h) instead of raw GXWGFifo stores, and the uv lookup written after the colour write -> 97.3%, 672 vs 668 (the arguments are evaluated before the stores, exactly like the target's batched adds)
  next: lhz 0x20 texture-index form, registers.
  fn_8002A85C: same GX helper change in its vertex loop: 70.8% -> 90.1%.
  [50] (check-in 50) vertex loop as a flat `for (k = 0; k < 4; k++)` over lbl_80180010[k] (MWCC unrolls it by two with a pointer stepping 0x18, exactly the target's shape; the nested n/j loops with qp += 2 needed an extra `mr`) -> 99.94 objdiff / 100 report, 668/668 (matched; qp in the loop the same; pointer increment 99.16; qp set before GXBegin 95.51; qp initialised at declaration 93.58; z operands swapped same). The same flat loop in fn_8002A85C: 96.44 / 95.83 (worse, not applied).
  readability pass: done (GX arguments named from GXEnum.h: TEV order, clamp/tlut, linear LOD, GX_TEXMAP1, GX_QUADS/GX_VTXFMT0).

### Check-in 15: GX FIFO helpers and fn_80033794 calls (batch)

  [S1] Raw GXWGFifo.f32/u32 vertex stores replaced with GXPosition3f32 / GXColor1u32 / GXTexCoord2f32, uv lookup after the colour write; each change kept only where the function's score did not drop. Report fuzzy, before -> after:
  fn_8002D82C 89.6 -> 99.2, fn_80031034 85.4 -> 96.8, maybeTexOrSpriteRelated 77.6 -> 93.4, fn_8002C56C 93.0 -> 97.8, fn_800328E0 77.9 -> 88.9, fn_8002F9FC 66.6 -> 85.1, fn_8002E828 63.5 -> 80.9, fn_8002E3DC 60.0 -> 78.1, fn_8002AC68 65.5 -> 71.7, fn_80027968 91.6 -> 94.1.
  [S1] Hand-expanded free-list appends replaced with fn_80033794(removedHead): fn_80028F48 66.3 -> 67.5, fn_8002ECA0 49.5 -> 50.1.
  Unit 85.89% -> 88.60%; no function dropped, no other unit changed.
  next: pitchingMachinePitching, fn_8003403C, then fn_8003414C, fn_80027674. (Raw GXWGFifo lines: all converted by check-in 21.)

### Check-in 16: pitchingMachinePitching, fn_8003403C

pitchingMachinePitching (target 204 bytes, ours 168 -> 204; 58.7 -> 100.0)
- Walks the live group list; for groups whose type equals arg0 and that still have an update callback, unlinks from the list, clears update, returns the node chain to the free list (inlined fn_80033794), and pushes the group onto the free group list lbl_803CBC80.
- [S1] Redraft with ParticleGroup fields: `found = (node->type == arg0) ? node : NULL;` (type is a 7-bit field so the compare is unsigned, cmplw), `node = node->next` before the body, prev/next accessed directly (no prev/succ locals), `fn_80033794(found->nodes)` with no outer null check. 58.7 -> 83.0 -> 91.6 -> 97.5 -> 100.0 (kept). Callers unchanged, no unit moved. Readability pass: done (no literals left).

fn_8003403C (184 vs 184, 60.3 unchanged)
- Builds the four corner Vec of a quad (+-k*x, +-k*y, z) in lbl_80180010 and transforms each by the camera matrix.
- [S1] Hoisted z load / px,nx,ny,py temps -> 59.9% (reverted); Vec* p local -> 59.9% (reverted); lbl_803CC5F0 used directly -> 60.3% (kept, same as before). Logic is correct.
  next: only scheduling differs. Target issues `lfs k` and `lfs z` before the `lis lbl_80180010@ha` and computes k*x, k*-x, k*-y first; ours places lis first and loads later. Not resolved in 3 tries.

### Check-in 17: fn_8003414C, fn_80027674

fn_80027674 (676 vs 676 bytes; 61.2 -> 100.0)
- Spawner: finds the live group of type `id` (inlined findGroupAfter). If found, takes `count` nodes from the free list into a stack ParticleGroup (fn_800337CC, requireAll), runs fn_80027300 on it, appends its nodes to the found group's chain and adds the counts. Otherwise takes nodes into a fresh group from lbl_803CBC80, links it with update fn_80026E58, priority 0x80, kind 1, and runs fn_80027300.
- [S1] Redraft into the spawner skeleton (fn_800337CC / findGroupAfter / linkNewGroup) 61.2 -> 98.8; tail walk needs the `tail != NULL &&` guard -> 100.0 (kept). linkNewGroup gained a `kind` parameter (all other callers pass 0, no score moved). Readability pass: done. Signature note: the definition takes `s32 arg0, s32 arg1` where charge_effects.c passes pointers (origin, pos); left as is, register-identical.

fn_8003414C (212 vs 212; 60.8 -> 93.8)
- Copies src into viewB, inverts into viewInv, copies that to viewA, zeroes the translation, builds a unit quad (corners +-lbl_803CC650/lbl_803CC5F0) and transforms its four points by viewA.
- [S1] ParticleGfx gained `Mtx viewInv` at 0x13A8 (and _13D8 pad) so the function uses fields; 60.8 -> 72.8; local `Vec* q = gfx->quad` and `f32* m = &viewA[0][0]` -> 93.8 (kept). Tried Mtx*-typed m, direct first quad store, passing m to the loop call (90.7): no gain.
  next: residual is register/addressing only. Target materialises `addi r3,r31,0x1378` once and stores the three translation zeros through r3 (offsets 0x2c,0x1c,0xc, reverse order), and the quad stores run off r29 = base+0x1410 with the first store off r31; ours folds every store to r31+offset and uses r30 for q. Suspect the target's matrix-zeroing is a loop-unrolled or inlined helper.

### Check-in 18: fn_80031CA4, fn_80030D88

fn_80031CA4 (656 vs 656; 62.4 -> 100.0)
- Spawner for type-5 groups, same skeleton as fn_80027674: find group (findGroupAfter), take nodes with fn_800337CC, run fn_800317C4 and append to the found group; else new group via linkNewGroup(fn_80031034, 5, 0x11, kind 0), clear _18, run fn_800317C4.
- [S1] Redraft into the skeleton: 62.4 -> 100.0 (kept). Readability pass: done. Signature `(s32 arg0, u8* arg1)` takes a pointer as s32; left as is.

fn_80030D88 (684 vs 680; 64.7 -> 96.3)
- Same spawner with an early return when cfg->count <= 0, update fn_80031034, id parameter, calls fn_80030720.
- [S1] Skeleton redraft 62.4 -> 96.3 (kept). `s32 count` hoisted local -> 94.8 (reverted); `u8* cfg = arg2` local -> 96.3 (reverted, no change).
  next: only register assignment of the prologue: target copies arg2 to r7 (`mr r7,r5`) and uses it for the count load and later, with `mr r5,r4` right after; ours loads count via r5 and does `mr r5,r4` after. Also priority/type/active constants land in different regs in the linkNewGroup tail (r9/r6/r8 vs r6/r9/r8) and one extra word of size.

### Check-in 19: fn_8002ECA0, fn_8002B400

fn_8002ECA0 (1292 vs 1292; 50.1 -> 97.4)
- Streak/ribbon draw: per node it re-reads the texture (base+node[0x4D] index) and sets TEV order and texture objects inside the loop, computes dir = pos - prev, normalises and scales by life-size (strip, GX_TRIANGLESTRIP) or, if the segment has zero length, uses dir=(0,0,-size*k) with GX_QUADS. Alpha = min(c24, c24*life/c28). Emits 8 vertices: four around pos (uv 0/1 x 0, 0.25) and four around prev (uv 0/1 x 0.75, 1), offsets built from dir.x and dir.z only. Then life -= (not paused); on expiry unlinks the node onto the removed list, and the removed chain is returned through fn_80033794.
- [S1] The old draft had the wrong shape (loop of table-driven corners, vertex type fixed): rewritten from the target asm. Loop is a do-while (first node assumed present); texture setup moved into the loop; `base` read per iteration; uv literals 0.0f/1.0f/0.25f/0.75f; `removedTail != NULL` order; `count--` through ParticleGroup bitfield; `if (removedHead != NULL) fn_80033794(removedHead)`; stack decl order texObj, dir, tlutObj. 50.1 -> 81.8 -> 84.8 -> 87.9 -> 94.9 -> 96.4 -> 97.4 (kept). Primitive types use GX_TRIANGLESTRIP / GX_QUADS.
  next: register numbering only (target alive=r28/node=r29/link=r25/tail=r26/head=r27; ours alive=r29/node=r27/link=r28), the `lbz r22,0x4d(node)` hoist before the base null check, and dir at 0x1c(r1) vs ours 0x10 (stack slot order, one declaration-order permutation tried).

fn_8002B400 (1016 vs 1020; 63.5 -> 95.5)
- Particle node init for the fn_8002B014 group: loop 1 sets the list-B nodes (0x40 colour 0xFF, alpha from desc, size ramp, position src with y mirrored about lbl_803CC660, step values from desc deltas with signed divides), loop 2 sets the ring nodes placed on a circle (cos/sin of an angle that advances per node), with the delay staggered by 2 per node.
- [S1] desc fields are signed s32 / f32 (`c[]`, `d[]`), not u32 (divw instead of divwu); store order from the target; y = lbl_803CC660 + -src->y; angle expression written inline twice (cos and sin) with hoisted constants in a block; **behaviour fix**: the second loop's angle index steps by 1 and the 0x48 delay by 2 (previous draft stepped the angle by 2 and kept delay 0); first loop is a do-while. 63.5 -> 95.5 (kept).
  next: register allocation only; target keeps a zero in r30 (li r30,0 shared with the delay start) and a different constant register order (f28..f31 vs ours f28..f31 shifted); `node[0x4E]=0` and `0x48` store may use the delay variable.
  [46] (check-in 46) loop 1's 0x48 store written `= delay` with `delay = i = 0;`: 97.52 -> 98.60 (other combinations: separate inits, `i = delay = 0`, 0x4E = delay as well (97.42), 0x4E = i, declaration init, init after the node load: 97.42-97.62); `s32 delay;` declared before `s32 i;` -> 98.70 objdiff / 98.78 report (i now in r28 as in the target)
  [46] block-local node for loop 2 (98.68), for loop (same), sweep: no gain
  remaining: delay r29 vs r30, loop-2 node r30 vs r29, and the zero for node[0x4E] in its own li r0 instead of delay's register (target 1016, ours 1020).

### Check-in 20: fn_80030470, fn_80032064

fn_80030470 (688 vs 688; 65.9 -> 98.7)
- Spawner for type `id` groups with update fn_80031034 (priority 0x11) that runs fn_8002FDB8 with three vectors and a cfg; same findGroupAfter / fn_800337CC / linkNewGroup skeleton; unguarded tail walk; `g->_18 = 0` before the call.
- [S1] Skeleton redraft 65.9 -> 97.5; dropping the `tail != NULL` guard -> 98.7 (kept). Readability pass: done.
  [50] (check-in 50) remaining is inside the inlined linkNewGroup only: `li 1` scheduled before `li 0x11`, and the sorted-insert pointer in r12 (target) vs r30 (ours). linkNewGroup body variants (for-loop insert 93.94 and costs fn_80026998, link through succ 96.85, prev/succ declaration swap: same); caller side: separate ng local 95.60, nested call / linkNewGroupOrNull: same; sweep (11 new variants): nothing -> exhausted (linkNewGroup register family).
  next: register allocation only (linkNewGroup constants priority/active in swapped regs; the sorted-insert pointer r30 vs r12).

fn_80032064 (544 vs 556; 66.6 -> 91.7)
- One-node pulse spawner: copies lbl_803CBD0C into cfg word 0, takes one node into a new group (update fn_8002E828, type 6, priority 0x80), fills the node (position, colour -0x100, life, size from cfg/lbl_803CC614) and then calls fn_8002A1CC(pos, cfg).
- [S1] Skeleton redraft with `linkNewGroup` and word views `c[]`: 66.6 -> 89.8; texture store before node load 91.1; `life` local 88.2 (reverted); `div` local for lbl_803CC614 91.7 (kept).
  next: our code reloads cfg[5] three times where the target loads it twice, and the `mr` copy of the linkNewGroup result remains (the recurring one); size is 12 bytes over.

### Check-in 21: fn_80033620, fn_80028F48

fn_80033620 (372 vs 372; 67.3 -> 96.7)
- Depth sort of the live nodes: for each node whose delay <= 0 and life != 0, finds the later live node with the smallest view-space z and swaps the two 0x60-byte node bodies (keeping the next links).
- [S1] The swap is a struct assignment (`NodeBlob`, 0x60 bytes) instead of three memcpy calls (target does an inline word-copy loop); `count` is unsigned (cmplw); `next` is read at loop top and reused as the scan iterator, `node = *node` at the end. 67.3 -> 96.0 -> 97.0 -> 96.7 (size now 372/372; kept the size-exact form).
  next: register assignment only (count/best swap r29/r30).

fn_80028F48 (1556 vs 1564; 67.3 -> 94.6)
- Sparkle/star billboard draw: per node, fade delay, texture/blend/z state changes only when they differ from the previous node, physics step (gravity bounce at y >= -size, spin phase wrap, alpha ramps with signed steps), and a camera-facing quad from the folded cosine table (inlined fn_800335BC / fn_800335EC) with half-size `size * 0.5`; expired nodes go onto the removed list returned through fn_80033794.
- [S1] Matrix copy as a 0x30-byte struct assignment; GX helpers for the quad (positions x+hs/y+hc, x+hc/y-hs, x-hs/y-hc, x-hc/y+hs); literal 0/1 uv; alpha steps at 0x3D/0x3E are s8; `y >= -z` bounce test; `life -= (paused == 0)`; do-while loop; `base` read inside the texture-change block; tail merged (`link = node` on every non-removal path); `count--` via ParticleGroup bitfield. **Behaviour fix:** the function returns `count == 0` (group->count after removals), not "no node alive" as the previous draft did. 67.3 -> 74.1 -> 90.3 -> 93.7 -> 94.0 -> 94.6 (kept).
  next: prologue ordering (node load before the matrix copy, removedHead/Tail init order), the clamp `a &= ~(a >> 31)` is written as a bit trick to get srawi/andc, and one `mr` copy at the loop tail; lbl_803CC654 load placement in the spin-phase wrap.

### Check-in 22: fn_80032284, fn_800330CC

fn_80032284 (616 vs 628; 69.0 -> 93.1)
- One-node spawner like fn_80032064 with a stack copy of the config (lbl_800F787C, 0x44 bytes) whose words 0/2/3/4/5 are overridden; group update fn_8002E3DC, type 7, priority 0x80 (corrected in check-in 26; was drafted as 0).
- [S1] Skeleton redraft (fn_800337CC + linkNewGroup + signed cfg words): 69.0 -> 88.3; removing the hoisted `div` local -> 93.1 (kept); a block-local `div` gave 92.6 (reverted).
  next: the recurring linkNewGroup `mr` copy (pos saved in r9) and the lbl_803CC614 load shared between the two divides in the target (ours loads twice).

fn_800330CC (492 vs 500; 71.4 -> 94.3)
- Generic spawner returning the new group: takes `count` nodes, links a type-1 group (update fn_800328E0, priority 0x80), fills texture, position/velocity copies, size params lbl_803CC6D0/6D4, owner and f2.
- [S1] Skeleton redraft 71.4 -> 94.3 (kept); local temps for the two constants did not compile in C89 position and were dropped.
  next: the linkNewGroup `mr` copy (r28) and the order of the lbl_803CC6D0/6D4 loads.

Also: added a short comment on the `a &= ~(a >> 31)` clamp in fn_80028F48 (equivalent to `if (a < 0) a = 0`).

### Check-in 23: fn_8002AC68, allocParticleEffect

allocParticleEffect (308 vs 312; 71.7 -> 98.2)
- Generic group allocator: `fn_800337CC(lbl_803CBC80, count, requireAll)` then `linkNewGroup(g, update, type, priority, kind)`. Parameters renamed from the linkNewGroup stores (header prototype updated: update, priority, kind, count, requireAll, type); callers pass the same positional values.
- [S1] Two-line redraft 71.7 -> 98.2 (kept). A void variant of linkNewGroup (`linkNewGroupVoid`) to remove the result copy gave 93.0 (reverted).
  next: only the recurring `mr r10,r12` copy of the linkNewGroup result.
  [49] (check-in 49) the target keeps the fn_800337CC buffer (lbl_803CBC80, r12) as g throughout; ours copies the inline's result into linkNewGroup's parameter (`mr r10,r12`). Call passed straight as the argument 93.70; linkNewGroupOrNull 93.70; link code written out here (no helper) 97.92 (still copies); `g = lbl_803CBC80; if (fn_800337CC(g, ...) == NULL) return NULL;` 95.71 / with linkNewGroup 90.45; result reassigned to g 98.25 -> exhausted (same family as the open linkNewGroup result copy in fn_80026998).

fn_8002AC68 (940 vs 940; 71.7 -> 95.6)
- Draws one ground-plane quad for a node (corners built from size*0.5 in x/z at y = 0, texture/TEV setup, GX_QUADS, uv from lbl_800F7860) and then steps its size and alpha; returns whether its life reached zero.
- [S1] Corners computed as `-w * scale` etc.; the vertex loop is a plain 4-iteration `for (k)` (the compiler unrolls it by two as the target does; the nested n/j loops and hand-unrolled variants gave 86.3 / 89.2); 71.7 -> 95.6 (kept). A `h` before `w` declaration order made no difference.
  next: the target loads lbl_803CC5F4/lbl_803CC5F0 first and computes the corners in a different order, hoists `item[0x4D]` into r29 (we form `lhzx`), and the magic-number pool name differs (tfd vs literal).
  [47] `s32 idx = item[0x4D];` at the declarations plus the TextureBody index form `((TextureBody*)(base + 4))[idx].unk1C` -> 99.28 objdiff (raw lhz form with the hoisted idx: 98.75; idx assigned later or at the top: same)
  [47] corner block: all x/z stores first, then the four y stores in reverse order (3,2,1,0) -> 99.51; y stores in order 0..3 99.49, chained y 99.51, y first 97.68, z before x 99.46, zyx/zxy 99.30
  [47] literal 0.0f / 0.5f instead of yOff/scale locals -> 99.53 (kept); `0.5f * w` same; `w * -0.5f` 96.97; `-(w * scale)` 97.86; w loaded before h 99.44; sweep: nothing
  remaining: float register numbering in the corner block only (target 0.5 in f5, h in f2; ours 0.5 in f2, h in f4); schedule identical.

### Check-in 24: setDaisyStarEffectTarget, fn_8002E3DC

setDaisyStarEffectTarget (124 vs 124; 76.9 -> 100.0)
- Finds the live type-0xA (Daisy star) group with findGroupAfter and, if its word at +0x40 is non-zero, copies the target position into +0x24 field by field (float loads, as the target) and writes target - current into +0x30 with PSVECSubtract. Readability pass: done (0xA stays a literal; no group-type enum exists yet, see Open questions).
- [S1] findGroupAfter(NULL, 0xA) + per-field f32 copies: 76.9 -> 100.0.

fn_8002E3DC (1100 vs 1100; 77.1 -> 89.2)
- Fade-out billboard draw: each node steps life (clamped at 0, not while paused), reduces alpha by a/b, interpolates its size, builds the four view-space corners, sets up the texture per node and draws a GX_QUADS quad; returns whether no node has life left.
- [S1] Plain 4-iteration vertex loop (compiler unrolls by two like the target), do-while node loop, `life -= (paused == 0) & (life > 0)` (branchless in the target), `alive += (life > 0)`, `scale * w` operand order, size stored from one local: 77.1 -> 78.1 -> 86.9 -> 89.2 (kept).
  next: register assignment of the hoisted constants (target scale in f29, zOff in f30, magic double in f31; ours f31/f30/f29), and the first-iteration `lbz` hoists.

### Check-in 25: fn_800339F0, fn_8002E828

fn_800339F0 (52 vs 52; 78.1 -> 100.0)
- Looks up the next group of a given type after `arg0` (the list head when arg0 is NULL): it is exactly `findGroupAfter`. Callers (ball_fielder_collision, sta_c1) pass 0 and a type id. Readability pass: done (the type argument is caller-supplied; the group-type enum question stays in Open questions).
- [S1] `return findGroupAfter((ParticleGroup*)arg0, arg1);` 78.1 -> 100.0.

fn_8002E828 (1144 vs 1144; 79.8 -> 94.7)
- Fade in/out billboard draw, sibling of fn_8002E3DC: alpha ramps up then down around life vs +0x20, size interpolated from +0x10/+0x14, view-space quad drawn per node.
- [S1] Same recipe as fn_8002E3DC: do-while, 4-iteration vertex loop, `*(s16*)(node + 0x4A) -= (paused == 0) & (life > 0)` with life re-read from the node (a local `life` kept it at 89.3), `scale * w` operand order, size as `a + (b - a) * (f32)(span - life) / (f32)span` stored once: 79.8 -> 89.3 -> 94.7 (kept). Using the constants directly instead of `scale`/`zOff` locals gave 89.1 (reverted).
  next: constant register order (target scale f31 / zero f28... ours f30/f29), node register r23 vs r24 (`mr r20`/`mr r23` copy of the corner base).

### Check-in 26: linkNewGroup result copy (shared lead a)

linkNewGroup result copy (fn_80026998, fn_80028628, spawnDaisyStarEffect, spawnPeachStarEffect, fn_8002F5F4, fn_80032064, fn_80032284, fn_800330CC, fn_8002A1CC, fn_800324EC, allocParticleEffect)
  baseline: see table (check-in 25 values)
  [1] allocParticleEffect with linkNewGroup expanded by hand (early return) -> 97.92 (was 98.25; copy moves to fn_800337CC result -> g) (reverted)
  [2] allocParticleEffect: g = lbl_803CBC80; if (fn_800337CC(g, ...) == NULL) return NULL -> 95.71; `!fn_800337CC(..)` + `lbl_803CBC80 = g->next` -> 93.57; `if ((g = ...) == NULL)` -> unchanged (reverted)
  [3] fn_800337CC single exit (`buf = NULL; else {...}`) -> fn_80026998 98.31, fn_8002955C/fn_8002C2D0 drop to 99.4 (reverted)
  [4] spawners calling allocParticleEffect (deferred-inlined) instead of fn_800337CC + linkNewGroup -> identical code (both with the helper and with the hand-expanded body: fn_80026998 98.65) (not kept)
  [5] fn_80026998: block-local `ParticleGroup* ng` for the new-group branch -> 99.57 (KEPT; register numbering now matches, one `mr r3,r8` copy of the link result remains, +4 bytes). Other bindings (g for alloc / ng for result, ng2, nested call, chain in if) -> 98.65 or 99.57.
  [6] linkNewGroup shapes, whole unit: `if (g != NULL) {...} return g;` -> 6 functions drop; `return g` instead of `return NULL` -> mixed; `if (g != NULL) {... return g;} return NULL;` -> drops; `else g = NULL` after the body -> mixed;
      `if (g == NULL) { g = NULL; } else { ...body... } return g;` -> +15.6 sum, but allocParticleEffect 98.25 -> 93.70 and fn_80026998 99.57 -> 98.65.
  [7] per-call-site sweep of [6]'s last shape (new helper linkNewGroupOrNull): KEPT at the nine sites that gain (fn_80028628 95.47->96.30, fn_8002A1CC 96.71->97.25, spawnDaisyStarEffect 83.62->94.02, spawnPeachStarEffect 95.65->96.88, fn_8002F5F4 99.07->99.53, fn_80032064 91.65->93.12, fn_80032284 93.11->95.68, fn_800324EC 85.24->85.62, fn_800330CC 94.31->97.48); neutral at every find-then-else spawner (fn_80027674, fn_8002955C, fn_8002B7F8, fn_80031CA4, fn_8002F258, fn_80030470, fn_80030D88, ...: left on linkNewGroup); worse for fn_80026998 and allocParticleEffect (left on linkNewGroup).
  finding: the copy appears when the inline's `return NULL` result temp cannot coalesce with the group variable; assigning NULL to the parameter itself in the null branch lets the result, parameter and caller variable share one register.
  **Behaviour fixes in fn_80032284** (found from the diff): the group priority is 0x80 (target `li r0,0x80; stb r0,0x16`), not 0; cfg[3] is 700000 (lis 0xb; subi 0x51a0), not 714720. fn_80032284 95.68 -> 96.8.
  next for fn_80026998: the remaining `mr r3,r8` is the early-return linkNewGroup result; allocParticleEffect: the copy is fn_800337CC's result -> g.

### Check-in 27: texture-index lookup (shared lead b)

texture-index `lhz 0x20(rX)` after `add` (ours `addi 0x20` + `lhzx`)
  baseline: see table (check-in 26 values)
  [1] fn_80026E58: `((u16*)(base + idx*0x20))[0x10]`, `base + 0x20 + idx*0x20`, `((u16*)base)[idx*0x10 + 0x10]`, `&base[idx*0x20] + 0x20`, `(idx << 5)` -> no change; `(idx + 1) * 0x20` -> -0.47 (reverted)
  [2] struct view written from the base: `&file->tex[file->tex[idx].unk1C]` with `struct { u32; TextureBody tex[]; }`, at all 17 sites -> no change anywhere (MWCC still folds the 0x20 into the index)
  [3] fn_80033B58: 0x20-byte slot struct views: `((Slot*)base)[idx + 1]`, `((Slot*)(base + idx*0x20))[1]`, `(Slot*)base + 1)[idx]`, `(&slots[idx])[1]` -> no change; **`((Slot*)(base + 0x20))[idx].index` -> 98.59 -> 99.95**. The pointer has to be offset BEFORE it is indexed.
  [4] natural spelling of [3]: `((TextureBody*)(base + 4))[idx].unk1C` (TextureBody from Unknown/sub.h is exactly the 0x20-byte record at base + 4 + n*0x20; unk1C is the redirect index). Per-site sweep, keeping `base + n * 0x20 + 0x4` for the outer address:
      KEPT at fn_80026E58 +0.42, fn_80027968 +0.16, fn_80029CC8 +0.37, fn_8002A85C +0.48, fn_8002C56C +0.23, fn_8002D82C +0.46, fn_80033B58 +1.36, fn_80033CC8 +0.75.
      Not kept (the target really uses lhzx there; verified in maybeTexOrSpriteRelated): maybeTexOrSpriteRelated -1.65, fn_80028F48 -1.13, fn_8002AC68 -0.06, fn_8002E3DC -0.44, fn_8002E828 -0.42, fn_8002ECA0 -0.39, fn_80031034 -0.25, fn_800328E0 -0.24; fn_8002F9FC +0.20 in objdiff but -0.004 in the report fuzzy value (reverted).
  [5] also writing the outer address as `&texs[texs[idx].unk1C]` -> worse at every site (reverted).
  File-level: `#include "Unknown/sub.h"` for TextureBody; the local `extern u8 g_d_GameSettings[]` clashed with the real struct declaration and was removed (the one byte read is `((u8*)&g_d_GameSettings)[0x55]`, codegen unchanged).

fn_80033B58 (368 vs 368; report 98.64 -> 100.00, objdiff 99.95: the only difference is the u8->float magic double, `tfd` in the target vs our compiler literal, which resolves once the unit owns .sdata2)
  readability pass: done. `tex` is a TextureBody* (pixels/tlut/width/height/gxFormat/tlutFormat/tlutEntries/minLOD/maxLOD/lodBias), GX arguments named (GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0/1, GX_COLOR0A0, GX_TLUT0, GX_LINEAR, GX_FALSE, GX_ANISO_1); still 99.95, no other function moved.
  note for the other draw functions: the same TextureBody/GX-enum cleanup applies to their texture blocks once each is matched.

### Check-in 29: fn_8003403C, fn_8002F9FC, and literals for the sdata2 constants (file-wide)

fn_8003403C (184 vs 184; 60.33 -> report 100.00, objdiff 99.78: the two constant loads name lbl_803CC5F0/F4 in the target and @N literals in ours)
  [1] sweep tool: do/while loop -> same
  [2] `f32 nx = -x, ny = -y` locals -> same; stores reordered with [1].x first -> 59.93; scaled locals sx/nsx/nsy/sy -> 59.93; `-x * k` operand order -> same; `-(k * x)` -> 60.00; `k`/`z` locals -> same; scaled-in-place x,y -> 59.61
  [3] **literals instead of the extern constants: 0.5f for lbl_803CC5F0 and 0.0f for lbl_803CC5F4 -> 99.78 (KEPT)**. Only one of the two -> 79.96 / 62.78. The cause is aliasing: an `extern f32` may alias the stores to lbl_80180010, so MWCC keeps its loads behind them; a literal pool constant is known read-only, and the scheduler hoists the loads and multiplies like the target.
  readability pass: done (no names available beyond the literals; lbl_80180010 is ParticleGfx.quad at lbl_8017EC00+0x1410 but the target addresses it by its own symbol).

sdata2 constants as literals (file-wide follow-up to [3])
  Values from the target object's .sdata2: 5F0 0.5f, 5F4 0.0f, 608 1.0f, 60C 360.0f, 610 -180.0f, 614 100000.0f, 618 180.0f, 61C 32767.0f, 620 100.0f, 624 -1.0f, 628 1.5707964f, 650 -0.5f, 654 2048.0f, 658 0.017453292f, 660 -0.1 (f64), 6D0 -0.4f, 6D4 -0.0001f, 6E0 1025.0 (f64); 5F8 `tfd` and 600 are the int->float magic doubles.
  Per-function sweep (all uses inside one function replaced at once): KEPT in fn_80028F48 +0.26, fn_8002AC68 +2.07, fn_8002B400 +2.03, fn_8002E3DC +2.82, fn_8002E828 +1.82, fn_8002F9FC +1.26, fn_80032064 +2.02, fn_80032284 +2.24, fn_800330CC +1.63, minigamesSetSomePointers +4.57, minigamesSetSomePointers2 +4.62.
  Not kept (worse whole and line by line): fn_8002852C -0.08, fn_8002ECA0 -0.45 (each line -0.02..-0.36), fn_8003414C -0.09 (each line -2..-3.5: this one really reads the named constants), minigamesGXStuff -0.02.
  Reverting single lines back to externs inside the kept functions: at most +0.30 (fn_80028F48 `* 0.5f` in the half-size line); not done, a mixed spelling inside one function is not plausible source.

fn_8002F9FC (956 vs 956; 85.07 -> 99.48 report / 99.39 objdiff)
  [1] redraft on the fn_8002E3DC recipe: node read at the declaration, do-while (target has no entry test), corners `scale * -w` from unscaled w/h, plain 4-iteration vertex loop (compiler unrolls it by two with a walking pointer as the target does) -> 98.32
  [2] h loaded before w -> 98.54; `idx = node[0x4D]` read right after `base` (target hoists the lbz into r22 before the null test) -> 99.18; both -> 99.39 (KEPT)
  [3] separate `i` counter for the transform loop in three declaration orders -> same; Vec* walking pointer for the transform loop -> 99.08; `lbl_80180010 + k` -> same; sweep tool (43 variants) -> nothing better
  next: only the transform loop's counter/pointer pair (target r23/r22, ours r22/r23) and the vertex loop's k/pointer pair (r4/r5 swapped).
  Same `idx` hoist probably applies to fn_8002ECA0 (its next: line notes the same lbz 0x4d hoist).

### Check-in 30: fn_8002ECA0, minigamesGXStuff, fn_800324EC

fn_8002ECA0 (1292 vs 1292; report 97.69 -> 99.86, objdiff 97.43 -> 99.60)
  [1] `idx = node[0x4D]` read right after `base` (as fn_8002F9FC) -> 98.05 (KEPT); same with the TextureBody index spelling -> 97.66 (target uses lhzx here)
  [2] sweep tool (55 variants): removedHead last + removedTail/link swapped -> 98.08 (superseded by [3])
  [3] declaration order: `node = *(u8**)(group + 0xC)` first, then link, removedHead, removedTail, alive -> 99.60 (KEPT); alive at each other position, link after the list heads, tail before head -> 98.67..99.61 (the 99.61 one differs only by a hundredth; kept the natural order)
  next: alive (target r28) and link (target r25) are swapped; nothing else.

minigamesGXStuff (924 vs 920; 86.55 -> 98.01)
  [1] both unlink loops rewritten in the pitchingMachinePitching shape (ParticleGroup fields, `found = g; g = g->next;`, prev/next re-read through found, fn_80033794(found->nodes) inlined instead of a hand-written tail walk), early return when the list is empty -> 94.91
  [2] `result` not initialised before the update call -> 96.57 (KEPT). The target has no `li` for it: when update is NULL the stale value is tested, but the following `found->update != NULL` check then fails anyway, so the behaviour is the same as the game.
  [3] `found = g` at the top of the second loop body -> 98.01 (KEPT); empty-if `(result = ...)` form, `if (update && (result = ...))` with found in both arms, `g = found->next` -> 96.57..97.48
  next: target keeps `found` in r31 in both loops and emits `mr. r30,r3; beq` (a test of the call result that branches to the next instruction); ours copies g before the call (r29) and keeps the first loop's found in r7.
  [48] `found = g` only when the update call returns non-zero (inside the `update != NULL` block, after the call), not at the top of the loop -> 100 (matched; `(result = ...) != FALSE` inline, `update && (result = ...)`, truth test: all 100). This is the game's own flow: a stale result with a NULL update reuses the previous found, whose update is already NULL, so nothing is unlinked.
  readability pass: done (GX setup arguments named from GXEnum.h: vertex desc/format, channel, texgen, cull, texture, TEV stage 0, GX_PNMTX0; result uses FALSE). Left alone: the 4x4 texture size and the lod/aniso 0.

fn_800324EC (1012 vs 960; 85.62, unchanged)
  Target keeps two dead stores that ours drops: the camera translation Vec (stfs to 0x8..0x10, the slot shared with the block-scoped pos2) and a non-volatile 32-word colour array filled by a loop that MWCC unrolled as 31 stores plus a one-iteration remainder (unsigned compare, remainder reloads colors[0] from the stack).
  [1] inline helpers getMtxTrans(Mtx, Vec*) / fillWords(u32*, value, count) -> 85.62 / 78.98; non-volatile array alone -> 68.39 (stores removed); u32 index -> 67.86
  [2] `volatile Vec cam` -> 85.42; `Vec* c = &cam` stores -> 68.39 (non-vol) / 85.62 (vol); empty static inline taking (&cam, colors) at the fill or at the end -> 68.39
  [3] fill loop forms on a non-volatile array: `u32* p = colors; p[i] = color` -> 85.62 (stores kept, = volatile codegen); same with u32 i -> 78.98; `colors[0] = color; for (i = 1; ...) colors[i] = colors[0]` -> 85.07 (closest shape: 30 unrolled + remainder reloading colors[0], but an entry test and cmpwi remain); u32 i -> 85.30; i from 0 -> 73.6 / 74.34
  status: exhausted (unresolved) as of check-in 31; re-open only with a new idea for why the target keeps the two dead store blocks.
  next: the remainder loop reading colors[0] and a trip count of 32 suggest `colors[i] = colors[0]` over i = 0..31 with colors[0] set in a way MWCC does not treat as a known constant; the cam stores suggest cam's address is taken somewhere the optimiser cannot see through. Unresolved.

docs/matching_notes.md: added "A named float constant written as `extern f32` can alias stores; a literal cannot" (from check-in 29).

### Check-in 31: freeParticleEffect, fn_80027918

freeParticleEffect (140 vs 140; 86.57 -> 100.0)
  [1] written as the pitchingMachinePitching unlink body on a ParticleGroup*: early return when update is NULL, prev/next unlinked by re-reading through g, update cleared, fn_80033794(g->nodes) (inlined, as in the target), group pushed onto lbl_803CBC80 -> 100.0 (an `if (update != NULL) {...}` wrapper also gives 100; kept the early return). No other function moved.
  readability pass: done (no literals left; ParticleGroup fields throughout).
  name: PROPOSED freeParticleEffect (high: the body releases a group's nodes and the group itself, and both callers pair it with allocParticleEffect: sta_c2.c frees obj->effect then sets it NULL and later re-allocates it with allocParticleEffect; sta_c5.c frees cannon->emitter). The rename across symbols.txt, the header and the three .c files was blocked by the session's permission check, so it is not applied.

fn_80027918 (80 vs 72; 87.50, exhausted)
  The target keeps two copies the compiler coalesces for us: the inline's cursor lives in r4 (`mr r4,r3` on entry) and the result is copied back to g in r3 (`mr r3,r4`) before the loop test.
  [1] calling fn_800339F0((int)g, id) (deferred-inlined real function) with ParticleGroup*, void* and int loop variables -> 87.50 / 87.50 / 84.75
  [2] helper shapes: separate `g = after` local -> same; separate result local -> same; `return g` inside the loop / `return NULL` -> 77.00; ternary initial cursor (two spellings) -> 82.00
  [3] outer loop shapes: two-call for loop -> 24.2; do/while with inner test -> 60.75; while(TRUE)/break -> 56.0; separate `next` variable -> same; goto-entered do/while with a hand-expanded cursor -> same; hand-expanded while(TRUE) -> 56.0; u8 copy of id -> same
  [4] sweep tool -> nothing
  Unresolved: no spelling found that keeps the cursor and g in different registers.

fn_800328E0 (check-in 32; 2028 vs 2028)
  baseline: 88.88 report / 89.0 objdiff
  [1] "std" corner block: `w`/`h` locals loaded from node+0x38/0x3C, `quad[k].x = 0.5f * -w` etc. with z = 0.0f literals -> 89.30 (kept)
  [2] w/h load order, `gfx->quad[...]` stores directly, quad assignment moved later -> 89.30 / 88.98 / 89.30 (reverted)
  [3] `u8* node = *(u8**)(group + 0xC);` as the first declaration (initialised there) -> 90.52 (kept); alive initialised there too -> same; z stores first -> 90.33
  [4] quad pointer: initialised at its declaration, first store via gfx->quad then quad, `qp = quad` before the loop, quad initialised after node in the declarations -> all 90.52 (no change)
  [5] match_sweep: `u32 i`, `int c`, `v.y = v.y + K` instead of `+=` -> 91.35 objdiff / 92.26 report (kept; i only counts 0..3/0..2, same behaviour)
  remaining: the target stores corners 1..3 through a second pointer r29 = quad base (r30+0x1410) and orders the stores z0, z1, [1].x, [2].x, [0].x...; register numbering (node r27 vs ours r29, loop pointer r24 vs r26, counter r28 vs r24).
  next: find what makes the target materialise the r30+0x1410 base in its own register (a struct-typed local for the quad buffer, or the quad block as an inline helper taking the Vec*).

setPeachStarEffectTarget (check-in 32; 124 vs 124)
  baseline: 88.23
  [1] `effect = findGroupAfter(NULL, 9)` and two memcpy of sizeof(Vec) (old target to +0x24, new to +0x18) inside `if (effect != NULL)` -> 100% (matched)
  readability pass: done; +0x18/+0x24 stay raw offsets because the group's payload layout is type-specific (no struct for the type-9 group yet).

fn_8002852C (check-in 33; 252 vs 252)
  baseline: 89.00 objdiff / 89.08 report
  [1] `if (--item[0x23] == 0)` instead of a `remaining` local -> 89.32
  [2] no `idx` local for the GameSettings byte -> 89.32 alone, 89.63 with [1]
  [3] store order: out[0x1D] = 9 first, out[0x19] before out[0x18] (the target's scheduler keeps the source order) -> 99.37 alone, 99.68 with [1]
  [4] all three together -> 100% (matched)
  readability pass: done. lbl_803C5090 is the fog/lighting block rep_0610.c views as a local `DbgFog` struct; no shared header type exists, so the +0x14/+0x17..+0x1D offsets and the values 0x1C0 and 9 stay raw (enum-shaped, no enum known).

fn_800297F0 (check-in 33; 1240 vs 1240)
  baseline: 87.98 objdiff / 88.09 report
  [1] declaration order of the float locals (target-register order, reversed, gap last) -> 87.75 / 87.93 / 87.98 (reverted)
  [2] fnmsubs operand order via `0.5f * h`, b14 as `(c[14] - 1 + b12)` / `(b12 - 1 + c[14])` -> no change
  [3] prologue statement order: rot first -> 87.83; node assigned after the conversions instead of at its declaration -> 90.37 (kept)
  [4] else branch: compute step first, then pitch/yaw, pitchRange before yawRange -> 91.53 (kept); chained assignments -> 90.03
  [5] drop the nextPitch local (pitch + pitchRange written twice; the compiler CSEs it) and `u8 b12` -> 92.06 (kept); b12 type alone 91.95, int decl order 91.57
  [6] match_sweep: yaw declared first, pitch/pitchRange and b12/b14 declaration swaps -> 92.62 (kept)
  [7] gap computed after the other conversions -> 98.77; gap declared after rotRange and unused speedLo/speedRange removed -> 98.89 (kept)
  [8] b14 = (b12 + c[14] - 1) / c[14] -> 99.58 (kept); `/ 2.0f` for the half height gives the target's fnmsubs operand order (same value as * 0.5f) -> 99.61 (kept)
  [9] permutations of the size/height/rot/lifeRange/gap groups: lifeRange first -> 99.81 objdiff, 100% report (kept; the rest are pool-name relocations)
  readability pass: done. cfg is a raw s32 array (no config struct yet); b12/b14 names left as is (fields node+0x40/0x3F, meaning unknown).

fn_80031F34 (check-in 34; 260 vs 260; shared with fn_8002B014, which inlines it twice)
  baseline: 90.91 (fn_8002B014 91.77)
  [1] function-scope locals, separate `n = count` copy for the relink loop, result written back into head -> 91.60 (fn_8002B014 95.10)
  [2] body moved into `static inline sortNodesByDepth(head, count)` with fn_80031F34 as a one-line wrapper (the target's extra count copy and frame come from the inline's parameter copies) -> 94.69 (fn_8002B014 95.46) (kept); same wrapper around the old body -> 91.68
  [3] declaration order in the helper: n, buf, cursor, node, i, p, tmp -> 96.92 (kept); eight other orders 93.2..96.2
  [4] allocation argument spellings (<< 4, u32, n * 16, cast) -> no change; node before the allocation -> 90.62
  [5] guard shapes: `if (n != 0)` 94.75; i = 0 inside 93.85; u32 count 93.91; n = count inside the if 96.00 (fn_8002B014 96.49); early return 97.38 but fn_8002B014 94.48 and a bne/b branch layout; if/else, return inside the if, for-loop walk, result temp in the wrapper -> no gain
  remaining: the target schedules `li r3,0x20` before `slwi r4,count,4` for the allocation; in fn_8002B014 the target re-tests count inside the inline (cmpwi) and copies n after that test.
  next: a guard shape that keeps the redundant inner count test in fn_8002B014 (target) without the early-return branch layout.

fn_80029CC8 (check-in 34; 1284 vs 1284)
  baseline: 91.03 report / 90.6 objdiff
  [1] BEHAVIOUR FIX: the S1 draft read an uninitialised stack `depth`; the target loads 0x24(r1), which is p.z (p is the PSMTXMultVec output at 0x1c). proj = eye.xy * p.z / eye.z, proj.z = p.z -> 92.92 (kept)
  [2] match_sweep -> base/tex swap only (+0.06, not kept)
  [3] local declaration orders (reversed, texObj after proj, first-use order, tlut first) -> 92.88..92.92; stack layout does not follow declarations
  [4] corners as `Vec quad[4]` instead of c0..c3 -> 96.35 (kept: the target keeps &quad[1..3] in registers like an array)
  [5] proj/perp/quad/p block-scoped inside the eye.z test; texObj/tlutObj block-scoped in the texture branch -> no change
  [6] proj.z = 0 first -> 96.21; chained zero stores -> same
  [7] `scaleA / 2.0f` -> 96.38 objdiff (kept)
  remaining: stack layout (target texObj at 0x34 before proj 0x54/perp 0x60; ours proj 0x34, perp 0x40, texObj 0x4c), the target also keeps &perp in a register, and register numbering follows from that.
  [51] (check-in 51) layout now: target texObj 0x34, proj 0x54, perp 0x60, quad 0x6c (proj/perp/quad contiguous, &perp held in r31); ours proj 0x34, texObj 0x40, perp 0x60, quad 0x6c (&quad[0] held in r31). texObj/proj declaration swaps and moves (6 variants): 98.40-98.44 (inert); proj as the first member of the corners struct 97.38; `proj.z = 0` before the perp stores (the target's store order) 98.30; a `Vec* perp = &corners.perp` pointer: same -> exhausted.

fn_8002F1AC (check-in 35; 172 vs 172)
  baseline: 91.05
  [1] the type-6 lookup is the findGroupAfter(NULL, 6) inline (target starts the cursor at the list head and compares the u8 type unsigned), and the body sits under `if (effect != NULL && lbl_80366158[0x28] == 0)` so both failures share the final `return FALSE` -> 100% (matched); with the guard as an early return -> 95.00
  readability pass: done. lbl_80366158 is a MemoryStack (rep_7BA0.c); byte +0x28 has no named field, left raw.

fn_8002A85C (check-in 35; 1036 vs 1036)
  baseline: 90.57 objdiff / 91.07 report
  [1] quad pointer assigned after the w/h loads instead of at its declaration -> 92.00; vertex loop walks `quad` itself (quad += 2) instead of a qp copy -> 93.02; both -> 94.12 (kept)
  [2] h loaded before w, h/w declaration order, quad assigned first, `-w * 0.5f`, a `half` local, pre-halved w/h -> 94.02..94.12 (no gain)
  [3] i/qp declaration order and loop-init order -> 93.80 / same
  [4] alpha update before the y adjustment in both branches -> 97.21 (kept); `/ 2.0f` for the y adjustment -> 97.44 objdiff (kept); `0.5f * x` -> same
  [5] match_sweep -> nothing
  remaining: float register numbering in the quad block (target: h in f5, w in f4, 0.5 in f3; ours w f5, h f6, 0.5 f2), the MultVec loop's i/qp registers (target i r28, qp r27; ours swapped), and the vertex loop's k register (r7 vs r8) with an item-z/quad-z load swap.
  [47] MultVec loop indexed (`PSMTXMultVec(mtx, &quad[i], &quad[i])`, qp local dropped) -> 98.27 objdiff / 98.77 report (kept); qp set before the loop 97.44; pointer-bound loop 95.80; h loaded first with either loop 97.39 / 98.22
  [47] vertex loop through a separate pointer or indexed by k / i*2+j: 94.44-96.02. Sweep: nothing
  remaining: quad base lives in r28 and is copied to r31 (target keeps it in r31 and the strength-reduced pointer in r27), float numbering in the quad block, k register.

fn_8002E3DC (check-in 36; 1100 vs 1100)
  baseline: 92.05 objdiff / 92.12 report
  [1] the size fraction re-reads *(s16*)(node + 0x4A) after the store instead of using `life` -> 94.28; h loaded before w -> 92.24 alone; idx = node[0x4D] read right after base -> 92.92 alone; all three -> 95.35 (kept)
  [2] match_sweep: alive declared first -> 95.82 (kept)
  [3] `life -= (life > 0) & (paused == 0)` (operand order of the and) -> 97.25 (kept)
  [4] size interpolation as one expression (no `t` temporary) or with the difference computed first -> 98.98 objdiff (kept the single expression); t * diff -> same as before
  [5] six declaration permutations of alive/node/base/tex/k/idx -> 98.33..98.98; separate counter for the MultVec loop, pointer-walk MultVec loop, idx folded into k -> 98.64..98.98
  remaining: register numbering only (target group r21, alive r22, vertex pointer r24, k/idx/tex share r25, MultVec pointer r20).

fn_800328E0 (check-in 36)
  baseline: 91.35 objdiff / 92.26 report
  [1] corner block as `static inline setQuadCorners(Vec* quad, f32 w, f32 h)` (called with quad or gfx->quad) -> 91.38; helper taking node -> 91.33 (not kept, gain too small to justify)
  [2] `s32 i` (target compares signed) -> 91.09; node loaded after the quad assignment -> 89.76..89.87; quad initialised at its declaration -> no change
  note: the sweep's `u32 i` from check-in 32 is still in place; the target's cmpwi says the original was signed, so revisit it once the quad-pointer problem is solved.
  remaining: same as check-in 32 (corner stores through a second base register r29 = gfx+0x1410, store order, node/quad/loop register numbering).
  status: exhausted (unresolved) as of check-in 36. `u32 i` (from the check-in 32 sweep) is probably not the original spelling: the target compares the counter signed (cmpwi); it behaves the same (0..3) and is kept only because it scores higher.

maybeTexOrSpriteRelated (check-in 37; target 1436, ours 1432)
  baseline: 93.35 report / 92.96 objdiff
  [0] moved the static inline sortNodesByDepth above this function (codegen-neutral for fn_80031F34/fn_8002B014)
  [1] the z-sort block replaced by sortNodesByDepth / fn_80031F34 calls -> 92.57 / 92.04 / 91.79 (reverted: the target has no inner count re-test or count copy here, so this one is written out)
  [2] w/h locals for the corners and a qp pointer for the MultVec loop -> 94.33 (kept)
  [3] per-iteration `q = gfx->quad` used by the MultVec loop and walked by the vertex loop (q++) -> 96.52 (kept); with h loaded first or corners via gfx->quad -> 96.49 / same; corners via q, quad removed -> same; quad assigned inside the loop -> 95.83
  remaining: the target keeps quad (r30, set before the loop) and q (r29, per node) in separate registers, writes [0].x through gfx+0x1410 directly, and has an extra saved register plus 0x10 more frame (sort tmp at 0x1c vs ours 0x10); ours folds the corner stores to gfx+offset.

spawnDaisyStarEffect (check-in 37; 2528 vs 2528)
  baseline: 94.09 report / 94.02 objdiff
  [1] match_sweep: velRange, velLo and scaleLo declared first, `sign` declared last -> 98.63 objdiff / 98.70 report (kept); second sweep round -> nothing
  remaining: two groups of four float locals take each other's callee-saved registers (target f25..f22 for the later conversions, f21..f18 for the earlier ones), a few stack spill slots shifted, and lo/range/lifeRange integer registers.
  [50] (check-in 50) spawnPeachStarEffect's wins carried over: cs/sn locals for the two lookups before the radius stores -> 98.97; radius as `1.4142135f * ((lo + range * rand / 32767) / 2.0f)` -> 98.99; ranges computed from the lo locals (`lifeRange = c[10] - lifeLo`, `delayRange = c[12] - delayLo`) -> 99.09 objdiff / 99.15 report (kept). Angle as `2048 * (val / 360) + 0.5` 98.07. Float declarations: whole list reversed and each group moved first/last (19 variants): all 98.65 (inert); 24 orders of the life/delay declarations: inert; statement orders of the life/delay block 98.97-98.99; sweep round: nothing.
  remaining: integer register numbering for lifeLo/lifeRange/delayLo (target r28/r27/r26, ours r30/r26/r29), float callee-saved groups, spill slot order.

fn_80026E58 (check-in 38; 1192 vs 1192)
  baseline: 94.38 report / 93.94 objdiff
  [1] match_sweep -> nothing
  [2] corner coordinates in x/y locals before GXPosition3f32 -> 97.70; one `size` load for all four vertices -> 93.46
  [3] the size read straight from node+0x18 inside each GXPosition3f32 argument (no `size` local; the target loads x and y and both sizes before the first FIFO store) -> 100% in the report (kept); objdiff shows only the identity-matrix rodata label (@274 vs lbl_800E685C)
  readability pass: partial; GX call arguments are still literals (fn_80033B58 shows the enum form) -- convert them in a file-wide GX enum pass.

fn_80027968 (check-in 38; target 3012, ours 3052)
  baseline: 94.26 report / 93.82 objdiff
  [1] match_sweep -> nothing (ident/gfx folds fail to build)
  [2] final quad: half read straight into the vertices -> 87.09; no second half computation -> 91.71
  [3] the history hop count: the target divides unsigned with a real divwu (li r0,7) and runs the hop loop without a zero pre-test, then q += hops * -7. Tried u32 hops with an up-counting loop -> 92.65 (emits mulhwu and a guarded loop), u32 hops with the down-counting loop -> same as base, u32 q -> 92.01, hops computed inside the q >= 7 test -> 92.46 (all reverted)
  remaining: the 40-byte excess sits in the prologue (target keeps gfx in r27 and the ident rodata base in r20, one fewer saved register, 0x10 smaller frame), in the hop loop (divwu form), and in pointer copies for the pts/colors/widths walk (target addi r25/r29 from gfx+0x90, ours mr from a copy).
  next: find what makes MWCC emit divwu for a constant 7 (a non-constant divisor such as a struct field or a static), and the gfx+0x90 pointer form.

particleGroupTypeExists (check-in 39; 60 vs 60)
  baseline: 94.67
  [1] walk ParticleGroup->next and compare g->type == id (the u8 type field gives the target's unsigned compare against the id copy) -> 100% (matched); findGroupAfter(NULL, id) != NULL -> 57.67; while ((g = g->next) != NULL) form -> 79.67; raw bytes with u32 casts -> 98.00
  readability pass: done (ParticleGroup fields replace the raw +0x4/+0x17 offsets).
  name: it answers "is any group of this type active"; a name such as particleGroupTypeExists would fit, but no caller or string evidence beyond the body, so left as particleGroupTypeExists (medium, proposed only).

fn_80028F48 (check-in 39; target 1556, ours 1564)
  baseline: 94.99 report / 94.84 objdiff
  [1] node initialised at its declaration -> 95.54; removedHead/removedTail set after link instead of at their declarations -> 97.06; texture index held in an idx local before the prevTex compare -> 97.12 (all kept)
  [2] match_sweep: node and tlutObj declared last, prevTex initialised after the declarations -> 97.39 (kept)
  [3] removedTail cleared before removedHead -> 97.42 (kept); chained -> same
  note: no per-vertex size read here (the vertex block uses precomputed hs/hc from the sin/cos table), so the fn_80026E58 finding does not apply.
  remaining: node register numbering (target r27, ours r24) and an extra `mr` for link = node in the delay branch (8 bytes); the a/clamp block register order.
  [46] min/width config-pair recipe: not applicable (draw/update routine, no config pairs)
  [46] single `link = node;` at the loop bottom with `continue` after the removal (target threads the delay branch, the life <= 0 branch and the not-removed path into one `mr` block) -> 98.19 objdiff, size 1552 vs 1556
  [46] alpha block: truth test on the step (`(s8)node[0x3D] &&`) -> 98.29; clamp written `node[0x37] = a & ~(a >> 31)` -> +0.02; step read through `*(s8*)(node + 0x3D)` in both the test and the add (target extsb. on the test and a second extsb on the add, not CSE'd) -> 98.59, 1556/1556. Tried and no gain: add operand swap, `(s32)(s8)` cast, `if (a < 0) a = 0` clamp (97.88)
  [46] half-size kept in hc: `hc = size * 0.5f; hs = hc * sin; hc = hc * cos` -> 98.62 (no `half` local); half-first/angle-first order, operand swaps, no-local form (96.16) no gain
  [46] fn_800335BC body rewritten `if (angle < 0) angle = -angle; idx = angle & 0x7FF;` (no sign local): helper itself 99.17 -> 100, fn_80028F48 98.87 objdiff / 99.02 report, fn_8002C56C 98.01 -> 98.21. `(sign ^ idx)` order 98.65; `if (idx < 0)` on a copy dropped the helper to 81.67; __abs 95.00. Same rewrite of fn_800335EC: worse (98.80), not kept
  [46] sweep (85 variants) and node/prev*/tex init order (6 variants): no gain
  remaining: node in r24 vs target r27, prevTex r27 vs r24 (pure swap).

fn_80032064 (check-in 40; 544 vs 544)
  baseline: 95.22
  [1] the real signature has a second argument: the caller in File_0x80062be4.c passes a params record, and the target never writes r4 before `bl fn_8002A1CC`, so the incoming params is passed straight through (behaviour fix: our draft passed lbl_800F787C there). Unused param only -> 95.15; params passed to fn_8002A1CC and the duplicate cfg pointer dropped -> 99.19 (kept)
  [2] c[5] read once for life and the 0x1C word: chained `*(s32*)(node + 0x1C) = node->life = c[5]` -> 99.93 (kept; same as an s16 temp); remaining difference is the sdata2 pool names only, 100% in the report (matched)
  readability pass: done (life, sizeX, sizeY, texIndex fields replace raw offsets). Left alone: the s32 words at +0x18/+0x1C/+0x20 and the f32 at +0x10/+0x14 overlay vel/acc for this effect type; -0x100 at +0x40 is RGBA 0xFFFFFF00 (white, alpha 0). The parameter is typed u8* to match fn_8002A1CC; the caller declares it ParticleBurstParams*.

fn_8002B014 (check-in 40; 1004 vs 1004)
  baseline: 95.46 (996 bytes)
  [1] u32 count (u16 also the same): the outer test becomes an unsigned compare so MWCC no longer folds it into the inline's signed count test; both tests are now emitted as in the target -> 97.05, size now 1004 (kept)
  [2] list B removed list cleared as `removedHead = removedTail = NULL` -> 98.19 (kept); reversed chain 98.17; swapped separate statements 97.15; list A: swapped 97.09, chained 98.11, reversed chain same (not kept)
  [3] sortNodesByDepth: `n = count` inside the if -> fn_8002B014 99.42 but fn_80031F34 96.92 -> 96.00 (reverted: regresses the stand-alone); if ((n = count) != 0) and n != 0 test -> 97.89 / F34 94.75; n initialised at its declaration or after i -> same; i = 0 inside the if -> 97.66 / F34 93.85
  [4] list B statement order: link before the store, removed clear before link -> same; removed clear before the call -> 94.73; link before the call -> 96.15; passing count to the call -> 98.01
  [5] match_sweep: nothing improved
  remaining: the inline's `mr n, count` comes before the test where the target puts it after (the stand-alone fn_80031F34 wants it before); list A removedHead/removedTail and list B link/removedTail register swaps.
  next: decide the fn_80031F34 / fn_8002B014 trade (net +12 bytes for B014 against -2.4 for F34), or find a spelling that gives the stand-alone its early copy and the inlined copies the late one; a shared static inline for the two near-identical list loops (callback and count decrement as the differences) is untried.

minigamesSetSomePointers / minigamesSetSomePointers2 (check-in 41; 780 vs 780, 772 vs 772)
  baseline: 95.60 / 96.49 report (95.55 / 96.44 objdiff); both 16 bytes short
  [1] `pi` is not an extern: 0x803CC6D8 sits inside this unit's .sdata2 and holds 0x400921FB54524550 = 3.141592654 (not M_PI). A literal 3.141592654 lets MWCC keep it in f29 across the cos loop (the extern forced a reload per iteration) -> 98.76 / 99.68; cos loop bound `i < 0x401` instead of `<= 0x400` -> 98.79 / 99.72 (both kept; extern f64 pi removed)
  [2] the two bodies are identical apart from fn1's leading `lbl_803CBC78 = 1`, and each kept one loop's register swap, so tried static inline helpers: whole body in one helper -> 99.72 / 98.78 (swaps the problem); three helpers (node pool, group pool, cos table) in both -> 99.95 / 99.02; cos only in both -> 99.03 / 99.95; node pool only -> 99.72 / 98.78; fn1 three helpers + fn2 cos only -> 99.95 / 99.95; fn2 with group+cos helpers and the node loop written out -> 99.95 / 99.95 (kept: initNodePool/initGroupPool/initCosTable). Remaining objdiff difference is the pool names (pi, lbl_803CC6E0) only -> 100% in the report (matched)
  note: fn2 inlining initNodePool always costs it the first-loop register order, so fn2 writes that loop out; the original factoring is not certain.
  readability pass: done. lbl_803CBC78 holds only 0/1 (set TRUE here, cleared, tested != 0 in minigamesGXStuff, which then frees every group), retyped `E(u8, BOOL)` with TRUE/FALSE (minigamesGXStuff unchanged at 98.0). Left alone: 0x13FF/0xF pool counts and 0x60 node size (no named constants exist), 1025.0 table scale.

fn_8003414C (check-in 41; 212 vs 212)
  baseline: 96.25 report / 93.79 objdiff
  [1] translation zeros reversed, chained, MtxPtr m with chained m[i][3] -> all same (store order follows scheduling)
  [2] q++ pointer walk in the transform loop -> 92.00; q initialised at its declaration -> 88.51; m at its declaration -> same; q before m -> same; m stores after the quad -> 93.02
  [3] inline helpers: clearTranslation(Mtx), setUnitQuad(Vec*) -> same (flattened); multVecArray(Mtx m, Vec* v, s32 n) for the transform loop -> 94.55, report 97.0 (kept; walking or indexed body the same); setQuad/initQuad helpers with lo/hi/z params -> 92.94; lo/hi/z locals -> 93.42
  [4] match_sweep: nothing improved
  remaining: target materialises viewA in r3 for the three translation stores and runs the quad stores off r29 (the loop pointer), first store off r31; ours folds every store to r31+offset.
  next: an inline that takes the matrix and returns or keeps it in a register (e.g. a copy-and-clear helper wrapping PSMTXCopy + the three zeros).

fn_8002B014 lead (from check-in 40, coordinator): try one shared static inline for the two near-identical list loops (callback and count decrement as the differences). Do not apply the sortNodesByDepth `n` trade.

fn_80030D88 (check-in 42; 684 vs 684)
  baseline: 96.35 (objdiff 96.35)
  [1] id parameter is s32, not u8: the target re-truncates it (clrlwi) before the bitfield store in the inlined linkNewGroup, and every external caller (pitcher_fire_effect.c, debug rep_0610.c / rep_7A28.c) declares it int -> 98.80 (kept; prototype and definition)
  [2] Vec* pos/dir parameters with the call in fn_80027968 passing &tmp/&eye uncast -> fn_80030D88 unchanged, fn_80027968 93.84 -> 93.73 (reverted); passing the anim local there -> 93.43 (reverted). The s32 arg0/arg1 spelling stays for fn_80027968's sake.
  [3] cfg local -> same; count local -> 96.64, with count at the call -> 97.22; `!(count > 0)` -> same; Vec* locals from the s32 args -> 98.74; match_sweep -> nothing
  remaining: one `mr r5,r4` (arg1 copy) scheduled after the count load instead of before.
  [51] (check-in 51) count guard as an enclosing `if (count > 0) { ... }` or `if (!(count <= 0))` instead of the early return: same; Vec* pos/dir locals from the args 98.74 -> exhausted. The target copies arg2 to r7 and loads the count through the copy; ours loads through the incoming r5 and moves the arg1 copy after it (pure schedule).

fn_80028628 (check-in 42; 2336 vs 2336, was 2320)
  baseline: 96.33 objdiff / 96.58 report
  [1] `*(s16*)(node + 0x52) = (s16)(100.0f * speed)`: the target keeps the fctiwz result in f26 and moves it per node -> 98.36 (kept; brought the size up)
  [2] `(c7 + c8 - 1) / c8` -> 96.70 alone (kept); (c8 + c7 - 1) 96.66; (c7 - 1 + c8) 96.32. g+0x4C/+0x4D chain written as `4C = 4D = c` -> same (kept for the store order)
  [3] lbl_803CBC70 retyped u8* (the target compares it unsigned; it holds the drawing item) with NULL in fn_8002852C -> 98.83 (kept; fn_8002852C still 100)
  [4] axis.z = 0 after the ratio computation -> 99.19 (kept); ratio first -> 96.02
  [5] fcmpu operand order: `0.0f != PSVECMag(...)`, an f32 mag local and `!(... == 0.0f)` all leave the literal first; the truth tests `if (PSVECMag(&side))` / `!PSVECMag(&axis)` give the target's order -> 99.22 (kept; docs/matching_notes.md has this note). Same pattern still open in fn_8002FDB8 (against f23) and fn_800332B8.
  [6] match_sweep: `s32 i` before `s32 cnt` -> 99.25 (kept by hand)
  remaining: register swap in the rec/ids loads of the side.x/y/z computation, and the cnt register / one lwz scheduled differently around the sub-node loop.

fn_8002E828 (check-in 42; 1144 vs 1144)
  baseline: 96.52 objdiff / 96.63 report
  [1] fn_8002E3DC's recipes: decrement written `(life > 0) & (paused == 0)` -> 97.45; alive declared first -> 97.08; idx = node[0x4D] after base -> 97.45; h loaded before w -> 96.61; combined, plus the unused `Mtx identity` local removed (neutral) -> 98.97 (kept)
  [2] match_sweep: nothing; separate j for the vertex loop and idx before k -> same; `-w * scale` operand order -> 98.60
  remaining: alive / k / idx register numbering (target alive r22, k and idx share r25) and the vertex loop counter r4 vs r5.
  [51] (check-in 51) declarations: alive after idx 98.46, k/idx before alive 98.20 (alive first stays best); literal 0.5f/0.0f instead of the scale/zOff locals and operand swaps: same; w loaded before h 98.88; z stores first 98.52; MultVec loop through a qp pointer 98.44, separate j: same -> exhausted.

fn_80033620 (check-in 43; 372 vs 372)
  baseline: 96.67
  [1] best = NULL after the first PSMTXMultVec and bestZ (the target clears it after the call) -> 99.41 (kept; before bestZ the same; best declared inside the block 99.41; best declared first 96.24)
  [2] declarations node, best, count (best between node and count) -> 100% (matched); count first 98.76; count assigned after the declarations, best declared last in the block -> same 99.41
  final source: `u8* node = *(u8**)(base + 0xC); u8* best; u32 count = 0;` and in the block `PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &tmp); bestZ = tmp.z; best = NULL;`
  readability pass: done (ParticleGroup* parameter, ParticleNode* locals with next/delay/life/pos; NodeBlob stays for the 0x60-byte swap since ParticleNode is only declared to 0x58). Still 100%.

fn_80029CC8 (check-in 43; 1284 vs 1284)
  baseline: 96.39 objdiff / 96.80 report
  [1] stack layout: the target's frame is tlutObj 0x10, p 0x1c, eye 0x28, texObj 0x34, proj 0x54, perp 0x60, quad 0x6c..0x9c, and it keeps &perp in r31 with &quad[1..3] in r30..r28, i.e. perp and quad are one object. perp + quad as `Vec v[5]` -> 98.44; as `struct { Vec perp; Vec quad[4]; } corners` -> 98.44 (kept, readable); proj also inside (v[6] / struct with proj first) -> 97.38
  [2] proj declaration first / after texObj / after eye / last / block-scoped -> 98.40..98.44 (proj still lands below texObj)
  [3] texture setup as a static inline helper with its own texObj/tlutObj/tex locals -> 98.06 (reverted)
  remaining: proj allocated at 0x34 and texObj at 0x40 (target texObj 0x34, proj 0x54); register numbering follows.

fn_80031034 (check-in 43; target 1936, ours 1932)
  baseline: 96.32 objdiff / 96.84 report
  [1] the written-out depth sort replaced by sortNodesByDepth with the view matrix as a parameter (`Mtx m`; fn_80031F34 passes lbl_8017FFE0, this function gfx->viewB) -> 97.17 (kept; fn_80031F34, fn_8002B014 and maybeTexOrSpriteRelated unchanged). Count passed through a local -> 96.87
  [2] unused locals (count, j, tail) removed -> same (kept); the quad transform loop through multVecArray (helper moved above) -> 96.82 (reverted)
  [3] sort result in a separate head local (copied before or after the relink setup) -> same; store to the group then reload -> 96.28
  [4] match_sweep: base/tex declaration swap -> 97.36 (kept by hand)
  remaining: the inline's count register (target r22), node copied into r17 after the sort (`mr r17, r26`) where ours walks in r23, quad base r21 vs r17 and the first quad store off r24; size 4 bytes short.
  [47] the 4 missing bytes: the target computes the half-size into a temporary, copies it (`fmr`) and negates from the temporary. Written as one ternary (`off = (x*x > y*y) ? s*x/2 : s*y/2; if (off > 0) off = -off;`) -> 97.60 objdiff, 1936/1936. With a t local: `off = t; if (t > 0) off = -t;` same 97.60; `off = (t > 0) ? -t : t` and if/else 96.16
  [47] removedTail cleared before removedHead -> 97.62 (kept; chained same); quad/link assignment order moved 97.38
  [47] stack layout (target low to high: tlutObj, sort temp, shift, half, texObj; ours temp, half, shift, tlutObj): all 24 orders of the four declarations 97.34-97.36; shift filled before half 96.31; tlutObj scoped to its block 97.34. Not solved.
  [47] TextureBody index form at this site: 97.11 (worse; checked at all eight raw-form sites, every one loses)
  remaining: stack layout above, node r17 vs r23 after the sort, quad base folding (first store off gfx + 0x1410).

fn_80031F34 / fn_8002B014 trade (check-in 44, rechecked with the Mtx parameter)
  `n = count` inside the if: fn_8002B014 98.19 -> 99.42, fn_80031F34 96.92 -> 96.00, fn_80031034 and maybeTexOrSpriteRelated unchanged. Same trade as check-in 40; not applied.

fn_8002B014 (check-in 49) -> exhausted
  shared-inline lead: does not apply. List A decrements the 12-bit count bitfield at +0x14 (lhz/rlwimi/sth) and calls fn_8002AC68; list B decrements the u16 at +0x1C and calls fn_8002A85C; both calls are direct `bl`, so the loops are two copies of the code, not one inline with parameters. The only shared code is the inlined depth sort (fn_80031F34), already shared.
  [49] removed-list init order in list A (tail first 98.11, chained 98.11, `removedTail = removedHead = NULL` 98.19); list B as two statements 97.05 / tail first 97.15; count local passed to the sort instead of the re-read (A 97.93, B 98.01); list B's link/removed as block locals 98.17-98.19; sweep: all 29 logged variants already tried
  remaining: the `n = count` copy scheduled before the alloc in both inlined sorts (fixing it costs fn_80031F34, the rejected trade) and the link/removedTail register pairing in list B.

fn_80031F34 (check-in 44; 260 vs 260) -> exhausted
  remaining: only `slwi r4, count, 4` scheduled before `li r3, 0x20` at the _OSAllocFromHeap call (the target puts li first; the inlined copies in fn_8002B014 use our order).
  [1] allocation size as n * 16, count << 4, count * 8 * 2, n * 8 * 2, (u32)count * 16 -> all the same
  exhausted: every spelling of the call and of the helper's n/i set-up has been tried (check-ins 34, 40, 44); the one-instruction schedule does not move without costing fn_8002B014 or this function.

fn_8003414C (check-in 44) -> exhausted
  [1] first quad store through gfx->quad[0].x (before or after q) -> same
  [2] copy-and-clear inline (PSMTXCopy plus the three translation zeros on the Mtx parameter) -> same
  [3] walking q++ loop (looked at the codegen: we still fold every quad store into gfx+offset) -> 92.00; one inline building and transforming the quad through its Vec* parameter (walking or via multVecArray) -> 92.75
  exhausted: no spelling keeps the quad stores on the loop pointer register; maybeTexOrSpriteRelated shows the same pattern (first quad store off the gfx base, the rest off a pointer register) and is also unsolved.

maybeTexOrSpriteRelated (check-in 44; target 1436, ours 1432)
  baseline: 96.52 objdiff / 96.94 report
  [1] the sort through sortNodesByDepth(..., gfx->viewB) -> 96.50 before [2], 96.70 after (not kept: written out stays)
  [2] match_sweep: `s32 alive = 0` declared first -> 97.75 (kept)
  remaining: the target has 0x10 more frame (its sort tmp at 0x1c vs ours 0x10, so one more 12-byte object below it) and one more saved register; quad (r30) and q (r29) held separately with the corner stores through r30 (same pattern as fn_8003414C).

fn_800332B8 (check-in 44; 772 vs 772, was 764)
  baseline: 96.61 objdiff / 97.10 report
  [1] PSVECMag truth tests (`in != NULL && PSVECMag(in)`, `if (PSVECMag(&cross))`) -> 96.71 (kept)
  [2] `a = (hi1 != lo1) ? a + rand() % span : a` -> 97.90 (kept; a separate base local the same; the same form for b as well -> 97.33)
  [3] Vec declarations cross, up, copy -> 97.95 (kept; other orders 97.90..97.93); angle declared first -> same
  [4] the rotation block as a static inline -> 89.38 (it sits inside the dont_inline region and becomes a call; reverted)
  remaining: frame layout (target copy 0x18, up 0x24, cross 0x30), angle kept in a stack slot at 0x14 across the cross-product call (ours keeps it in f30), and one `mr` before the last cosine lookup on b.
  [49] (check-in 49) frame layout now matches (only pool relocations differ in the prologue). angle: `volatile f32 angle` reproduces the stack spill -> 98.73, NOT kept (a volatile local is not plausible source; leaving it for the coordinator to decide). Rotation block as a static inline defined above the dont_inline region (out, from, to) 97.89, a quaternion-only inline (out, axis, angle) 97.95; acos after the cross product 93.76; no (f32) cast same. b: ternary form 97.31, `out->x *=` same -> exhausted.
  remaining: angle spilled to 0x14(r1) across PSVECCrossProduct in the target (ours f30), and the `mr r0,r29` copy of b before the last lookup.

fn_800335BC (sine lookup from the folded cosine table)
  baseline: 99.17 objdiff
  [46] `if (angle < 0) angle = -angle; idx = angle & 0x7FF;` with no sign local -> 100 (matched); see fn_80028F48 [46] for the variants
  readability pass: done (no literals with names: 0x7FF/0x401/0x800 are the table's period and fold point).

fn_80032038 (depth-sort comparator passed to fn_800C07BC)
  baseline: 98.18 (two float locals: operands loaded into swapped registers)
  [48] compare the fields directly with no locals -> 100; same through ParticleSortEntry pointers (kept for readability), if/else-if -> 100; local order swap, reversed comparisons, separate assignments -> 98.18
  readability pass: done (entries read as ParticleSortEntry.z).

GX setup readability: minigamesGXStuff now names its GX arguments from include/Dolphin/GX/GXEnum.h (codegen-neutral). The rest of the file still passes raw GX numbers (GXSetTevOrder(0, 0, 1, 4), GXSetZMode(1, 3, 0), GXSetBlendMode(1, 4, 6, 0), GXBegin(0x80, 0, 4) ...); worth one file-wide pass once the functions are done.

### Check-in 52: fn_800317C4, fn_80030720, fn_8002FDB8, fn_8002E3DC, fn_80032284, fn_800330CC

fn_80030720
  baseline: 99.96 report
  [52] `f32 half` declared at the start of the else block instead of at the top -> 99.72 objdiff; the only remaining rows are the lbl_800E6790 vs @1066 pool relocation -> 100 report (matched)
  readability pass: done (no new literals with names).

fn_8002FDB8
  baseline: 99.98 report
  [52] `if (PSVECMag(&axis))` truth test instead of `0.0f != PSVECMag(&axis)` -> 99.73 objdiff, only the lbl_800E679C vs @1029 pool relocation left -> 100 report (matched)
  readability pass: done.

fn_800317C4
  baseline: 99.81 objdiff / 99.94 report (f20/f21 swapped between the sin and cos values)
  [52] declaration orders of s/co/sinV/cosV: inert; table lookups in swapped order 93.56; `vel * sinV` operand order 99.78 -> exhausted.

fn_8002E3DC
  baseline: 99.00 objdiff
  [52] draw loop through a walking `Vec* v` (declared at the top or first; also with the MultVec loop) 98.95; separate `j` counter for the draw loop (declared last or first): same; `return !alive`: same; literal 0.5f/0.0f: same; alive assigned after the declarations: same; node assigned after GXSetBlendMode 97.55; idx local removed (node[0x4D] inline) 98.18 -> exhausted. Remaining: the alive, first-loop and draw-loop pointer registers numbered differently (target alive r22, draw pointer r5 and counter r4; ours r24, r4/r5).

fn_80032284
  baseline: 99.10 objdiff (616 vs 620)
  [52] `*(s32*)(node + 0x1C) = *(s16*)(node + 0x4A) = cfg[5];` as one chained assignment (the target stores the halfword and sign-extends the same loaded value; behaviour unchanged) 99.72; cfg[4] = 0xFF written before cfg[2]/cfg[3] 99.32; both 99.97 objdiff, only the lbl_803CC614 vs @2069 relocation left -> 100 report (matched; size 616 = target). cfg[4] before cfg[0] with the chain 99.89; the 0x1C store re-reading the node field 99.33.
  readability pass: done (cfg words are config values with no enum).

fn_800330CC
  baseline: 99.19 objdiff (ours 4 bytes longer: an extra `mr r3, r31` before the epilogue)
  [52] the target never sets r3, so the function returns void (matching the only external declaration, in debug/rep_0610.c): `void fn_800330CC(...)` with the `return g;` removed -> only the lbl_803CC6D0/6D4 pool relocations left -> 100 report (matched; size 492 = target). No caller in this file uses a return value.
  readability pass: done.
  Note: debug/rep_0610.c declares the parameters in a different order (f32 e fifth), but the floats go in FPRs either way, so the call is ABI-compatible; not touched.

### Check-in 53: fn_8002F9FC, fn_80026998, fn_8002D82C (and the vertex-loop helper)

fn_8002F9FC
  baseline: 99.48 report / 99.39 objdiff
  [53] the GX_QUADS vertex loop (4 x Position3f32/Color1u32/TexCoord2f32 from lbl_800F7860) as `static inline void drawQuadVerts(u8* node, Vec* quad)` -> 99.73 objdiff / 99.81 report (KEPT; the r4/r5 swap in the vertex loop is gone). Also tried: helper including GXBegin 99.73 (same, not kept); helper with a walking Vec* 99.41; multVecArray for the transform loop (forward-declared) 98.77, with the helper 99.10; quad-corner build + transform as a buildQuad(w, h) inline 99.08, with the helper 99.41.
  [53] transform loop (target counter r23/pointer r22, ours swapped): transformQuad() inline 99.41 (also with an Mtx parameter); `s32 k` first 99.23, last: same; block-local k: same; `lbl_80180010 + k`: same; match_sweep (41 variants): nothing -> exhausted.
  readability: helper uses the existing names; GXBegin args left as in the siblings.

drawQuadVerts at other sites (whole unit, each site alone, then combined; the sum moved by exactly the per-site gains):
  KEPT fn_8002E3DC 99.00 -> 99.29 objdiff, fn_8002E828 98.97 -> 99.25, fn_80031034 97.62 -> 97.79 (quad array), fn_800328E0 91.37 -> 91.53 (quad array, counter i).
  Not kept: maybeTexOrSpriteRelated (walking q) 97.75 -> 97.03; fn_8002AC68 (item, corners) 99.53 -> 99.19. fn_8002A85C (nested 2x2 loop) and fn_80033CC8 (already 100%) not touched.
  The helper is defined above maybeTexOrSpriteRelated (deferred inlining still needs the definition or a prototype before the first caller).

fn_80026998
  baseline: 99.61 (the inlined linkNewGroup result is copied: target keeps the group in r8 and zeroes r8 on the null path; ours `li r3,0` / `mr r3,r8`)
  [53] linkNewGroupOrNull in the new-group branch (with ng, with g, with found, nested call) -> 98.68 (whole group moves into r3); linkNewGroup into `found` -> 99.61; test the link result directly, `if (linkNewGroup(ng, ...) != NULL) initSparkNodes(ng, src);` -> 99.64 (KEPT; the copy now goes through r0); same with linkNewGroupOrNull or with g 98.36 -> exhausted. Size still 1220 vs 1216 (the copy).

fn_8002D82C
  baseline: 99.62 report (tlutObj and eye swapped on the stack; colour-step loop registers)
  [53] `Vec eye` declared before `GXTlutObj tlutObj` (also eye first, tlutObj last, or ident/eye/tex/tlut) -> 99.65 objdiff (KEPT; stack now matches); tlut/eye/ident/tex 99.61.
  [53] colour loop (target i r4, node r5, byte pointer r6; ours r6/r4/r5): clamp as a stepColorChannel(node, i) inline: same; with a literal 3 for the trailing call 99.23; `s32 i` first or last: same; float steps as `((f32*)(node + 0x1C))[i]` indexing with `+=` 95.82; match_sweep (53 variants): nothing -> exhausted.

### Check-in 54: fn_8002F5F4, fn_8002ECA0, fn_8002E3DC

fn_8002F5F4
  baseline: 99.67 report / 99.61 objdiff (node/col registers swapped, r29/r30)
  [54] `s32* col` declared before `u8* node; u8* next;` -> 99.94 objdiff, only the lbl_803CC614 vs @2051 pool relocation left -> 100 report (matched). Also measured: col after `c` 99.32; node declared last 99.28; next before node: same; `node = g->nodes` before `col = c`: same; `col = c` before the texture store: same; `col = (s32*)hdr` 85.65.
  readability pass: done (colour/alpha 0xFF and the 0x4F uv flag left as values: no enum governs them).

fn_8002ECA0
  baseline: 99.60 objdiff (alive r25 vs target r28, link r28 vs target r25)
  [54] drawQuadVerts does not apply (8 vertices, primitive chosen at run time). Else branch `alive++` before `link = node`: same; the life test inverted (`!= 0` branch first, either order) 97.76; alive declared first 98.67; alive or link assigned after the declarations: same; `continue` after the removal with a duplicated `node = *link` 98.68; `while ((node = *link) != NULL)`: same -> exhausted (sweep already ran 55 variants in check-in 29).

fn_8002E3DC
  baseline: 99.29 objdiff after drawQuadVerts (target alive r22, transform pointer r20, k/idx/tex r25; ours alive r24, pointer r22 shared with idx/tex, k r20)
  [54] texture setup as a static inline loadNodeTexture(base, idx) with its own texObj/tlutObj/tex, or taking texObj/tlutObj pointers -> 97.98 (same helper in fn_8002F9FC 99.73 -> 99.23; fn_8002E828 unchanged) -> exhausted, together with the check-in 52 and 53 logs.

### Check-in 55: fn_8002E828, fn_80031034, maybeTexOrSpriteRelated

fn_8002E828
  baseline: 99.25 objdiff / 99.32 report (after drawQuadVerts; alive/k/idx numbering plus the h/w product registers f2/f3/f4 in the corner block)
  [55] corner stores y before x 99.09; `f32 h` declared before `f32 w` 99.20; w/h as block locals around the corner block 99.20; corners read straight from the node (no w/h) 96.05; corners from the size local `sz` 95.64; w/h loads moved right after the size store: same -> exhausted.

fn_80031034
  baseline: 97.79 objdiff / 98.32 report
  [55] corner stores through gfx->quad instead of the quad pointer 97.77; also the MultVec loop 95.88; quad pointer removed entirely 95.25; `quad = gfx->quad` inside the loop 97.51; the shifted-corner block as a static inline setShiftedQuad(quad, node, &shift): same -> exhausted (stack layout and quad-base folding unchanged).

maybeTexOrSpriteRelated
  baseline: 97.75 objdiff / 98.17 report
  [55] the sort's `Vec tmp` moved from the sort block to function scope: first or after texObj 97.76 (KEPT, after texObj), after tlutObj or last: same as before; tlutObj first, last, or before texObj: same.
  [55] corner stores: [0].x through gfx->quad or q with the rest through quad, all through q except [0].x: same (the compiler still folds every store to gfx+offset); with h loaded before w 97.71.
  Target layout for reference: tlutObj 0x10, sort temp 0x1c, texObj 0x28, frame 0x90 with one more saved register (r21); quad kept in r30 across the loop. -> exhausted.

### Check-in 56: six label-only rows, second visits (fn_8002B400, fn_8002A85C, spawnPeachStarEffect)

Label-only batch: fn_8002BC84, fn_80026E58, fn_8002F258, fn_8003403C, fn_80033B58 and setParticleXform. Every remaining objdiff row is a pool-label relocation (`lbl_*` / `tfd` vs `@NNN`), including the identical-text loads from the relocated blob in fn_8002BC84 and fn_80026E58. All six read 100 in the report -> matched.
  readability pass: done for all six. No CHAR_ID/enum-shaped values; fn_80033B58 already uses GX enums; the raw GX numbers elsewhere fall under the file-wide GX note.

fn_8003403C as an inline (new lead, found on the second visit to fn_8002A85C)
  fn_8003403C(x, y) builds the four +-0.5 corners in lbl_80180010 and transforms them by graphicRelatedStructMaybe.mtx, which is exactly the corner block in several draw functions. A prototype above drawQuadVerts lets -inline deferred inline it.
  fn_8002A85C: call with w/h locals 98.27 -> 98.35 objdiff; with the node fields passed directly (no w/h locals) 98.53 (KEPT); quad assigned after the call 97.00. The float registers of the corner block now match.
  fn_8002E828: direct call 99.25 -> 99.41 (KEPT; dead scale/zOff/w/h locals removed). fn_8002E3DC: 99.29 -> 99.38 (w/h call and direct call the same; kept direct, dead locals removed). fn_8002F9FC: 99.73 -> 99.41 (not kept).

fn_8002A85C (second visit)
  baseline: 98.27 objdiff / 98.77 report
  [56] fn_8003403C inline (above) -> 98.53; the nested 2x2 vertex loop replaced by drawQuadVerts(item, lbl_80180010) -> 99.42 (KEPT; the quad local and j/k/i are gone); quad assigned before or after GXBegin 95.84 / 96.03, after the texture 97.00; declarations idx, tex, base, alpha -> 99.50 objdiff (KEPT; all 24 orders of idx/tex/base/alpha 99.42..99.50). Report 99.61. Remaining: idx/tex in r27 (target r29) -> exhausted.

fn_8002B400 (second visit)
  baseline: 98.70 objdiff (target zeroes node[0x4E] from delay's register r30)
  [56] node[0x4E] = delay with `delay = i = 0`, separate inits in either order, `i = delay = 0`, initialised declarations, delay set after base1: 97.52..97.62 -> exhausted.

spawnPeachStarEffect (second visit)
  baseline: 98.71 objdiff (angLo and spread swap f19/f26; one scheduling difference in the cosine-table size block)
  [56] `f32 spread` declared first 98.57, after angLo 98.54, before sizeLo 98.54, last 98.68, after radius: same; spread computed before PSVECSubtract 93.67 -> exhausted.

### Check-in 57: fn_80028F48, spawnDaisyStarEffect, fn_80028628 (second visits)

fn_80028F48 (second visit)
  baseline: 98.87 objdiff / 99.02 report (node r24 vs target r27, prevTex r27 vs target r24: pure swap)
  [57] texture-change block as a call to fn_80033B58(base, idx, 0, 0), deferred-inlined: 98.23. The same call at every other texture site in the file is worse too: fn_8002E3DC 97.62, fn_8002E828 97.62, fn_8002F9FC 98.72, fn_8002A85C 99.42, fn_80031034 97.78, fn_8002ECA0 98.85, fn_8002D82C 99.21, fn_8002AC68 99.02 (maybeTexOrSpriteRelated and fn_800328E0 not tried: they spell the index differently). So the texture blocks are written out, not that call -> exhausted.

spawnDaisyStarEffect (second visit)
  baseline: 99.09 objdiff / 99.15 report (two groups of four float locals take each other's callee-saved registers, plus their spill slots)
  The spread/angLo check from spawnPeachStarEffect does not carry over: this function has no spread local. Float declaration orders: fully reversed 78.59; c/d/pos group first 78.75; rad/c/d/pos first 78.27; a/b group last 98.84; turn group last 89.55 -> exhausted (very order-sensitive; the current order is the best seen).

fn_80028628 (second visit)
  baseline: 99.25 objdiff / 99.49 report (ids/rec register swap in the side.x/y/z block; one lwz scheduled differently)
  [57] side.x/y/z half-size written `ids->x.raw >> 1` instead of the `b.half` bitfield -> 99.31 (registers fixed, but srawi instead of extrwi on x); `(ids->x.raw >> 1) & 0x7FFF` on all three -> 99.41 (KEPT; same value as the 15-bit MSB-first field). Bitfield on x only 99.37; negated-first 97.46; no (s32) cast 97.28; split division 96.07; (s32) on rec 98.30.
  [57] `cur = *(u8**)(node + 4)` read before `node[0x59] = (node[0x59] + 1) % 7` (target loads it first; node+4 is not written by the byte store, so the behaviour is the same) -> 99.75 objdiff, only pool-label relocations left -> 100 report (matched).
  readability pass: done. The half-size uses the raw word shift and mask because the bitfield member compiles differently on x; the FireworkWord union still documents the layout.
  The same cur-first reorder in fn_80027968's copy of that tail: 93.84 -> 94.09 objdiff (kept).

### Check-in 58: fn_8002C56C, fn_8002A1CC, fn_8002AC68 (second visits)

fn_8002C56C (second visit)
  baseline: 99.79 objdiff / 99.98 report (one `add r26, r8, r9` with the operands swapped in the `total` sum)
  [58] all six orders of the three halfword terms, left-associated and with the last two parenthesised: 99.75..99.79 (0x42 + 0x44 + 0x46 fixes the add but swaps the two loads); `total` declared first or before elapsed 99.71; `u32 total`: same; total computed before rem: same -> exhausted.

fn_8002A1CC (second visit)
  baseline: 99.81 objdiff / 99.88 report (aRange/bLo and cRange/dLo FPR swaps)
  [58] float declarations as lo/range pairs in the target's computation order (speed, boost, a, c, b, d) -> only pool-label relocations left -> 100 report (matched). Pairs in name order: same as before; single swaps of aRange/bRange, cRange/dRange, bRange/cRange, bLo/cLo: 99.75..99.79; all lo then all range in target order 99.75.
  readability pass: done (config pair names unchanged; no enums apply).

fn_8002AC68 (second visit)
  baseline: 99.53 objdiff / 99.62 report (h/w/0.5 float register numbering in the corner block)
  [58] corners read straight from the item (no h/w locals) -> 99.72 objdiff / 99.81 report (KEPT). Before that: `0.5f * x` operand order: same; a `half` local 99.51; w declared before h 99.46; `-(x * 0.5f)` 97.86; h/w assigned late, declared first or last, nw/nh locals: same. After it: operand order (all, negated only, positive only): same; only h or only w as a local 99.51 / 99.42; z stores before x 99.40 -> exhausted (the 0.5 constant lands in f6, target f5).

### Check-in 59: fn_8002B7F8, fn_80027968 (final)

fn_8002B7F8 (second visit)
  baseline: 99.60 objdiff (target keeps the fn_800337CC result in a temporary and copies it into the callee-saved group register after the null test; ours 4 bytes short)
  [59] in the existing-group branch, use `gb` (not `g`) after the null test: `fn_8002B400(gb, desc, src)` and `((ParticleGroup*)gb)->nodes` for the tail link -> 100 objdiff, 1164/1164 (matched). `if ((g = ...) != NULL)`: same as before; result held in `second` and copied into g: same; gb-only with the assignment in the if: 100 as well.
  readability pass: done. `((u8*)&g_d_GameSettings)[0x55]` is still a raw offset (no field for it in the settings struct yet).

fn_80027968 (divwu lead)
  baseline: 94.09 objdiff / 94.51 report (3052 vs 3012)
  [59] the target divides the hop count with a real `divwu` against `li r0,7` and runs the hop loop with no zero test (`q += hops * -7`). Tried: `(u32)q / 7`, u32 hops and m, a `period = 7` local, `while (m--)` hop loop, `q += hops * -7`: all emit the magic multiply (mulhw/mulhwu) and score the same or lower (93.81 for the -7 form). A divide helper `divCount(a, b)` called with 7: as `static` it is inlined but the constant still propagates to mulhwu, and the helper is also emitted as a separate local function (not kept); as `static inline`: same code. No C spelling found that keeps a constant divisor as divwu under -O4,p -> exhausted. Other open items for this function are unchanged from check-in 38 (prologue frame, gfx+0x90 pointer form).

## Open questions

- Particle group type ids (0xF spark, 0xC, 5, ...) and priorities look enum-shaped; no enum exists.
- ParticleNode field names beyond pos/vel/acc/size/color are guesses from use; _28.._34 unknown.
- GX FIFO HELPER LEAD: CLOSED. Check-in 27 audit: no raw GXWGFifo / GX_WRITE_* / GXFIFO_ADDR vertex writes remain in the file; the last ones went with the fn_80028F48 redraft in check-in 21 (the "about 24 remain" count from check-in 15 was stale). Every vertex write now goes through GXPosition3f32 / GXColor1u32 / GXTexCoord2f32.
- TEXTURE-INDEX LEAD: RESOLVED in check-in 27 (`((TextureBody*)(base + 4))[idx].unk1C`, kept where the target uses lhz 0x20). Original note: in fn_80027968, fn_8002C56C, fn_80026E58, fn_8002D82C, fn_800328E0 and maybeTexOrSpriteRelated the target does slwi r0,idx,5; add r3,base,r0; lhz r0,0x20(r3) while we emit slwi; addi r0,r3,0x20; lhzx r0,base,r0 (same count, different form). Tried ((u8*)(base + idx*0x20)) + 0x20 and an s32 idx local; no effect. Candidate: an explicit struct/array view of the texture directory (e.g. entries of 0x20 bytes with the index field at +0x20 of the previous entry) so the 0x20 becomes a field offset. One fix there would lift every function using the setup.
- linkNewGroup result copy: resolved for the stand-alone spawners by linkNewGroupOrNull (check-in 26); still open in fn_80026998 and allocParticleEffect.
- Whole file must be reordered to reverse address order once most functions match (deferred inlining).
- .sdata/.sbss/.data/.rodata are 0%: the unit's own objects (lbl_803CBC70..CBC84 sbss, tables) are not defined in C yet.
