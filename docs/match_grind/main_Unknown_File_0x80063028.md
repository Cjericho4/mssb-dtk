# main/Unknown/File_0x80063028

Status: in progress (first pass done; both functions drafted, register allocation only)

Unit: 0% (no percentage) -> 96.79%.  Sections: .text 96.8%, .sdata2 matches.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80063028 | 900 / 900 | 0 | 96.84 | pending |
| fn_800633AC | 876 / 876 | 0 | 96.75 | pending |

What the file is: builders of a bone transform matrix. The bone record (BoneXform: u8 flags, then either a ready-made Mtx at +4 (flag 0x10) or scale +4, rotation +0x10 (quaternion
with flag 4, Euler degrees with flag 2), translation +0x20 and a scale-axis quaternion +0x2C (flag 0x20 with flag 1)) is composed with an optional PI flip about X/Y/Z
(bit mask argument) and a Y mirror (scale 1,-1,1). fn_80063028 keeps the translation in its own matrix; fn_800633AC writes it into the rotation matrix and concatenates in a different order. No C callers found in src (called from REL code).

## Log
- [S1] written from the asm with local Mtx variables declared in reverse of their stack offsets (the first declared goes highest); that alone fixed every stack offset. Euler composition done on the matrix elements as in the target (the Z step reads `out[1][2]`, which is what the asm does: the original apparently indexed the wrong matrix; kept).
  next: only FPR numbering differs (angle/sin live in f30/f31 in the target, f31/f30 in ours) and the 0.0/1.0 constant load order; all mismatching rows are ARG_ only.
- Tried: dropping the `angle` temporary (89%), permuting the declaration order of angle/s/c (no change).
- readability pass: not applicable (nothing at 100%). BONE_* flag names are inferred from the asm.

## Open questions
- Names: BoneXform and the BONE_* flags are placeholders; could be a Ghidra/Rio structure for animation nodes.
