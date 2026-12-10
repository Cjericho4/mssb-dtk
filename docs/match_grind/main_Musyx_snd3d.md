# main/Musyx/snd3d  (.text 65.90%, 3/16 functions matched)
readability pass pending: sndRemoveListener
| function | status | pct | what is left (one line) |
|---|---|---|---|
| CalcEmitter | pending | 57.68 | no attempt logged; draft kept and not logic-checked |
| sndUpdateEmitter | pending | 99.81 | prior rewrite kept; no residual recorded |
| sndCheckEmitter | pending | 99.88 | no attempt logged |
| AddEmitter | pending | 75.46 | draft kept; not logic-checked |
| sndRemoveEmitter | pending | 99.90 | no attempt logged |
| s3dKillAllEmitter | pending | 99.91 | no attempt logged |
| s3dKillEmitterByFXID | pending | 99.92 | no attempt logged |
| sndUpdateListener | pending | 99.69 | 31 differing insns, all register choice (r31 vs r27 for the listener) |
| sndAddListener | pending | 94.74 | no attempt logged |
| AddStartingEmitter | pending | 83.81 | no attempt logged |
| StartContinousEmitters | pending | 39.21 | loop shape differs (target loads lbl_803CC37F and walks a table at lbl_8031E420); 471 differing insns |
| s3dHandle | pending | 61.83 | branch layout of the 0x20001 / sndFXCheck checks |
| s3dInit | pending | 78.21 | target also stores flag bit 0x4 into lbl_803CC37F (extrwi r0,r3,1,29); our C has no such line |

## sndUpdateEmitter
worked:
- rewrite of the function body from the asm (prior session, kept)

## sndUpdateListener
next: the register choice (r31 vs r27 for the listener). All differing rows are argument-register mismatches with the same data offsets.

## StartContinousEmitters
next: re-derive the loop shape from the target asm near 0x800D8xxx before any register work.

## s3dHandle
next: check the 0x20001 / sndFXCheck branch layout against the target.

## s3dInit
next: add the bit-0x4 store into lbl_803CC37F, then check the data order (see open questions).

## Open questions
- Rooms, doors and helpers in src/Musyx/snd3d.c are not in the target snd3d.s and fall outside the split: UpdateRoomDistances, CheckRoomStatus, sndAddRoom, sndRemoveRoom, sndUpdateRoom, AddListener2Room, RemoveListenerFromRoom, CalcDoorParameters, CheckDoorStatus, sndAddDoor, sndRemoveDoor, clip127, clip3FFF, SetFXParameters, EmitterShutdown, MakeListenerMatrix, ClearStartList, AddRunningEmitter, sndSetup3DStudios, sndGet3DParameters, sndAddListenerEx. A splits or symbols check is needed.
- .sbss layout: the target puts the s3d state at lbl_803CC37C..lbl_803CC39C. Our static declaration order differs (s3dInit zeroes three pointers at 384/388/38C and a byte at 390). A data-layout pass is needed.
- Meaning of the s3dInit flag bit 0x4 written to lbl_803CC37F is unknown. No name proposed.
