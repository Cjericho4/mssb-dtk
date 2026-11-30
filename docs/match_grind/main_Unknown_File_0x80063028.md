# main/Unknown/File_0x80063028

Status: in progress (second pass: both functions exhausted at ~97.3%; not flipped)

Unit: 0% (no percentage) -> 96.79% (first pass) -> 96.46% (second pass, faithful Z block).  Sections: .text 96.5%, .sdata2 bytes match (pool 0x14 vs dtk 0x18: tail pad).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80063028 | 900 / 900 | 0 | 96.51 | exhausted |
| fn_800633AC | 876 / 876 | 0 | 96.42 | exhausted |

What the file is: builders of a bone transform matrix. The bone record (BoneXform: u8 flags, then either a ready-made Mtx at +4 (flag 0x10) or scale +4, rotation +0x10 (quaternion
with flag 4, Euler degrees with flag 2), translation +0x20 and a scale-axis quaternion +0x2C (flag 0x20 with flag 1)) is composed with an optional PI flip about X/Y/Z
(bit mask argument) and a Y mirror (scale 1,-1,1). fn_80063028 keeps the translation in its own matrix; fn_800633AC writes it into the rotation matrix and concatenates in a different order. No C callers found in src (called from REL code).

## Log
- [S1] written from the asm with local Mtx variables declared in reverse of their stack offsets (the first declared goes highest); that alone fixed every stack offset. Euler composition done on the matrix elements as in the target (the Z step reads `out[1][2]`, which is what the asm does: the original apparently indexed the wrong matrix; kept).
  next: only FPR numbering differs (angle/sin live in f30/f31 in the target, f31/f30 in ours) and the 0.0/1.0 constant load order; all mismatching rows are ARG_ only.
- Tried: dropping the `angle` temporary (89%), permuting the declaration order of angle/s/c (no change).
- readability pass: not applicable (nothing at 100%). BONE_* flag names are inferred from the asm.

fn_80063028 + fn_800633AC (shared Euler block) [O2]
  baseline: 96.84 / 96.75
  [1] block-scoped angle/s/c in each axis block (three declaration orders); f64 angle; no (f32) casts on sin/cos -> 96.84-97.01 / 96.75
  [2] the identical Euler block of both functions as one `static inline eulerToMatrix(Mtx m, Vec* euler, Mtx out)` (inline hypothesis) -> 97.15 / 97.07 with angle,s,c declared in that order (s,c,angle / c,s,angle 97.01); this fixes the f30/f31 angle/sine numbering (kept)
  [3] X block stores in natural order (`m[0][0] = 1.0f` before `m[0][1] = 0.0f`) -> 97.37 / 97.30 (kept; the constant registers now match); chained `= 0.0f` 97.18
  [4] Z block: the target uses the OLD m[1][1] in the m[0][1] line (it loads [1][1] once before storing it), the first kept form was not semantically the target's (see [6]). Faithful forms with temporaries all score lower because of scheduling: m11 temp 96.44, all temps 96.44, m11 used in one line only 96.44, temps for m00/m11/m01/m02 96.44, precomputed m11*s / m11*c 96.51, m[0][1] line first with an m01 temp 95.60, operands reversed (s * m) 96.36
  [5] match_sweep on fn_80063028 with --with fn_800633AC: 20 declaration variants, none
  [6] CORRECTION: the 97.37 / 97.30 form was not equivalent to the game code (it read the updated m[1][1]) and was reverted. The FAITHFUL form is REQUIRED: the Z block now saves the old m[1][1] products first (`f32 m11s = m[1][1] * s; f32 m11c = m[1][1] * c;`, the best faithful variant, 96.51 / 96.42; a single m11 temp is 96.44 / 96.35). Never trade this back for score; only equivalent respellings of it are candidates.
  -> exhausted. Remaining diff is the Z block's load order / FPR numbering (target loads [1][1], [0][0], [1][2] first, c in f8). The kept C is the faithful form; start from it.

## Open questions
- Names: BoneXform and the BONE_* flags are placeholders; could be a Ghidra/Rio structure for animation nodes.
