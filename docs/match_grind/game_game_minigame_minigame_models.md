# game/game/minigame/minigame_models  (.text 99.99%, 57/60 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| mm_SetBarrelColour | pending | 99.57 | The actor base and index use opposite operands of lwzx at +0x20. |
| mm_SetPiranhaBallColour | pending | 98.00 | The table pointer, the entry offset and the entries address use r7, r4 and r6. The target uses r4, r7 and r0. |
| mm_SetPiranhaColour | pending | 97.37 | The table pointer, the entry offset and the entries address use r7, r4 and r7. The target uses r4, r8 and r0. |
| mm_DrawThwompShadow | pending | 99.82 | The height calculation and quad corner setup use different float registers. |

## pmGetActor
worked:
- Form the entry's byte offset as a pointer and add the entries address to it as an integer, reassigning the entries local. The lwzx then takes the offset first and the base second, as the target does. This matched mm_SetPipeFrame and mm_FlashBombBarrel.
- Reassign the table pointer to its entries instead of a separate entries local. The g_Minigame and table address registers in the two piranha callbacks then match (96.50 to 98.00, 95.79 to 97.37).
dead ends:
- Any single-expression form, an inline parameter or an inline return value for the entries address: the 0x34 folds into the load displacement. Only a reassigned local keeps the separate addi.
- Integer addition in either operand order, `e += idx`, `e = idx + e`, `e = &e[idx]`: the lwzx keeps the base first.
- A reassigned offset local (`idx *= 0x90`, a separate int or u8* local) with the entries local: same code as the reassigned entries local.
- An entries local reassigned to the sum (the first matching form), a pointer walked from &hugeAnimStruct through the table to the entries, an offset local declared first, `idx *= 0x90`: no better than the reassigned table pointer.
- With the reassigned table pointer: `idx *= 0x90` or a reassigned offset local placed first: same code. A null entry pointer stepped by idx as the offset: back to 96.50 and 95.79. The piranha callers (mesh, frame, kind or model local): same code.
- mm_SetPiranhaBallColour written out with no helper, 198 combinations: the table pointer as ActorObjectTable*, ActorObjectEntry* or u32 reassigned to its entries; the offset inline, as a reassigned int or as a stepped null entry pointer; the frame inline, through a reassigned index or a reassigned frame local; every statement order; the sum in the final expression or assigned back. Best 98.00, the same as the helper.
- `table += 0x34` as bytes or as an integer, a result pointer reassigned with a single-assignment entries local, an out-parameter inline, a comma expression: the 0x34 folds.
- Single expressions in 14 more operand orders and casts (`idx * 0x90 + TABLE + 0x34`, the table as u32 or int, the entries member, a 0x34-byte header struct plus one, an array-pointer cast): the 0x34 folds (48 to 74 on the callbacks).
- The plain stepped pointer `e = PM_ACTORS->entries; e += idx; return e->actor;` (also `e = idx + e`, or a byte pointer stepped by `idx * 0x90`): keeps the separate addi with the base first in the lwzx. mm_SetPipeFrame 99.58, mm_FlashBombBarrel 99.77, the piranha callbacks 95.79 and 96.50. It reads better than the current form but costs two matched functions.
- The offset as the variable with the entries address added inline (`off += (int)PM_ACTORS->entries`, as int, u32, u8* or the parameter): folds. `u8* p = entries; idx *= 0x90; p = (u8*)idx + (u32)p;`: the two matched callers stay at 100, the piranha callbacks 95.79 and 96.50.
- mm_SetPiranhaBallColour caller forms against four helper forms (a g_Minigame pointer local, a ballKind pointer, a PPState pointer, a mesh or actor local, a colour table local, pointer arithmetic for the index): same code. A ball index local: 92.25.
- The target has two shapes in this unit. The five callbacks that take the actor index as their parameter read `offset[table + 0x34]` (`addi r0, rTable, 0x34; lwzx rD, rOffset, r0`). Every other site reads `table[offset + 0x34]` (`addi r0, rOffset, 0x34; lwzx rD, rTable, r0`), which PM_MODEL gives.
next: The target keeps the table pointer in the register of the hugeAnimStruct address and forms base + 0x34 in r0 just before the load, like an expression temporary. Find a form where the offset is the reassigned local and base + 0x34 stays unfolded in the same statement.

## mm_SetBarrelColour
worked:
- Initialize the colour pointer from the barrel slot. This keeps the last colour read separate from the first two reads.
- Step a local entry pointer by idx in the function. With the shared pmGetActor the score drops to 85.54.
dead ends:
- Advance a barrel pointer and an actor pointer together. Assign the colour and mesh pointers after their declarations.
- With the reassigned table pointer in pmGetActor the helper form scores 85.69: g_Minigame again takes r0.
- With pmGetActor: mesh declared before the colour pointer, direct barrel reads, no mesh local, the offset form written out in the function. All 29 to 86.
next: Same register question as the piranha callbacks. Retry pmGetActor here once they match.

## mm_SetPiranhaBallColour
dead ends:
- A mesh, model, frame, kind, table or ball index local, in either order, and pmGetActor written out in the function: same code or worse (90.75).
- For the ball callback, varying the table type, the 0x90 stride expression and the point where the code adds 0x34 gave only ten instruction sequences. None recovered the retail register order.
next: See pmGetActor.

## mm_SetPiranhaColour
See [mm_SetPiranhaBallColour](#mm_setpiranhaballcolour).

## Open questions
- Actor slot 0xE9 is the first of the four pipes (mm_SetPipeFrame, the loop over 0xE9 + i, mm_LoadModelAsset and FX(0xE9)). No name exists for the slot base or the pipe count, and lbl_3_data_226BC maps pipe 0 to 3 to a mesh frame with entry 4 as the fallback. Enum-shaped, none invented.
- pmGetActor reassigns the table pointer to its entries and adds the entry's byte offset to it as an integer. It gives the target's operand order, but it is not a shape a reader would expect. mm_SetBarrelColour steps its own entry pointer because the helper costs it 14 points.
- Star Dash dispatches Thwomp states 1 and 5 to Hover and Rise. The shared header has no corresponding enum.
- The machine recoil float uses .bss 0xB6BC. The word at 0xB6B8 and the 64 bytes at 0xB6C0 have no direct references.
