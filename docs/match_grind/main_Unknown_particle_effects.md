# main/Unknown/particle_effects  (.text 41.02%, 4/69 functions matched)
readability pass pending: fn_800340F4, fn_80034120, fn_800335EC, setParticleXform
| function | status | pct | what is left (one line) |
|---|---|---|---|
| maybeTexOrSpriteRelated | pending | 29.78 | sort/draw/unlink shape; quad details |
| fn_80026998 | pending | 9.23 | id 0xF template; per-node init offsets partly guessed |
| fn_80026E58 | pending | 25.71 | matrix copy and interpolation path approximated |
| fn_80027300 | pending | 34.50 | emitter random offsets, scale, PSVEC ops; config word offsets |
| fn_80027674 | pending | 61.14 | spawn-or-merge template; callee fn_80027300 unfinished |
| fn_80027918 | pending | 38.25 | returns node, stores float at +0x1C; loop shape and branch layout |
| fn_80027968 | pending | 22.40 | sprite index advance and per-node quad approximated |
| fn_8002852C | pending | 89.08 | else-branch copies; lbl_803C5090 setup; divw/store order |
| fn_80028628 | pending | 14.82 | 7-arg signature from asm; spawn approximated |
| fn_80028F48 | pending | 66.33 | sprite state caching; velocity/alpha ramps approximated |
| fn_8002955C | pending | 64.95 | id 0xC template; callback and arg order |
| fn_800297F0 | pending | 39.65 | random ranges approximated |
| fn_80029CC8 | pending | 42.93 | countdown, quad, PSVEC steps, alpha formula approximated |
| fn_8002A1CC | pending | 30.14 | 2-arg (pos, cfg) signature; body approximated |
| fn_8002A85C | pending | 49.41 | mtx transform order; tail step |
| fn_8002AC68 | pending | 65.26 | quad orientation and tail step constants unverified |
| fn_8002B014 | pending | 29.59 | life==0 branch is a guess; removal/free order |
| fn_8002B400 | pending | 63.57 | ring-position math (cos/sin form); field widths |
| fn_8002B7F8 | pending | 49.99 | temp2 second-list handling; flag path simplified |
| fn_8002BC84 | pending | 23.99 | spawn body approximated |
| fn_8002C2D0 | pending | 62.40 | id 5 template; callback order |
| fn_8002C56C | pending | 22.53 | three-phase timing; sub-list colour step guessed |
| setDaisyStarEffectTarget | pending | 70.00 | vec copy and PSVECSubtract form may differ |
| spawnDaisyStarEffect | pending | 15.27 | clone of spawnPeachStarEffect; approximated |
| fn_8002D82C | pending | 35.26 | billboard corner order; velocity and colour fade loops |
| setPeachStarEffectTarget | pending | 85.00 | two 12-byte memcpy calls vs inline copy |
| spawnPeachStarEffect | pending | 29.12 | direction spread and field init approximated |
| fn_8002E3DC | pending | 60.00 | size lerp and colour delta formula |
| fn_8002E828 | pending | 63.50 | colour-from-life branch and lerp |
| fn_8002ECA0 | pending | 49.46 | trail direction; 8-vertex strip is a guess |
| fn_8002F1AC | pending | 85.91 | lbl_80366158 gate; 12-byte vec copy into node+4 |
| fn_8002F258 | pending | 37.42 | second lwz r3,0x8(r5) block not compared |
| fn_8002F5F4 | pending | 21.45 | interpolation formula not reconstructed |
| fn_8002F9FC | pending | 63.85 | blend choice and vertex order |
| fn_8002FDB8 | pending | 10.80 | same spawn shape as fn_80030720; approximated |
| fn_80030470 | pending | 63.08 | callback fn_80031034 and prio 0x11 guessed |
| fn_80030720 | pending | 40.52 | rotation sequence (quat, rotRad, concat) approximated |
| fn_80030D88 | pending | 62.71 | callback and fn_80030720 tail |
| fn_80031034 | pending | 17.20 | sort, draw, unlink tail and corners approximated |
| fn_800317C4 | pending | 0.00 | body approximated (708 vs 1248 bytes) |
| fn_80031CA4 | pending | 62.39 | id-5 merge-or-allocate; call order with fn_800317C4 |
| fn_80031F34 | pending | 72.14 | sort tail shape differs |
| fn_80032038 | pending | 98.18 | fcmpo operand order and branch layout |
| fn_80032064 | pending | 65.39 | field widths and divides |
| fn_80032284 | pending | 67.59 | cfg copy with 2 constant overrides; field widths |
| fn_800324EC | pending | 53.57 | position blend; 32-word colour fill loop not reconstructed |
| fn_800328E0 | pending | 25.63 | orbit quaternion approximated |
| fn_800330CC | pending | 67.46 | priority insert and field store order |
| fn_800332B8 | pending | 49.08 | table-driven angles with rand modulus; approximate |
| fn_800335BC | pending | 99.17 | one register/scheduling difference left |
| fn_80033620 | pending | 67.27 | 0x60-byte record swap; loop bounds |
| fn_80033794 | pending | 56.79 | tail append; loop shape or sda21 load order |
| fn_800337CC | pending | 78.33 | free-list splice; flag handling |
| pitchingMachinePitching | pending | 55.20 | inline unlink/free loop shape; calls elided |
| fn_80033928 | pending | 82.00 | sentinel search; loop rotation differs |
| fn_80033964 | pending | 86.57 | unlink, sub-list splice, pool push |
| fn_800339F0 | pending | 65.38 | node-field width and compare |
| allocParticleEffect | pending | 69.74 | sorted insert, field init order, flag handling |
| fn_80033B58 | pending | 98.64 | GXInitTexObjLOD float conversions |
| fn_80033CC8 | pending | 58.51 | vertex order and texcoord index source |
| fn_8003403C | pending | 60.33 | per-corner store order |
| fn_8003414C | pending | 65.77 | constant load order; fn_800118AC call |
| minigamesSetSomePointers | pending | 88.21 | 0x13FF link loop and register order not compared |
| minigamesGXStuff | pending | 85.12 | GX setup order; SetProjection arg chain first suspects |
| minigamesSetSomePointers2 | pending | 89.02 | same as minigamesSetSomePointers without the flag store |

