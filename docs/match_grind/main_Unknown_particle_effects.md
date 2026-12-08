# main/Unknown/particle_effects checkpoint

Source: src/Unknown/particle_effects.c (header include/Unknown/particle_effects.h). Pass: redraft from target asm, two functions per check-in, lowest score first.

Baseline (HEAD 63c70c9): unit 41.02% fuzzy; .text 40.56%, .rodata 0, .data 0, .bss 0, .sdata 0, .sbss 0, .sdata2 26.7%, extab 46.3%, extabindex 0.
After check-in 2: unit 52.16% fuzzy (check-in 1 was 46.39%); .text 46.09%, .sdata2 37.5%, extab 58.6%, extabindex 0.

Scores are objdiff symbol match_percent from the unit diff (report fuzzy values differ slightly). Sizes: target / ours.

| function | status | baseline % | now % | target size | our size |
|---|---|---|---|---|---|
| fn_8002FDB8 | pending | 10.7% | 99.7% | 1720 | 1720 |
| fn_80028628 | pending | 14.5% | 95.5% | 2336 | 2328 |
| spawnDaisyStarEffect | pending | 15.1% | 15.9% | 2528 | 724 |
| fn_80031034 | pending | 16.8% | 16.8% | 1936 | 1068 |
| fn_80027968 | pending | 22.0% | 22.0% | 3012 | 860 |
| fn_8002C56C | pending | 22.3% | 22.3% | 2148 | 1092 |
| fn_8002F5F4 | pending | 21.0% | 23.2% | 1032 | 560 |
| fn_8002BC84 | pending | 23.9% | 23.9% | 1612 | 520 |
| fn_800328E0 | pending | 24.3% | 24.3% | 2028 | 1380 |
| fn_80026E58 | pending | 25.2% | 25.2% | 1192 | 1104 |
| maybeTexOrSpriteRelated | pending | 28.6% | 28.6% | 1436 | 1468 |
| spawnPeachStarEffect | pending | 28.8% | 29.5% | 1784 | 724 |
| fn_8002B014 | pending | 29.6% | 29.6% | 1004 | 1340 |
| fn_8002A1CC | pending | 29.8% | 30.5% | 1680 | 808 |
| fn_80027300 | pending | 34.5% | 34.5% | 884 | 448 |
| fn_8002D82C | pending | 34.9% | 34.9% | 1084 | 1240 |
| fn_800297F0 | pending | 39.6% | 39.6% | 1240 | 680 |
| fn_80030720 | pending | 40.5% | 40.5% | 1640 | 1020 |
| fn_8002F258 | pending | 37.0% | 41.5% | 924 | 536 |
| fn_80029CC8 | pending | 42.9% | 42.9% | 1284 | 1052 |
| fn_8002A85C | pending | 48.4% | 48.4% | 1036 | 1104 |
| fn_800332B8 | pending | 49.1% | 49.1% | 772 | 604 |
| fn_8002ECA0 | pending | 49.4% | 49.4% | 1292 | 968 |
| fn_8002B7F8 | pending | 48.8% | 52.4% | 1164 | 872 |
| fn_800324EC | pending | 51.9% | 52.9% | 1012 | 732 |
| fn_80033794 | pending | 56.8% | 56.8% | 56 | 48 |
| fn_80033CC8 | pending | 57.2% | 57.2% | 668 | 688 |
| pitchingMachinePitching | pending | 54.2% | 58.7% | 204 | 168 |
| fn_8002E3DC | pending | 59.0% | 59.0% | 1100 | 1100 |
| fn_8003403C | pending | 60.3% | 60.3% | 184 | 184 |
| fn_8003414C | pending | 60.8% | 60.8% | 212 | 220 |
| fn_80027674 | pending | 60.8% | 61.2% | 676 | 620 |
| fn_80031CA4 | pending | 61.7% | 62.4% | 656 | 600 |
| fn_8002E828 | pending | 62.4% | 62.4% | 1144 | 1144 |
| fn_8002F9FC | pending | 62.8% | 62.8% | 956 | 960 |
| fn_8002B400 | pending | 63.5% | 63.5% | 1016 | 944 |
| fn_80030D88 | pending | 62.4% | 64.7% | 684 | 628 |
| fn_8002AC68 | pending | 65.2% | 65.2% | 940 | 848 |
| fn_80030470 | pending | 62.7% | 65.9% | 688 | 636 |
| fn_80028F48 | pending | 66.1% | 66.1% | 1556 | 1368 |
| fn_80032064 | pending | 64.6% | 66.6% | 544 | 520 |
| fn_80033620 | pending | 67.3% | 67.3% | 372 | 316 |
| fn_80032284 | pending | 66.9% | 69.0% | 616 | 620 |
| fn_800330CC | pending | 67.0% | 71.4% | 492 | 476 |
| allocParticleEffect | pending | 68.4% | 71.7% | 308 | 296 |
| fn_80031F34 | pending | 72.1% | 72.1% | 260 | 268 |
| setDaisyStarEffectTarget | pending | 70.0% | 76.9% | 124 | 128 |
| fn_800339F0 | pending | 65.4% | 78.1% | 52 | 60 |
| minigamesGXStuff | pending | 84.2% | 86.5% | 924 | 868 |
| fn_80033964 | pending | 86.6% | 86.6% | 140 | 132 |
| fn_80027918 | pending | 38.2% | 87.5% | 80 | 72 |
| setPeachStarEffectTarget | pending | 85.0% | 88.2% | 124 | 128 |
| fn_8002852C | pending | 89.0% | 89.0% | 252 | 252 |
| fn_8002F1AC | pending | 85.9% | 91.0% | 172 | 184 |
| minigamesSetSomePointers | pending | 87.9% | 91.0% | 780 | 748 |
| minigamesSetSomePointers2 | pending | 88.7% | 91.8% | 772 | 740 |
| fn_80033928 | pending | 78.7% | 94.7% | 60 | 60 |
| fn_80032038 | pending | 98.2% | 98.2% | 44 | 44 |
| fn_80033B58 | pending | 98.6% | 98.6% | 368 | 368 |
| fn_80026998 | pending | 8.2% | 98.7% | 1216 | 1216 |
| fn_800335BC | pending | 99.2% | 99.2% | 48 | 48 |
| setParticleXform | pending | 99.7% | 99.7% | 216 | 216 |
| fn_800317C4 | pending | 0.0% | 99.8% | 1248 | 1248 |
| fn_8002C2D0 | matched | 62.1% | 100.0% | 668 | 668 |
| fn_8002955C | matched | 64.6% | 100.0% | 660 | 660 |
| fn_800337CC | matched | 78.3% | 100.0% | 144 | 144 |
| fn_800335EC | matched | 100.0% | 100.0% | 52 | 52 |
| fn_800340F4 | matched | 100.0% | 100.0% | 44 | 44 |
| fn_80034120 | matched | 100.0% | 100.0% | 44 | 44 |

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

## Open questions

- Particle group type ids (0xF spark, 0xC, 5, ...) and priorities look enum-shaped; no enum exists.
- ParticleNode field names beyond pos/vel/acc/size/color are guesses from use; _28.._34 unknown.
- Whole file must be reordered to reverse address order once most functions match (deferred inlining).
- .sdata/.sbss/.data/.rodata are 0%: the unit's own objects (lbl_803CBC70..CBC84 sbss, tables) are not defined in C yet.
