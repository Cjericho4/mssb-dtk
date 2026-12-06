# main/Unknown/File_0x80024d2c

Status: in progress (second pass: unit 93.42%; three functions to 100%)

Unit: 21.32% -> 91.03%.  Sections: .text 91.0%, extab 100%, .sdata 100%, .sbss 100%, .sdata2 50% (target 48 B, ours 16 B: the six float/double literals lbl_803CC5B0..5C8 are still extern).

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| getHandTrackFlags | 132 / 132 | 0 | 100 | matched |
| fn_80024DB0 | 500 / 500 | 0 | 100 | matched |
| fn_80024FA4 | 3252 / 3252 | 0 | 91.55 | pending |
| ACTActorRelated | 388 | 100 | 100 | matched (not touched) |
| adjustInternalPointers | 272 | 99.04 | 100 | matched |
| actorRelated | 272 | 67.09 | 88.24 | pending |
| actRelated | 308 | 81.04 | 90.00 | pending |
| fn_80026130 | 4 | 100 | 100 | matched |

What the file is: actor animation runtime. An ActRelatedCtl (0x20 bytes at effect+0xC / +0x10 / +0x74 in callers) is a
timeline player: f00 = frame, f04 = speed, s0A = which ActRelatedDesc (8-byte {frameCount, keyCount, keys*} entries from +0x18), s0C = current
key, s0E = loop count. Keys are u32 {hasWeight:1, hold:1, override:1, :1, time:12, weight(percent), slot}.
- getHandTrackFlags(ctl): scans keys backwards for the last key with time <= frame, returns its top nibble.
- fn_80024DB0(ctl): advances the frame, wraps/loops, moves the key index, sets flagMid/flagLow dirty bits; returns "reached end of desc".
- fn_80024FA4(actor, morphSet, ctl, slotOverride): blends the two bracketing keys into the actor's vertex/normal/colour/... buffers
  (memcpy of key A or B, or a lerp of packed-nibble / u8 / s16 data using 2^24 / 2^16 fixed-point weights), then DCFlushRangeNoSync's each
  destination. Destination buffer chosen from actor->data (node / skeleton targets a,b,c,d by entry kind).

## Log
- [S1] getHandTrackFlags, fn_80024DB0: straight from asm using ActRelatedCtl/ActRelatedDesc/ActRelatedKey (new, in the header) -> 98.03 / 99.32; only register choices differ.
  next: getHandTrackFlags keeps the desc ptr in r7 (ours r6); DB0: `done` / `atRest` / `oldIdx` register order (r5/r6/r0 permutation).
- [S1] fn_80024FA4: new header types ActMorphSet/Group/Record/Entry/Span (offsets read from the asm). Steps that mattered:
  * u8/s16 lerp component loops written `for (c = comps; c > 0; c--)` (count-down form) gives the 4x / 2x unroll of the target (count-up form gave 8x, +480 bytes: 70% -> 85%).
  * s16 loop reads via `s16 *pb/*pa` post-incremented pointers and writes `((s16*)dst)[di++]` (+4%, +1%).
  * `if (idx == count || (hold = keys[idx+1].hold) != 0)` for the key-hold test (+0.4%).
  * Weights: f30 = w (weight of B), f31 = 1-w; `1.0f - w` must be re-expanded inside the fixed-point scale lines, not stored in a variable early.
  * ent search is a do-while that resumes from the previous e (not reset per record), entries pointer hoisted, count reloaded each iteration.
  next: nibble (kind 3) path: fmul/fmadds order and the stack-slot order of the int->double magic stores differ; the stack `size` local (0x88(r1)) is stored in the target at every switch arm, we keep it in a register; early-return layout (`bne; b ret`) differs.
- [S1] data: lbl_803CB7F0 (=0x00640002), lbl_803CB7F4 (=&lbl_803CB7E8) defined in C (.sdata 100%); lbl_803CBC68 defined as s32[2] (.sbss 100%; read as a rounding bias << 24 / << 16, always 0 in practice).

## [O2] session (2026-12-03): unit 91.03 -> 93.42
- .sdata2: the extern lbl_803CC5B0..5D0 floats replaced by literals 0.0, 1.0, 100.0, 2^24, 2^16, 0.5; first-use order
  reproduces the target pool (0x4330 magic, 0, 1, 100, 2^24, 2^16, signed magic, 0.5) -> .sdata2 95.65% (tail pad only).
- getHandTrackFlags -> 100: no keys local, `((ActRelatedKey *)desc->ptr04)[i]` read at each use.
- fn_80024DB0 -> 100 (sweep --perm: atRest declared second). adjustInternalPointers -> 100 (sweep --perm: sub, seq first).
- actorRelated 66.94 -> 88.24: ctl formed at the top, the sequence id kept as the raw byte `u8 id` and stored back at the
  end, `x = (s8)id ^ -1`, and the flag computed through `s32 t = x >> 1; t -= x & (s8)id;`.
  BEHAVIOUR FIX: the S1 draft set flagHi from bit 15 of t (`& 0x8000`); the target inserts t's sign bit
  (rlwimi ..., 8, 24, 24), so flagHi = `t < 0` (which works out to "id >= 0"). `(s8)id >= 0` written directly 82.72.
  Remaining: id held in r0 / extsb placement, flag byte reused from the register in the target.
- actRelated 80.91 -> 90.00: no hdr local (act->header re-read each time, as the target does). Early-return forms
  (separate ifs, nested, ||, else-if) 88.57-90.00; inline initActRelatedCtl, ctl cast / no ctl local: no gain;
  sweep --perm: no gain.
- fn_80024FA4 90.67 -> 91.55 (now 3252 bytes like the target): `f32 one = 1.0f` local for the two fixed-point weights
  (the target reloads the constant there), and sweep types count s32, next u32, j u32 (values are small and
  non-negative: same behaviour). With literals instead of the extern floats it first dropped to 90.56 (1.0 CSE'd).
- readability pass: done for the new 100% functions (nothing to name).

## Open questions
- lbl_803CC5B8 is 100.0f (weights are percent); lbl_803CC5B0=0, 5B4=1, 5BC=2^24, 5C0=2^16 are still extern; defining them as const f32 would fix .sdata2 but changes literal pool order of the compiler-made magic doubles.
- fn_80024DB0 / fn_80024FA4 / getHandTrackFlags are declared differently in other headers (stadium_framework.h says `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`; File_0x8004b7f4.h has getHandTrackFlags(void*)), so no prototypes were added to File_0x80024d2c.h; the definitions use void* params.
- Proposal (low confidence): ActRelatedCtl s0A/s0C changed to u16 (the asm uses lhz); ActRelatedKey.hold at 0x40 is a "last key / hold" marker.
- readability pass: not applicable yet (nothing new at 100%). The slot/weight/element literals have no enum.