## fn_80032038
dead ends:
- three operand orderings of the fcmpo compare: all 98.18
- const f32* parameters (comparator type for fn_800C07BC): no change
next: fcmpo operand order / branch layout near-miss

## fn_800335BC
dead ends:
- simple if-abs form: 81.67
worked:
- sign-trick abs (`sign = x >> 31`): 99.17
next: one register/scheduling difference left

## fn_80027300
worked:
- `#pragma dont_inline on/reset` keeps it out of fn_80027674 (that inline doubled fn_80027674's size)
next: emitter random offsets, scale and PSVEC ops

## fn_80031CA4
worked:
- call to fn_800317C4 now passes pos and cfg: 60.83 -> 61.69
next: find id-5 node; merge temp group or allocate; fn_800317C4 ordering

## fn_8002BC84
worked:
- defined after fn_8002C2D0, not in address order, so the unchanged 3-arg call in fn_8002C2D0 keeps its codegen
next: spawn body approximated; the real signature takes a 4th arg (desc)

## fn_8002A1CC
dead ends:
- fn_80032064 passing cfg: score unchanged at 64.62
next: 2-arg (pos, cfg) signature is in place; body approximated

## fn_800324EC
worked:
- fn_8002A1CC call now passes extra as cfg: 48.45 -> 48.82
next: position blend and the 32-word colour fill loop

## minigamesGXStuff
next: GX setup order and the SetProjection arg chain (returnsCurrentMode -> returnFloatFromModeIndex -> GXSetProjection) are the first suspects

## Open questions
- Pool and list globals inferred from asm, names not applied: lbl_803CBC84 (active sentinel head), lbl_803CBC74 (free list), lbl_803CBC80 (group header pool). Candidate names only; need evidence from other units.
- startOfMinigamePtrStruct (0x78000-byte pool of 0x60 nodes) and lbl_801F8040 (0x600-byte group-header link pool) are candidate names only. Node layout: +0 prev/free-next, +4 active next, +8 callback or alive flag, +0xC sub-list head.
- Many functions repeat the same take-N-from-free-list / pool pop / priority insert sequence (fn_800330CC, fn_80032064, fn_80032284, fn_8002955C, fn_8002C2D0, fn_80027674, fn_80030D88, fn_80030470, fn_80031CA4, allocParticleEffect). A shared static helper was not tried.
- fn_8002BC84 placement after fn_8002C2D0 is there only to keep that caller's codegen. Move it back once the caller is revisited.
- Unprototyped preamble declarations keep callers stable where a signature grew: fn_800297F0 (4 args) and fn_8002BC84.
- include/Unknown/particle_effects.h is unchanged on purpose (many dependents). New prototypes live in the .c preamble.
- No function has had a readability pass yet.
