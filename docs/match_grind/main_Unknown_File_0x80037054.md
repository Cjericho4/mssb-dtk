# main/Unknown/File_0x80037054  [S1] (rope / chain / rigid-body simulation TU, hugeAnimStruct objects)

Status: in progress (second pass [O2] 2026-12-04: unit 84.65 -> 96.80; 11/20 at 100; not flipped)

Baseline: empty source, 0%. After [S1] (2nd session): .text 84.65%, .sdata2 86.4%; ALL 20 functions drafted, every size equal
to the target. Uses the canonical HugeAnimStruct (include/HugeAnimStruct.h). Link ok.

| function | status | pct |
|---|---|---|
| fn_80037964, fn_80038E2C, fn_80039A4C, fn_80037AA0, fn_80038EC4 | matched | 100 |
| fn_80037B18 | pending | 99.59 |
| fn_80038B48 | pending | 99.09 |
| fn_800385F0 | pending | 98.02 |
| fn_80037984 | pending | 95.94 |
| fn_80037054 | pending | 95.93 |
| fn_800387B0 | pending | 91.00 |
| fn_80037768 | pending | 88.72 |
| fn_80038F08 | pending | 86.21 |
| fn_80039310 | pending | 84.16 |
| fn_8003731C | pending | 77.78 |
| fn_80038CD0 | pending | 75.49 |
| fn_800383BC | pending | 75.43 |
| fn_80038418 | pending | 74.42 |
| fn_80037BAC | pending | 73.36 |
| fn_8003819C | pending | 71.32 |

next (all): register allocation / stack layout of the Vec locals; none were ground. readability pass: pending for the five 100% functions (none have enum-shaped values).

## Findings
- Object layout (raw offsets): rope/rigid simulation record init in fn_800385F0 (0x0 pos?, 0x24 mass, 0x28 1/mass, 0x30/0x34/0x38 inertia,
  0x3C/0x40/0x44 inverse inertia, 0x48 dt (1/60 / substeps@0x4C), 0x58/0x88/0xB8 matrices, 0xE8 pos, 0xF4 quat, 0x110.. velocities,
  0x140 angular velocity, 0x14C/0x14D flags). fn_80038418 sets target pose and derives linear/angular velocity (acos/sin of the
  relative quaternion angle * 60). fn_80038E2C sets rope defaults (substeps 8 -> dt = 1/8/60).
- fn_80038CD0 builds a rope: count nodes of 0x40 bytes {mass, 1/mass, y(0x8), pos(0xC), prev(0x18), vel(0x24), force(0x30), pinned(0x3C)};
  end nodes get `mass`, middle nodes 2*mass, node 0 is pinned. fn_80038B48 is the Verlet step (damping obj+0x24, gravity step obj+0x1C,
  ground bounce with restitution obj+0x4 when node y < obj y).
- fn_80037984/80037AA0: a drawing task that follows a hand-track bone (getHandTrackFlags bit 0x10000000 switches to fn_80038418's pose-copy
  mode, then the task removes itself via fn_80037964).

## Hypothesis log
[S1] 37984: node pointer chain written with raw derefs (95.9%); next: register order (obj null check hoisted by compiler).
[S1] 38CD0 75.5%: next: loop form (target keeps node ptr increments and 'count-1' compare), float conv of i.
[S1] 38418 74.4%: next: stack layout (q/m1/m2/v), acos/sin result handling.
[S1] 383BC/37AA0: only register assignment differs.

## Session-2 findings
- fn_80037054 integrates a rigid body (state copy of 0x154 bytes, substeps of dt = obj+0x48) using fn_8003731C for contact forces;
  fn_80037BAC is the collision-impulse variant (two probe points pt[0]=+0xC, pt[1]=+0, flag -1 = reject step and halve dt).
  fn_8003819C accumulates gravity/drag/force per 0..10 sample along the body; fn_800387B0 is the rope spring/damper/friction
  force pass; fn_80039310 is a box tipping simulation (RK4 gyroscopic, two corner probes, settles when energy <= restLimit).
  fn_80038F08 is the 3-state (copy / measure velocity / run fn_80039310) hand-bone capture machine at lbl_800F79B8+0x78.
- All of this uses raw offsets via RF32/RU32; the object layout is in the first-session findings above.

## [O2] session (2026-12-03/04): unit 84.65 -> 96.80 (report)

| function | before | after | size ours/target |
|---|---|---|---|
| fn_8003731C | 77.78 | 100 | 1100/1100 |
| fn_8003819C | 71.32 | 100 | 544/544 |
| fn_800383BC | 75.43 | 100 | 92/92 |
| fn_800385F0 | 98.02 | 100 | 448/448 |
| fn_80038CD0 | 75.49 | 100 | 348/348 |
| fn_80037B18 | 99.59 | 100 | 148/148 |
| fn_80037054 | 95.93 | 99.87 | 712/712 |
| fn_80037768 | 88.72 | 99.84 | 508/508 |
| fn_80038B48 | 99.09 | 99.80 | 392/392 |
| fn_80038418 | 74.42 | 99.73 | 472/472 |
| fn_80037BAC | 73.36 | 99.39 | 1516/1520 |
| fn_800387B0 | 91.00 | 99.28 | 920/920 |
| fn_80037984 | 95.94 | 96.06 | 284/284 |
| fn_80039310 | 84.16 | 90.64 | 1840/1852 |
| fn_80038F08 | 86.21 | 86.21 (unchanged) | 1068/1032 |

