# main/main/graphics/sprt  (.text 95.22%, 18/23 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| AllocateSprite | pending | 98.30 | The layer index and both bounds use different saved registers. |
| DrawSprite | pending | 94.53 | Retail compares vertex positions after the state updates. |
| fn_800B1EBC | pending | 99.62 | Texture ID and dimensions use a different register order. |
| fn_800B251C | pending | 92.91 | The compiler forms the pool member addresses in a different order. |
| fn_800B2854 | pending | 74.57 | The compiler hoists the projection column selection out of the layer loop. |

## AllocateSprite
worked:
- Round the size before assigning the remaining byte count. Use GDCurrentDL for both banks.
dead ends:
- Local order alone does not fix the rotation. Moving the entire grow loop into an inline helper leaves a call.
next: Check each memory move separately. The target keeps the layer index in r25 and the search bounds in r31 and r30.

## DrawSprite
worked:
- Use the GD prototypes and one inline per state update. Keep the dimensions at 32 bits through the draw call.
dead ends:
- An empty condition on the vertices disappears. Check the original at +0x6F4 before adding any vertex reads. The fan caller supplies a variable count.
next: Identify what consumed the color and position checks. The target tests x and y for three vertices and x for the fourth.

## fn_800B1EBC
worked:
- Count texture palette blocks in powers of two. The loop at 0x800B1F8C reads +0x18 and doubles r5 until 16 times r5 covers the entry count. GDLoadTlut takes r5 as its third argument.
dead ends:
- Local copies of ID, width and height and an inline scale helper leave register differences.
- An ID local declared before or after map, initialised or assigned: same code. `map - 1` for the first index 97.18. ID as u32, map as s32: same code. ID as u8/u16 96.4, s8/s16 98.11. Dimensions as s32 98.88, u16 97.46.
- The body as a static inline with its parameters in four different orders: 99.26 for every order.
next: The target keeps the ID in r30 and the dimensions in r28 and r29. Check the map argument in the caller.

## fn_800B251C
worked:
- Use the pool base as a local. Restore the optional per-layer lengths while walking backwards. Reset the cursor after adjusting the start.
dead ends:
- Separate pointers to each array give a different address sequence.
next: Check for a shared rewind routine with fn_800B2854.

## fn_800B2854
worked:
- Copy size to a local after memcpy. Halve the local before finding the second buffer. Initialize both display lists before each projection.
dead ends:
- Computing size / 2 twice lets the compiler reuse the first result. Holding the projection base across the loop drops the second load.
next: Compare projection setup with fn_800B27DC. The target keeps the column calculation inside the loop.

## Open questions
- The .bss pool spans 0x802FE8B8 to 0x803009F8. The 0x40 bytes before the render states have no confirmed type. Keep the existing .bss boundaries until the link order permits a split.
- The .sdata2 constants are present in a different order. The target places the signed conversion before the file name.
- Check local declarations of fn_800B21A8 and fn_800B0D28 across game and menus before unifying the headers.
