# main/Unknown/File_0x80062be4

Status: in progress (first pass done; all six functions drafted)

Unit: 0% -> 98.1%.  .data (lbl_80108B90 burst record, lbl_80108BE0 id list, lbl_80108BF0 table, jumptable_80108D00) left extern/compiler.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80062BE4 | 64 / 64 | 0 | 96.25 | pending |
| fn_80062C24 | 60 / 60 | 0 | 100.00 | matched |
| fn_80062C60 | 308 / 308 | 0 | 98.25 | pending |
| fn_80062D94 | 216 / 216 | 0 | 97.22 | pending |
| fn_80062E6C | 104 / 104 | 0 | 99.62 | pending |
| fn_80062ED4 | 100 / 100 | 0 | 98.00 | pending |

What it is: small particle front ends, all skipped when lbl_80366158[0x28] == 1.
- fn_80062BE4(pos): sets lbl_80108B90.texture = lbl_803CBD0C then fn_80032064(pos).
- fn_80062C24(pos): fn_80032284(pos) if non-NULL.
- fn_80062C60(obj, a, b, frame) / fn_80062D94(obj): find the first id of lbl_80108BE0 (0xFFFF-terminated) whose slot in the actor's hugeAnimStruct object (+0x162 u16 table) is set, spawn it with fn_800324EC(id, charIdx, -1, &lbl_80108B90);
  fn_80062C60 does this only when frame == 0.5f, then always forwards to fn_8006C3F8(obj, a, b, frame). Shared static inline spawnSlotBurst.
- fn_80062E6C(obj, a, b): fn_8004B1C0(lbl_80108BF0[a-0x28][(s8)obj[0x252]], obj, a, b).
- fn_80062ED4(obj, list**): for every item whose first u16 is 'A','C','E','G','I' or 'K', sets item[0x137] = 2; returns 0.

## Log
- [S1] spawnSlotBurst: while-condition holding the slot lookup (not a body `break`) -> 55.9/73.3 -> 98.2/97.2.
- [S1] fn_80062E6C: row = a - 0x28 and a row pointer local -> 80.8 -> 99.6.
  next fn_80062BE4: target stores with `stwu r0, lbl_80108B90@l(r4)` (update form); ours plain stw.
  next fn_80062C60/D94: register numbering only (loop counter/pointer r6/r7 vs r7/r8; slot ptr; the `addis r0,r4,0` vs `clrlwi` for the (u16) compare).
  next fn_80062ED4: r7/r8/r9 numbering of list/i/item rotated by one; obj param unused.
  next fn_80062E6C: remaining 0.4% scheduling.
- readability pass: fn_80062C24 done (nothing to replace). char ids 'A'..'K' kept as characters (no enum evidence).

## Open questions
- fn_80062D94 is declared with a frame argument in File_0x8004c094.c but ignores it (asm takes only obj).
- fn_8004B1C0's first arg (the lbl_80108BF0 byte) is a particle-type index (0xB = none).
