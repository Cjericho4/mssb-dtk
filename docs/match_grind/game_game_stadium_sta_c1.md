# game/game/stadium/sta_c1  (.text 98.14%, 29/49 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadBowserCastle | pending | 93.39 | actRelated arg in r4; frame 0x70 vs 0x60 |
| fn_3_C82B4 | pending | 95.30 | base pointer r28 vs r29, cascades through loop counters |
| fn_3_C805C | exhausted | 99.12 | cfg and off*4 register pair (r28/r29) |
| thwomp_slamControl | pending | 97.28 | p, i, idx and pi register assignment |
| fn_3_C77AC | pending | 91.35 | particle pointer and FPR shift |
| thwomp_bounceOffSoundAndVisualFx | exhausted | 99.58 | r6/r8 pair |
| stadiumObjRelated_Castle | pending | 98.86 | cfg/off*4 pair (r27/r28) |
| flameControl | pending | 99.78 | hit, stadiumID registers |
| bowserCastleRelated | pending | 98.07 | .bss base-register merge; frame 0x140 vs 0x150 |
| castleFireballMaybe | exhausted | 91.56 | compiler hoists &obj->anchorPos out of the loop |
| fn_3_C597C | pending | 99.70 | register naming shift (r25 target, r27 ours) |
| fn_3_C56E8 | pending | 99.99 | li 0/1 constants swap r30/r31 |
| stadiumObjCollision_Castle | exhausted | 99.01 | r28/r29 pairing swap |
| bowserCastleStarPadsContaactFn | exhausted | 98.72 | r5/r6 pairing; clrlwi. test in target |
| fn_3_C3F70 | exhausted | 99.35 | i and holder swap (r8/r9) |
| fn_3_C3C2C | exhausted | 98.99 | scale == 2 is branch-free in target |
| fn_3_C2AA0 | pending | 93.63 | w/h FPR pairing; stfs order |
| fn_3_C2644 | pending | 99.60 | % 0x708 temp register (subf r3 vs r0) |
| fn_3_C1C18 | pending | 93.72 | i register; fmadds operand order |
| fn_3_C19C8 | pending | 99.68 | spreadA/spreadB store index order |

## loadBowserCastle
worked:
- signed hazard-loop counters and `if (n < objectCount)` guard: 82.58 -> 90.51
- zero-fill counter k = n: 90.64; named padAnim = idx + 1: 90.82
- .data 0x17508-0x17898 moved into the unit (CastlePadTable): 91.76
- .bss re-declared in address order with gap bytes: 91.78
next: target passes &effect in r4 to actRelated. The header takes one argument. Changing it touches sta_c2 and sta_c5.

## fn_3_C82B4
worked:
- each loop body in its own block with its own locals (frame 0xc0 -> 0xf0): 95.30
next: none. Residual covers almost the whole function.

## fn_3_C805C
dead ends:
- u16 off: 96.62
- cfg scoped inside the outer loop: 98.58
worked:
- obj recomputed from j + lbl_3_bss_9DE4 (no cached k); (u32) cast on the hazardData guard: 99.04 on first attempt
next: none.

## thwomp_slamControl
dead ends:
- counters declared before p: 96.75
- `i = idx = 0`: 96.73
worked:
- not-live branch first, early return: 78.90 -> 96.75
- idx declared before i in the inlined fn_3_C77AC: 96.78
- allocParticleEffect key as u8: 96.78 -> 97.28
next: target puts pi in f25 and ours in f30. Try reordering the float constant uses in the FALLING case.

## fn_3_C77AC
dead ends:
- idx declared before i, first pass: 86.64 (the later pass kept it at 91.35)
worked:
- 0.35f * cos(ang) in double, not the f32 wrapper: 87.40 -> 91.25
- `_48 = i++ >> 2`
next: target schedules the radius * sin(ang) multiply after the byte stores. Move that statement later.

## stadiumObjRelated_Castle
dead ends:
- literal or static const forms: folded by the compiler, 82.02. Non-const statics: 84.62, but a .data section the target lacks
worked:
- f32 scale = 84.09091f and f32 base = 15.556819f, transY = -0.3 * scale + base: 83.06 -> 93.91
- f32 y = transY once per object; adds written jitter + cfg->x, y + cfg->y, jitter + cfg->z: 98.86
next: cfg and off*4 pair (r27/r28), as in fn_3_C805C. Open.

## flameControl
worked:
- launchTimer branch with decrement in else, no cached actor pointer, (u32) checkCollision, fn_3_C625C returns E(u8, BOOL): 98.11 -> 99.33
- actor table as *(CastleAnimActor**)(hugeAnimStruct + i * 4 + 0x2C50): 99.34
- allocParticleEffect key as u8: 99.34 -> 99.78
next: clrlwi r8 scheduling before allocParticleEffect. Hit r24 vs r25 is open.

## bowserCastleRelated
worked:
- call castleFireballMaybe(obj); MWCC inlines it: 94.77
- allocParticleEffect key as u8: 95.13
- hand-written particle burst replaced by fn_3_C48D0(handle, anchorPos), Vec by value: 98.05
next: .bss base-register merge is file-wide, not in this function.

## castleFireballMaybe
dead ends:
- static helper, either shape (castleFireballInRange or distance-only): 63.87. Not inlined, and it became its own symbol
worked:
- u32 loop counter: 90.13 -> 91.00
next: none. Exhausted; the hoisted &obj->anchorPos residual is in Open questions.

