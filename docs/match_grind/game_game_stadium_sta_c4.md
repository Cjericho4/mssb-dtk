# game/game/stadium/sta_c4  (.text 98.87%, 21/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_FB3D8 | pending | 97.68 | register numbering only |
| loadPeachGarden | pending | 98.14 | register numbering only |
| fn_3_FA3C0 | pending | 96.64 | loop-counter register numbering |
| fn_3_F9E78 | pending | 98.73 | association of the shadow index, `(nBlockObj + idx) + 9` |
| fn_3_F934C | pending | 98.88 | target loads `nBlockObj` and the objects via addi + lhz/lwz 0; ours does not |
| fn_3_F8878 | pending | 98.38 | `i` / `delay` register swap; the angle is kept in f31 via a copy (`fmr f31, f1`) |

## fn_3_FB3D8
worked:
- `j <= 20`, cached `center`, `min > x` and `max < x` compares, `maxX = -minX` (the target negates at run time), and ring vertices as single `GX_WRITE_F32` writes: 85.8 -> 92.6.
- Inner-loop vertices through `GXPosition3f32`, `GXColor1u32` and `GXTexCoord2f32`: 95.8.
- `GardenView` with the view matrix inline and no `m` local: 96.8.
- Stack order `delta, step, tlut, tex, ringUV`, and a separate `out` pointer copied from `dst` per spoke: 97.7.
dead ends:
- Float declaration order and initialisation shape: no effect.
next: none; the remaining difference is register numbering.

## loadPeachGarden
worked:
- `GardenData *data` local, the `GARDEN_ANIM_TABLE` macro (no `animTable` local; the target materialises hugeAnimStruct after ActorObjectInitTable), and a cached `wave` pointer: 92.0 -> 97.4.
- `b` re-synced from `o` in the loop latch and after `o++` in the shadow loop: 97.9.
- Chained `_34` allocation in the cross-stadium pass: 97.92 -> 98.14.
dead ends:
- Eight declaration orders: 96.98 to 97.94.
next: none; the remaining difference is register numbering.

## fn_3_FA3C0
worked:
- Size terms ordered `s32, u16, f32, VecSrcDst`.
- Locals ordered `group, j, count, off`.
dead ends:
- Twelve size-term orders: 93.99 to 95.99. Eight local orders were tried.
next: none; the remaining difference is loop-counter register numbering.

## fn_3_F9E78
worked:
- Inline helpers `gardenActSetFrame` and `gardenActSetSpeed` with paired stores.
- `ACTSetAnimation` start frame as the literal `0.0f`.
- `idx + nBlockObj + 9` for the shadow index, and `int i` declared second.
next: the target's association of the shadow index, `(nBlockObj + idx) + 9`, is not matched yet.

## fn_3_F934C
worked:
- `Vec tmp` declared before `Vec disp`; cached `vel` and `pos` pointers.
- Reset branch as the then-block, with the condition `phase != 0 && (fabs <= 1e-6 || !(a < 0 || b < 0 || c < 0))`.
- `shadow = (u16)(nBlockObj + 9); shadow = objIndex + shadow;`.
- `1e-6` written as `1e-6f`, because the target pools `(double)1e-6f`.
next: the target loads `nBlockObj` and the objects through addi and `lhz`/`lwz 0`, with the address materialised; ours does not.

## fn_3_F8878
worked:
- Locals declared `delay, p, i`, chosen from six orders.
next: `i` / `delay` register swap, and the angle kept in f31 through a copy (`fmr f31, f1`).

## Open questions
- `fn_3_F8E20` is 100% in the report. The log last says exhausted at 98.28, with a `scale == 2` mismatch (`subfic`, `cntlzw`, `srwi.` in the target; `cmplwi` in ours). The log does not record what closed it. The same mismatch is noted in sta_c2 `fn_3_CE954` and bowser `fn_3_C3C2C`.
- The report shows `.bss` at 64.0% and `.data` at 99.87%. The log says the `.bss` size (0x108) and the `.rodata` size match, and the `.data` gap is the 4-byte section alignment tail. The `.bss` score is not explained in the log.
