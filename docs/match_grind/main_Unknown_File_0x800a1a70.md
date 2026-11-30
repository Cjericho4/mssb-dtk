# main/Unknown/File_0x800a1a70

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 0% (nothing drafted, report showed no percentage) -> 96.57% (first pass) -> 100% (second pass).  Sections: .text 100%, .data 100%, .sdata 100%, .sbss 100%, .sdata2 100%.

Compiler: this unit is Dolphin SDK code, so configure.py now builds it with `mw_version="GC/1.2.5n"` (the old-style `mflr; stw r0,4(r1); stwu` prologues only appear with it).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_800A1A70 (GDInitGDLObj) | 24 / 24 | 0 | 100 | matched |
| fn_800A1A88 (GDPadCurr32) | 248 / 248 | 0 | 100 | matched |
| fn_800A1B80 (GDOverflowed) | 48 / 48 | 0 | 100 | matched |
| fn_800A1BB0 (GDSetBlendMode) | 652 / 652 | 0 | 100 | matched |
| fn_800A1E3C (GDSetAlphaCompare) | 260 / 260 | 0 | 100 | matched |
| fn_800A1F40 (GDSetTexLookupMode) | 596 / 596 | 0 | 100 | matched |
| fn_800A2194 (GDSetTexImgAttr) | 256 / 256 | 0 | 100 | matched |
| fn_800A2294 (GDSetTexImgPtr) | 232 / 232 | 0 | 100 | matched |
| fn_800A237C (GDSetTexTlut) | 240 / 240 | 0 | 100 | matched |
| fn_800A246C (GDSetTexCoordScale2) | 656 / 656 | 0 | 100 | matched |
| fn_800A26FC (GDLoadTlut) | 1120 / 1120 | 0 | 100 | matched |

What the file is: the Dolphin SDK GD (display-list builder) library: a GDCurrentDL {begin, length, ptr, end} object in lbl_803CC0F0 plus an overflow callback lbl_803CC0F4,
and the BP-register writers sprt.c uses (blend mode reg 0x41, alpha compare 0xF3, tex lookup mode 0x80.., image attr/pointer 0x88../0x94.., TLUT 0x98.., tex coord scale 0x30.., TLUT load 0x64/0x65).
The names above are the SDK's (identified from the register layouts and sizes against src/Dolphin/gd and include/Dolphin/gd.h); the file maps them to this binary's symbols with #defines, the
same trick debug/rep_00B0.c uses.

## Log
- [S1] written with include/Dolphin/gd.h helpers (__GDCheckOverflowed / __GDWriteU8 / __GDWriteU32) and a local GDWriteBPCmd: check(1) write 0x61, check(4) write the 4 bytes. GDInitGDLObj / GDPadCurr32 / GDOverflowed are the SDK sources verbatim (GDOverflowed under `#pragma dont_inline`, otherwise it is inlined into every writer).
- [S1] two writer styles in the target: GDSetBlendMode / GDSetAlphaCompare / GDSetTexCoordScale2 pass the OR-expression straight to GDWriteBPCmd (computed after the overflow check), while GDSetTexImgAttr/Ptr/Tlut/LookupMode build `u32 reg` first. Right-nested ORs (`(tbl << 24) | (a | (b | c))`) reproduce the target's OR order.
- [S1] lbl_8010F158 (GX filter -> HW filter, {0,4,1,5,2,6,0,0}) must live in .data (the target addresses it with lis/addi): `__declspec(section ".data")`. The five 8-byte register-id tables stay in .sdata.
  next: fn_800A1F40 (+4 bytes: the reg expression is scheduled differently around the three loads of lbl_803CC0F0), fn_800A246C (OR operand order of the second BP write), fn_800A26FC / fn_800A1E3C (single instruction ordering).
- readability pass: done for the 100% functions: SDK names, register ids (0x41, 0x61 command) left as numbers since they are hardware constants; no gaps.

- [O2] all four remaining writers match when the register word is written in the SDK's own macro order (field 0 first, register id last, all OR'd left to right): GDSetAlphaCompare `ref0 | ref1 << 8 | comp0 << 16 | comp1 << 19 | op << 22 | 0xF3 << 24` with u8 ref params (98.46 -> 100; the right-nested form 72.69); GDSetTexLookupMode as one TX_SETMODE0-ordered expression with `(u8)(s8)(lodBias * 32.0f)`, `!edgeLod` and `magFilt == GX_LINEAR` and TX_SETMODE1 `min | max << 8 | id << 24` (85.17 -> 100; only reordering the second write 85.44); GDSetTexCoordScale2 with u16 scale / u8 bias, wrap params and SU_TS0 order (93.99 -> 100); GDLoadTlut's second load word `addr | size << 10 | 0x65 << 24` (98.48 -> 100). Every change is an equivalent respelling (same values).
- [O2] flip: the first link failed the DOL and debug.rel sha1 because the two .sbss globals were emitted in reverse declaration order; declaring overflowcb before __GDCurrentDL fixed it (4 files OK).
- readability pass: done (GX_LINEAR; register ids stay numeric as in the SDK macros).

## Open questions
- File_0x800a1a70 is a library, so a Dolphin lib entry (like src/Dolphin/gd) might be the proper home; I only added mw_version to the Object entry and did not move anything.
- Parameter types are plain u32/s32 (the SDK has GX enums); sprt.c declares these with its own s32/u16 types.
