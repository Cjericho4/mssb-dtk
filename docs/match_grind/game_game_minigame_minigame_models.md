# game/game/minigame/minigame_models  (.text 99.82%, 61/68 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| mm_UpdateWallBallBlocks | pending | 99.16 | The target calculates the 0x90 actor stride again after the bone scan. |
| mm_SetBarrelColour | pending | 87.63 | The final colour load uses a separate pointer in the target. |
| mm_FlashBombBarrel | pending | 99.77 | The actor base and index get different registers at the indexed load. |
| mm_SetPiranhaBallColour | pending | 96.50 | The actor base and index get different registers at the indexed load. |
| mm_SetPiranhaColour | pending | 95.79 | The actor base and index get different registers at the indexed load. |
| mm_SetPipeFrame | pending | 99.58 | The actor base and index get different registers at the indexed load. |
| mm_DrawThwompShadow | pending | 97.78 | The height calculation and quad corner setup use different float registers. |

## mm_UpdateWallBallBlocks
worked:
- Pass the wall category as the sequence number. Use the actor bone array and animation pipes directly.
dead ends:
- Call mm_ScanModelBones. Cast the index or use PM_ENTRY for the second lookup.
- A separate slot for the initial scan does not force the second multiplication. The compiler reuses the stride.
next: Check the index source across the two animation branches.

## mm_SetBarrelColour
worked:
- Step both actor and barrel pointers through their arrays.
dead ends:
- Store a pointer to the colour byte. Vary the actor index type.
next: Check whether each texture write calls a common frame setter.

## mm_FlashBombBarrel
dead ends:
- Change the signedness of the actor index. Step the pointer in the caller or in pmGetActor. Reverse the operands of the addition.
next: Look for the same indexed load in matched mesh callbacks.

## mm_SetPiranhaBallColour
dead ends:
- Change the signedness of the actor index. Step the pointer in the caller or in pmGetActor. Reverse the operands of the addition.
next: Look for the same indexed load in matched mesh callbacks.

## mm_SetPiranhaColour
dead ends:
- Change the signedness of the actor index. Step the pointer in the caller or in pmGetActor. Reverse the operands of the addition.
next: Look for the same indexed load in matched mesh callbacks.

## mm_SetPipeFrame
dead ends:
- Change the signedness of the actor index. Step the pointer in the caller or in pmGetActor. Reverse the operands of the addition.
next: Look for the same indexed load in matched mesh callbacks.

## mm_DrawThwompShadow
dead ends:
- Reorder the scale, frame and vertex declarations. Use a two-dimensional UV table.
next: Test a shared shadow quad helper with explicit half extents.
