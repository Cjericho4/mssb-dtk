# game/game/minigame/minigame_models  (.text 99.97%, 56/60 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| mm_SetBarrelColour | pending | 99.57 | The actor base and index use opposite operands of lwzx at +0x20. |
| mm_SetPiranhaBallColour | pending | 96.50 | The actor base and index get different registers at the indexed load. |
| mm_SetPiranhaColour | pending | 95.79 | The actor base and index get different registers at the indexed load. |
| mm_DrawThwompShadow | pending | 99.82 | The height calculation and quad corner setup use different float registers. |

## mm_SetBarrelColour
worked:
- Initialize the colour pointer from the barrel slot. Get the mesh from pmGetActor. This keeps the last colour read separate from the first two reads.
dead ends:
- Advance a barrel pointer and an actor pointer together. Assign the colour and mesh pointers after their declarations.
- Using the byte offset and integer base from pmGetFirstMesh changes the order of the barrel colour loads.
next: Check the lifetime of the colour pointer with a separate local for the first mesh.

## mm_SetPiranhaBallColour
dead ends:
- Change index signedness, step the actor pointer, reverse the pointer addition, or compute the byte offset and base as in pmGetFirstMesh.
next: Compare the order of the ball kind lookup and the mesh address calculation.

## mm_SetPiranhaColour
dead ends:
- The same actor lookup changes as mm_SetPiranhaBallColour leave the register assignment different.
next: Check the lifetime of the spawner pointer alongside the actor lookup.

## mm_DrawThwompShadow
dead ends:
- Reorder the scale, frame and vertex declarations. Use a two-dimensional UV table.
- Split the height multiplier into a separate statement. This changes the constant pool and loses matches.
worked:
- Scale both dimensions before halving them. Set the colour after the corner positions.
- Give the model part loop its own counter. Declare it after the model pointer.
next: Check the multiply operands at +0x74 and the f0 and f1 assignments at +0x22C to +0x258.

## Open questions
- The machine recoil float uses .bss 0xB6BC. The word at 0xB6B8 and the 64 bytes at 0xB6C0 have no direct references.
