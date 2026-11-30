# main/Unknown/File_0x8004c094

Status: in progress (first pass done; every function drafted)

Unit: 8.41% -> 93.24%.  Sections: .text 92.5%, .sdata2 100%; .data (lbl_800FC720 burst/timing data) and .sdata (lbl_803CB860 pointer, lbl_803CB864 colour table) left extern.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| spawnDust | 116 / 116 | 100 | 100 | matched (not touched) |
| fn_8004C108 | 148 / 148 | 0 | 100 | matched |
| fn_8004C19C | 884 / 872 | 0 | 89.51 | pending |
| fn_8004C510 | 232 / 232 | 0 | 99.74 | pending |

What the file is: footstep dust bursts. spawnDust / fn_8004C108 spawn a particle burst (ParticleBurstParams copied from the default record in lbl_800FC720, tinted from the small colour table lbl_803CB864[idx][3] in fn_8004C108). fn_8004C19C is the per-frame
hook for animation 0x12 (called through the hand-effect callback table, the same signature as newPitcherEnteringGame): fixed-point (1/100000 frame) tables phase / end / period / limit in FootDustData drive periodic bursts
(arg1 == 0x48: the single table entry 2, otherwise entries 0 and 1) at the actor's animation node 4, tinted from lbl_800FC0FC[colourIndex][3]; it also sets actor byte +0x25D to 2 inside the limit window. fn_8004C510 spawns the default
burst once when the frame equals a per-animation-state keyframe (s16 table lbl_800FBD80, forwarding frame 0.0 to fn_80062D94).

## Log
- [S1] drafted from asm. FootDustData (lbl_800FC720, 0x170): base ParticleBurstParams, phase/end/period/limit s32[3] at 0x50/0x5C/0x68/0x74, effect[3] ParticleBurstParams at 0x80. ParticleBurstParams gained a `color` field at 0x40 (header File_0x8004c094.h; same size, no user touched unk14[]).
- [S1] fn_8004C108 uses lbl_803CB864 (an sdata colour table) declared `extern u8 lbl_803CB864[8]` so it addresses by sda21 (the real object is 12 bytes) -> 100%.
- [S1] fn_8004C19C: target recomputes the table base `addi r3,r31,0x74; lwz r3,8(r3)` per use; using pointer locals (`s32* end = d->end`) or an inline `tableFrame(table, i)` both fold the displacement (89.5%, 12 bytes short). The obj is read as raw bytes (`o[0x252] == 0x12` without extsb, so the field is unsigned there).
  next: reproduce the unfolded array-base addresses (maybe each table is its own object in the original); compare loop `fcmpo; cror eq,gt,eq; bne` vs ours `bge` for `f >= period`.
- readability pass: done for the 100% functions (colour bytes via named table macro; BOOL none). Left: animation ids 0x12 / 0x48, node 4, byte +0x25D.

## Open questions
- fn_80062D94 has no prototype anywhere (declared locally as (void*, f32)); its callers/args are unknown.
- Names: FootDustData fields (phase/end/period/limit) are inferred from how the frame is compared and reduced.