Behaviour fixes (the drafts did not do what the game does):
- fn_8003731C probes two contact points (k = 1, 0; `k = 2; while (k-- != 0)`), not three; the draft's k = 2 pass
  repeated point 0. Vec p[2] / q[2].
- fn_800387B0's spring pass pairs node i with i - 1 for i = count-1 .. 1 (`i = count; while (--i != 0)`); the draft
  started at node[count] (one past the end).
- fn_80037B18 is (body, force vector): `PSMTXMultVec(invRot, force, &w)`; the draft passed the matrix and the
  body+0xB8 vector the other way round (rep_7730 calls it with a Vec).

What worked:
- Functions put in address order (the literal pool and extab follow it): fixes .sdata2 order (86 -> 98).
- RigidBody struct (fields at 0x00..0x150, size 0x154) and typed `RigidBody*` parameters: member addresses
  (obj->rot, (Vec*)obj->v110) are recomputed per call like the target; `void*` + casts were CSE'd into saved regs.
  fn_80037BAC copies into `RigidBody stBuf; RigidBody* st = &stBuf;` and its substep length is st->step (0x150),
  two probe points are `Vec P[2]`, the reject path is the else branch.
- Literal forms: `/ 2.0f`, `/ 4.0f` (not * 0.5f / * 0.25f) and `c*c/4 + a*a/12` order; chained stores for the inertia
  diagonal; `if (x)` vs `!= 0.0f` picks the fcmpu operand order (both used, per site); x, y, z store order for
  vectors with a computed y; local declaration order reproduces the stack layout (reverse of declaration).
- fn_80039310: `half = 0.5f * (f32)sin(...)`, sin/cos of half into f32 locals before the cross product (removes a
  double 0.5 literal); -0.1 scalings before the 3.375 division (pool order).
- Names: fn_80037768 / fn_800385F0 parameters (length, center, radius, mass, substeps) from rep_7BF0's prototype.

Tried and not kept:
- Defining the unit .data in C (lbl_800F79A0 Vec[2] + lbl_800F79B8 capture state, both reproduced byte-exact):
  .data matches but fn_80038F08 drops (86.21 -> 85.99) because the target reaches 79B8 as lbl_800F79A0 + 0x18 off
  one base and ours names both; a single merged object fixes 38F08's base but breaks fn_80039A4C / fn_80038EC4
  which name lbl_800F79B8. Left extern. The values are recorded here for later:
  79A0 = 6 x 0.0f; 79B8 = identity Mtx, Vec 0, Vec 0, (0,-0.89597,0), (0,-0.89597,0), (0,0.89597,0),
  (0.23933218, 0.02711064, 0.23933218), s32 0, 0x19, 0x24, 0.
- fn_80037984: TrackActorEntry / TrackObject structs for the 0x90 table and the 0x162 bone table (no change).

Remaining: fn_80038F08 (data base, see above), fn_80039310 (stack layout, an extra saved GPR), fn_80037984
(indexed loads), register-order residues in the 99% functions.

## [O3] session (2026-12-04): .data/.sdata/.sbss defined in C; unit 96.80 -> 97.90 (report)

- The missing piece from the earlier attempt: 0x800F79A0 is two Vec objects, lbl_800F79A0 and lbl_800F79AC (both
  zero; fn_80038F08 reads both, fn_80039A4C clears only the first). With three .data objects referenced,
  fn_80038F08 gets the target's single section base (79B8 = base + 0x18), while fn_80038EC4 / fn_80039A4C keep
  naming 79B8. Defining 79A0 + 79B8 as one TrackState object was tried and rejected: 38EC4 / 39A4C fold the +0x18
  into the field offset (99.88 / 87.04), even through a `TrackCapture*` local.
- Objects: Vec lbl_800F79A0, Vec lbl_800F79AC, TrackCapture lbl_800F79B8 (Mtx, six Vecs, state -1/0/1/2, 0x19, 0x24, 0);
  .sdata lbl_803CB818 = -1 (s16), lbl_803CB81C = 1.0f, lbl_803CB820 = -1, lbl_803CB824 = 0.25f; .sbss lbl_803CBCA0..A2
  (u8, declared in reverse order). .data/.sdata/.sbss all 100%.
- symbols.txt: lbl_800F79A0 0x18 -> 0xC + new lbl_800F79AC (0xC); lbl_803CBCA2 0x6 -> 0x1 (the rest is .sbss
  alignment).
- fn_80038F08 86.21 -> 97.75:
  - three .data objects (section base) -> 92.43;
  - trackWriteBack takes the caller's `Vec* v` and the else branch reuses `v` (the target has one Vec there; frame
    0xC0 -> 0xB0) -> 92.61;
  - state read signed (`*(s32*)(S + 0x78)`: one cmpwi for < 0 and == 0) and the 0.5 * lbl_803CB824 PSVECScale after
    the three S stores -> 97.74; `dM[2][3]`, `[1][3]`, `[0][3]` store order -> 97.75.
  - Remaining: the node-index load `actors + idx*2` then `lhz 0x162` (ours `lhzx` with idx*2 + 0x162). Not changed
    by a TrackActors struct cast, `((u16*)actors)[idx + 0xB1]`, `0x162 + idx*2`, or s32 index casts.