## fn_3_C597C
worked:
- u32 i = 0 moved inside the handle != NULL block: 96.75 -> 98.76
- allocParticleEffect key as u8: 98.76 -> 99.24
next: none recorded. Target uses r25 and f22-f26, ours r27 and f23-f26.

## fn_3_C56E8
dead ends:
- polarity flip of the explicit if/else: 99.36
worked:
- ternary for p->_50 replaced by explicit if/else setting 1 or 0: 94.83 -> 99.99
next: target has li r30,0 and li r31,1. Ours has them reversed. No untried lead.

## stadiumObjCollision_Castle
dead ends:
- u16 off: 95.60
- cfg scoped inside the outer loop: 98.40
worked:
- obj recomputed as &objects[j + lbl_3_bss_9DE0] instead of a cached k; (u32) cast on hazardData guard: 93.82 -> 98.87
next: none. Exhausted at the r28/r29 pairing.

## bowserCastleStarPadsContaactFn
dead ends:
- `int idx = flag != 0; idx += N;` in two statements: 93.72
next: none found. Target's `if (awarded)` is clrlwi. (byte mask), ours cmpwi. Scope rules keep awarded BOOL.

## fn_3_C3F70
dead ends:
- u32 j hoisted to function scope: 99.03
- holder local removed: 94.10
worked:
- cached list local removed (read holder->list->count and entries directly): 94.24 -> 97.15
- entry = ... before j++ in the increment: 97.15 -> 99.35
next: none. Exhausted at the i/holder r8/r9 swap.

## fn_3_C3C2C
dead ends:
- cached CastleGfxObject pointer per branch: 20.76
- !(scale - 2): 97.17
worked:
- state == 1 branch first in source, matching the physical body order: 24.27 -> 92.41
- switch (state) with case 1 and case 2: 97.15
- sy declared before sx in each case: 97.20
- .bss re-declared in reverse address order: 97.27
next: try the scale field as s8 or int. Not tried.

## fn_3_C2AA0
dead ends:
- halfW computed before halfH: 93.59
- no halfW/halfH locals: 93.30
- halfW/halfH moved to the top of the declarations: 92.88
worked:
- halfH = h * 0.5f computed first: 93.30 -> 93.34
next: reverse-order stfs z stores look like MWCC store scheduling. See Open questions.

## fn_3_C2644
worked:
- flip to `if (lbl_3_bss_9D9C != 0) { removeCurrentDrawingItem(); } else {...}`: 93.38 -> 94.12
- DrawingSceneStruct* item cached: 94.12 -> 96.01
- spread loop as `i = 2; while (i-- != 0)`: 96.01 -> 99.06
- state checks as switch with cases 300, 0x136, 0x4B0: 98.74
- switch on an s16 state local: 99.60
next: % 0x708 temp register (subf r3 vs r0). Also the r27/r28 pairing shared with fn_3_C19C8.

## fn_3_C1C18
dead ends:
- scale inlined into both expressions: 88.41 (reverted)
- separate u32 loop color: 93.44
worked:
- int alpha clamp temp (was f32), `i <= 2` kept: 88.93 -> 93.72
next: fmadds operand order, target f3*f25 and ours f25*f3, in the first quad. Not tried.

## fn_3_C19C8
worked:
- lbl_3_bss_9D90 declared u32 (unsigned guard): 95.07 -> 95.48
- spread loop as `i = 2; while (i-- != 0)`: 95.48 -> 99.68
next: spreadA/spreadB store index. Target adds the immediate to i first, then indexes off the base. Not tried.

## Open questions
- Named vs anonymous rodata labels cause reloc-name-only residuals. Pool order depends on every float literal in the translation unit. report.json counts these as 100.00; objdiff match_percent is lower (fn_3_C823C: 99.67).
- Register pairs r28/r29 (fn_3_C805C, stadiumObjCollision_Castle, stadiumObjRelated_Castle, fn_3_C82B4) and r6/r8 (thwomp_bounceOffSoundAndVisualFx, bowserCastleStarPadsContaactFn). No source shape has fixed either.
- StadiumObject 0x94-0x9F is unresolved. CastleFireballTarget.anchorPos at 0x9C sits 4 bytes before pos at 0xA0.
- lbl_3_bss_9D9C is 0x44 bytes in symbols.txt but declared u32. Shape unknown.
- Literal 4 for bodyPart in getAnimationCollisionOffset: no TORSO enum in include/. GAME_STATUS 0x29 has no enumerator (ends at 0x27).
- Unnamed literals: 0x1FFF, hazardType 5 and 6, anim frames 0x19/0x1A/2, offset 0x3C4, particle _4D 0x1D, timing 24 and 0x48.
- fn_3_CD968 (stadium_wario_palace.c) stops at 93.59 with the same store order. The cause is probably shared.
- stadiumID u8 to int is untested in stadium_wario_palace.c (starHitAnimation, palaceNadoLogic).
- report.json is newer than this log for some functions (fn_3_C3C2C: logged 97.20, now 98.99). Those gains are not recorded.
- castleFireballMaybe: target keeps obj in r30 and recomputes addi r4,r30,0x9c per iteration. Our compiler hoists &obj->anchorPos once.
