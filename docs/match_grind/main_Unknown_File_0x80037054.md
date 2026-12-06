# main/Unknown/File_0x80037054  (.text 97.90%, 11/20 functions matched)
readability pass pending: fn_8003731C, fn_80037964, fn_80037AA0, fn_80037B18, fn_8003819C, fn_800383BC, fn_800385F0, fn_80038CD0, fn_80038E2C, fn_80038EC4, fn_80039A4C

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80037054 | pending | 99.87 | register-order residue; no specific lead recorded |
| fn_80037768 | pending | 99.84 | register-order residue; no specific lead recorded |
| fn_80037984 | pending | 96.06 | indexed loads; the compiler hoists the `obj` null check |
| fn_80037BAC | pending | 99.39 | 4 bytes short (1516 vs 1520); no specific lead recorded |
| fn_80038418 | pending | 99.73 | stack layout (q/m1/m2/v) and acos/sin result handling |
| fn_800387B0 | pending | 99.28 | register-order residue; no specific lead recorded |
| fn_80038B48 | pending | 99.80 | register-order residue; no specific lead recorded |
| fn_80038F08 | pending | 97.75 | node-index load: target does `actors + idx*2` then `lhz 0x162`; ours uses `lhzx` |
| fn_80039310 | pending | 90.64 | stack layout; one extra saved GPR (1840 vs 1852 bytes) |

## fn_80037BAC
worked:
- Copies into `RigidBody stBuf; RigidBody *st = &stBuf;`. The substep length is `st->step` (0x150).
- Two probe points as `Vec P[2]`. The reject path is the else branch.
next: none recorded.

## fn_800387B0
worked:
- Behaviour fix: the spring pass pairs node i with i - 1 for i = count - 1 down to 1 (`i = count; while (--i != 0)`). The draft started at node[count], one past the end.
next: none recorded.

## fn_80037984
dead ends:
- `TrackActorEntry` and `TrackObject` structs for the 0x90 table and the 0x162 bone table: no change.
next: indexed loads; register order, with the `obj` null check hoisted by the compiler.

## fn_80038418
next: stack layout (q, m1, m2, v) and acos/sin result handling. These come from the first session and are not recorded as tried.

## fn_80038F08
worked:
- The three `.data` objects give the target's single section base: 86.21 to 92.43.
- `trackWriteBack` takes the caller's `Vec *v`, and the else branch reuses `v`. The frame shrinks from 0xC0 to 0xB0: 92.61.
- State read as signed, `*(s32 *)(S + 0x78)`, so one `cmpwi` covers `< 0` and `== 0`. `0.5 * lbl_803CB824` is scaled by PSVECScale after the three S stores: 97.74.
- Store order `dM[2][3]`, `[1][3]`, `[0][3]`: 97.75.
dead ends:
- One merged `TrackState` object over 79A0 and 79B8: the target folds +0x18 into the field offset in fn_80038EC4 and fn_80039A4C (99.88 and 87.04). Rejected.
- Merging the unit's `.data` into one object: fn_80038F08 gets the right base, but fn_80039A4C and fn_80038EC4 break.
- `TrackActors` struct cast, `((u16 *)actors)[idx + 0xB1]`, `0x162 + idx*2`, and `s32` index casts: no change to the node-index load.
next: none recorded. The node-index load is still `lhzx` with `idx*2 + 0x162` in ours.

## fn_80039310
worked:
- `half = 0.5f * (f32)sin(...)`, with sin and cos of half in `f32` locals before the cross product. This removes a double 0.5 literal.
- `-0.1` scalings before the `3.375` division (pool order).
next: stack layout; the target has one extra saved GPR.

## Open questions
- Object fields are still raw offsets (`RF32` / `RU32`) outside `RigidBody` and `TrackCapture`. The rope node layout (0x40 bytes) and the rigid body record are described in the first-session notes and have no struct yet.
