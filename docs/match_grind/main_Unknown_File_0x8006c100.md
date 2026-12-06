# main/Unknown/File_0x8006c100

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 0% -> 98.49% (first pass) -> 100% (second pass). Sections .text/.data/.sdata/.sdata2 100%.  .data and .sdata tables defined in C (initialised, named values).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8006C100 | 60 / 60 | 0 | 100 | matched |
| fn_8006C13C | 300 / 300 | 0 | 100 | matched |
| fn_8006C268 | 76 / 76 | 0 | 100 | matched |
| fn_8006C2B4 | 228 / 228 | 0 | 100.00 | matched |

What it is: derived-rating helpers on a record with six s16 stats (+0x00), six stat ids (+0x0C), a level id (+0x12) and a count (+0x13). Each id selects a cap (lbl_80109410) and a scale (lbl_801093E8: 0.29, 3.3, 0.3, 20, 9.1, 8.3); results clamp to 999; the total clamps to 9999.
- fn_8006C100(value): rank 0..6 = first index of lbl_80109400 (7000, 6500, 6000, 5500, 5000, 4000, 0) with value >= threshold.
- fn_8006C13C(rec): computes the eight clamped values in a local array and returns their total (<= 9999).
- fn_8006C268(stats): the same total over an existing array (callers pass work+0x7430).
- fn_8006C2B4(dst, rec): writes the eight clamped values to dst.

## Log
- [S1] counted loops written as `u32 i` do-while (target is not unrolled; `int` or for-loops unroll) -> 21-33 -> 94-97.
- [S1] stat id as a `u8 id` local shared by the cap lookup, scale and the store index -> fn_8006C2B4 92.5 -> 100, fn_8006C13C 94 -> 98.9.
- [S1] total returned as int (target has no extsh on return) -> fn_8006C268.
  next fn_8006C100: `mr r4,r0` after addi (table pointer copy); target `addi r4,r4,lbl@l` straight.
  next fn_8006C13C/C268: loop-variable register numbering (r10/r11 swapped; sum loop r4/r5/r6 order).
- readability pass: done for fn_8006C2B4 (STAT_COUNT / STAT_CAP, named tables; the 0xC/0x12/0x13 record offsets have no struct yet).

- [O2] fn_8006C100 (93%, ours 64 bytes: the table pointer was copied with `mr`). for-loops (u32/int) 0% (unrolled); u8 for 50%; `*threshold++` 79.67; pointer assigned in a statement 93; indexed `lbl_80109400[i]` in the u32 do-while -> 100% (kept).
- [O2] fn_8006C268 (96.84%: `mr r6,r5` for the zero counter). Indexed sum loop 95.00; statement orders of the three initialisers 95.26-96.58; s16 total / s16 return 93.68; s32 / u16 counter 93.68 / 69.42; declaration reorders 92.37 / 95.00; for loops 29.74. Written as its own body with the initialisers in the declarations (`int total = 0; s16* p = stats; u32 i = 0;`) -> 100% (kept). The same text as the sumStats inline scores 92.37 there, so fn_8006C268 does not use the inline.
- [O2] fn_8006C13C (98.87 -> 99.40 with the initialised sumStats inline; then the i / id*2 register swap in the first loop). match_sweep: 13 variants, none; `u32 i = 0` init, id declared outside, i first, `(rec + 0xC)[i]`, `(stats - 1)[id]`, a value temp all 99.40. The fill loop + level/count stores as a `static inline fillStats(dst, rec)` called on the local array -> 100% (kept). fn_8006C2B4 calling the same inline drops to 99.21, so it keeps its own body.
- readability pass: done (comment fixed; the 0xC / 0x12 / 0x13 record offsets still have no struct, 7 = number of rank thresholds left as a literal).

## Open questions
- The record is probably a character/team stat block; field names unknown, so raw offsets stay.
- lbl_803CB8E8 is 8 bytes (s16 15 then zeros) but only [0] is read (modelled as s16[4] to fill the sdata slot).
