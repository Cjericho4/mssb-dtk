# game/game/stadium/sta_c4  (.text 99.22%, 25/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_FB3D8 | pending | 97.68 | Register numbering in the fountain draw loop. |
| loadPeachGarden | pending | 98.14 | Register numbering and two .data and .bss base loads. |

## fn_3_FB3D8
worked:
- `j <= 20`, cached `center`, `min > x` and `max < x` compares, `maxX = -minX` (the target negates at run time), and ring vertices as single `GX_WRITE_F32` writes: 85.8 -> 92.6.
- Inner-loop vertices through `GXPosition3f32`, `GXColor1u32` and `GXTexCoord2f32`: 95.8.
- `GardenView` with the view matrix inline and no `m` local: 96.8.
- Stack order `delta, step, tlut, tex, ringUV`, and a separate `out` pointer copied from `dst` per spoke: 97.7.
dead ends:
- Float declaration order and initialisation shape: no effect.
dead ends:
- Changing the allocation size to a product of UV and Vec sizes and using s32 loop indices leaves the same registers.
next: Check the lifetimes of grid, dst and spoke at the first vector calls.

## loadPeachGarden
worked:
- `GardenData *data` local, the `GARDEN_ANIM_TABLE` macro (no `animTable` local; the target materialises hugeAnimStruct after ActorObjectInitTable), and a cached `wave` pointer: 92.0 -> 97.4.
- `b` re-synced from `o` in the loop latch and after `o++` in the shadow loop: 97.9.
- Chained `_34` allocation in the cross-stadium pass: 97.92 -> 98.14.
dead ends:
- Eight declaration orders: 96.98 to 97.94.
dead ends:
- Using separate references to blocks and the hit table changes the data base.
- A combined 52-slot union over the file IDs and cameras adds an address calculation in fn_3_FBCD0.
next: Check whether the file ID array and crowd table pointers belong to separate scopes.

## Open questions
- `fn_3_F8E20` is 100% in the report. The log last says exhausted at 98.28, with a `scale == 2` mismatch (`subfic`, `cntlzw`, `srwi.` in the target; `cmplwi` in ours). The log does not record what closed it. The same mismatch is noted in sta_c2 `fn_3_CE954` and bowser `fn_3_C3C2C`.
- The report shows `.bss` at 64.0% and `.data` at 99.87%. The log says the `.bss` size (0x108) and the `.rodata` size match, and the `.data` gap is the 4-byte section alignment tail. The `.bss` score is not explained in the log.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads use bytes at offsets 0x3FA and 0x40E from blocks. These overlap the object IDs and first camera slot. Keep this retail behavior separate from the question of how to model the data.
- The first group reads the entries immediately before vertexOffsets and hazardData. The same allocation contains all four arrays and starts cleared.
