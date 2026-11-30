# main/Unknown/File_0x8006c100

Status: in progress (first pass done; all four functions drafted)

Unit: 0% -> 98.49%.  .data and .sdata tables defined in C (initialised, named values).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8006C100 | 60 / 60 | 0 | 93.00 | pending |
| fn_8006C13C | 300 / 300 | 0 | 98.87 | pending |
| fn_8006C268 | 76 / 76 | 0 | 96.84 | pending |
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

## Open questions
- The record is probably a character/team stat block; field names unknown, so raw offsets stay.
- lbl_803CB8E8 is 8 bytes (s16 15 then zeros) but only [0] is read (modelled as s16[4] to fill the sdata slot).
