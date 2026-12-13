# game/game/stadium/sta_c4  (.text 99.22%, 25/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_FB3D8 | pending | 97.68 | Register numbering in the fountain draw loop. |
| loadPeachGarden | pending | 98.14 | Register numbering and two .data and .bss base loads. |

## fn_3_FB3D8
dead ends:
- Float declaration order and initializers do not change the allocation.
- Computing the buffer size from the UV and Vec types or using s32 indices leaves the same registers.
worked:
- Cache center. Test j <= 20 and compare each minimum and maximum directly. Negate minX to initialize maxX.
- Use GX_WRITE_F32 for the ring vertices. Use GXPosition3f32, GXColor1u32 and GXTexCoord2f32 inside the loop.
- Keep the view matrix in GardenView. Declare delta, step, tlut, tex and ringUV in that order.
- Copy dst to out at the start of each spoke.
next: Check the lifetimes of grid, dst and spoke at the first vector calls.

## loadPeachGarden
dead ends:
- Reordering declarations or separating the block and hit table pointers changes the data base.
- A combined 52-slot union over the file IDs and cameras adds an address calculation in fn_3_FBCD0.
worked:
- Cache data and wave. Read GARDEN_ANIM_TABLE directly after ActorObjectInitTable.
- Set b from o at the loop end and after the shadow loop increments o.
- Chain the allocation of _34.
next: Check whether the file ID array and crowd table pointers belong to separate scopes.

## Open questions
- The spray pause flag ends at .bss 0xB665. The use of the next four words at 0xB668 is unknown.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads overlap the object IDs and first camera slot at offsets 0x3FA and 0x40E from blocks.
- The first group reads the entries before vertexOffsets and hazardData. Confirm how the cleared allocation groups all four arrays.
