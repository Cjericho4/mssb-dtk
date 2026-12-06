# main/Unknown/File_0x80062be4

Status: in progress (second pass: five of six at 100%; fn_80062D94 exhausted at 98.70%; not flipped)

Unit: 0% -> 98.1% (first pass) -> 99.67% (second pass).  .data now defined in C (100%); .sdata2 66.67% is only the 4-byte tail pad of the 0.5f pool (dtk size 8).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80062BE4 | 64 / 64 | 0 | 100 | matched |
| fn_80062C24 | 60 / 60 | 0 | 100.00 | matched |
| fn_80062C60 | 308 / 308 | 0 | 100 | matched |
| fn_80062D94 | 216 / 216 | 0 | 98.70 | exhausted |
| fn_80062E6C | 104 / 104 | 0 | 100 | matched |
| fn_80062ED4 | 100 / 100 | 0 | 100 | matched |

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

- [O2] data: lbl_80108B90 (ParticleBurstParams; header fields unk14 / _44 retyped from u8[0x2C] / u8[0xC] to s32[11] / s32[3] so the record can be initialised by word -- layout unchanged, every other unit's report identical), lbl_80108BE0 u16[8] {7, 8, 4, 5, 6, 0xFFFF}, lbl_80108BF0 s8[5][0x36] (all 0xB = no effect) defined in C; .data 100%, jump table pairs.
- [O2] fn_80062BE4 (96.25%: target `stwu r0, lbl_80108B90@l(r4)`): a pointer local 96.25; passing `&lbl_80108B90` as a second argument to fn_80032064 -> 100% (kept; the local prototype takes the params pointer, the definition in particle_effects.c ignores it).
- [O2] fn_80062ED4 (98%: list/i/item rotated): `u8* item` declared first at function scope -> 100% (kept); item last 98.00; i first 98.60; no list local 83.80; no item local 100 (not kept, less readable).
- [O2] fn_80062E6C (99.62%: lbzx into r0 then extsb): a typeloc local / indexing the array directly 99.62; the table typed `s8` and read through an `s8*` row -> 100% (kept).
- [O2] spawnSlotBurst (C60 98.25 / D94 97.22): the bone-slot lookup as `static inline int boneSlot(s8 index, u16 id)` (if/return 0xFFFF; int result gives the target's `addis r0,r5,0; cmplwi 0xffff`) -> 99.87 / 98.52 (the ternary without the (u16) cast 99.16 / 98.52; a u16-returning helper 98.96 / 97.22); passing `((s8 *)obj)[0x254]` to fn_800324EC -> C60 100 / D94 98.70 (a kind local 98.70; set before the texture store 91/85).
fn_80062D94 [O2]
  baseline (after the shared fixes): 98.70% -- volatile-register numbering of the loop (target ptr r7, table r8, *ptr r9, i r10; ours i r7/r8 first)
  [1] i declared before ptr (shared inline) -> C60 99.35 / D94 98.89; same in a second, D94-only copy of the inline -> D94 99.07 (C60 100) -- not kept (duplicate inline for +0.37)
  [2] u32 / s16 counter -> 98.70 / 96.85; statement-assigned initialisers -> 98.70
  [3] direct body in D94 (no inline), with if-wrap or early return, three declaration orders -> 96.76 / 82.4
  [4] the 0x28 check moved into the inline (D94 calling it bare or wrapped) -> 83-89 and C60 92
  [5] boneSlot: obj pointer param, s32 index, s32 id (97.69), `((u16 *)(table + 0x162))[id]` (96.76), param order swapped, assignment in the condition -> no gain
  [6] for-loop with break 43.33; `i++` before `ptr++` 96.85; final test through `*ptr` 78.43
  [7] match_sweep: 0 applicable variants (the body is a single inline call)
  -> exhausted.
- readability pass: done for the 100% functions (no new names; character codes 'A'..'K' and the 0x28 row base stay literal).

## Open questions
- fn_80062D94 is declared with a frame argument in File_0x8004c094.c but ignores it (asm takes only obj).
- fn_8004B1C0's first arg (the lbl_80108BF0 byte) is a particle-type index (0xB = none).
