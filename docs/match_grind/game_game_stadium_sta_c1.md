# game/game/stadium/sta_c1  (.text 99.66%, 48/49 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadBowserCastle | pending | 96.96 | Frame and spill match. The target keeps padSlot as a 32-bit value; ours is u16. Register numbering differs throughout. |

## loadBowserCastle
The target computes the second pad slot once (`addi r14, r29, 1` at the sixth animateBallRelated call) and keeps it live until the pad loop, where both `idx * 0x90` and `padSlot * 0x90` are hoisted. That extra live value is what fills all eighteen saved registers and forces the g_d_GameSettings address into 8(r1).
dead ends:
- A separate settings pointer does not cause the spill. With padSlot in place it is worse in every position tried (after the memsets as in sta_c3, at `n = 0`, before the mode test).
- padSlot as u32 or s32 (the type the target's code shows): 94.88, frame 0x70 but padSlot is spilled instead of the settings address, in every declaration order tried.
- padSlot as s16: 94.36. As u8: same as u16.
- `j = 0` before the mode test, at object 2's start, at the function's start, or `lbl_3_bss_9DE5 = j = 0`: no gain. The target's j shares the zero register of object 2's last stores.
- int instead of s32 (long) for j, k or n; n as u32; the tail loop on n, j or i: no gain. The target copies n into the tail loop's index (`mr r16, r30`); ours coalesces them.
- getCastleActor() inline helper (DK Jungle's getJungleActor) for the pad models, all models or every entries[] use, with s32/u32/int/u8 parameter: at most 96.89 and only with u8, which does not match the target's idx multiply.
- thwompCfg reused for the pad loop: no change.
- padSlot dropped for `idx + 1` at both uses: 95.31; frame 0x60 and no spill, so the target holds a separate 32-bit value.
- `j = 0` right after object 2's CTRLSetRotation or just before the mode test, with j as s32, int, u32, u8, s16 or u16: the object stores keep a volatile zero and j still gets its own `li` (96.83 at best; 95.00 with a u32 padSlot).
- `done = FALSE` after object 2's CTRLSetRotation, at object 2's end or beside `lbl_3_bss_9DE5 = 0`: 96.04 to 96.60.
- Declarations ordered by the target's registers (ids, n, idx, done, j, configs first, padSlot last), or its reverse: 96.67 to 96.79.
- Pad loop test written `!= 4` with the arms swapped: the block layout stays the same and, with a u32 padSlot, `padSlot * 0x90` is hoisted first as in the target, but padSlot is still spilled (94.83; 96.81 with u16).
- With that form and a u32 padSlot: 30 random declaration orders (at most 94.99); a `GameInitVariables* settings` local set at the start, after the memsets, at `n = 0`, after padSlot or before the mode test (94.25 to 95.38).
- permuter, 10 minutes at -j 2 on the 96.67 form: the best candidate hoisted a copy of o as a Control* before the mode test and used the stale copy in the thwomp loop (changes behaviour); the rest were noise (`lights[0, 2]`, `new_var = 3`).
- On top of the j change: the hazard loops indexing their tables directly, or through a config pointer declared inside each loop, give the same .text (94.79 with a u32 padSlot). The `!= 4` arm swap: 96.93 (94.95 with u32).
worked:
- Store the file indices in the shared collision structure. Use a separate animation slot for the pad.
- Keep the signed zero-fill loop and the table of prop offsets.
- Use the typed actor table. Advance the animation slot in the fire loop and derive the second pad slot from it.
- Clear the end flag before setting the second object. The effect address now reaches actRelated in r4.
- `padSlot = idx + 1` before the sixth animateBallRelated call, used for that call and the pad loop's second model (95.27 -> 96.10, frame now 0x70 with the spill at 8(r1)).
- n counted up from 0 with `n++` after each object, as loadDKJungle does (96.10 -> 96.67): the target keeps n in a register for `lbl_3_bss_9DE4 = n` instead of storing the constant 2.
- declarations in reverse order (96.67 -> 96.83).
- `o->_90b1 = o->hasShadow && o->triangles != NULL`, as the other stadium loaders write it, in place of the shadowBit local: same .text, one local fewer.
- The ACTActorRelated loop counts with j instead of i (96.83 -> 96.96). j's first live range is then that loop, so the compiler splits the thwomp loop's `j = 0` into a temp, and that temp shares the zero register of object 2's last stores as in the target. j in the anim or storeActorDrawArgs loop instead: 96.41.
next: only the u16 padSlot's extra `mr` differs at the opcode level. The target also hoists `padSlot * 0x90` ahead of `idx * 0x90` in the pad loop's preheader; ours hoists them in the other order with either padSlot width. The `!= 4` form fixes the hoist order; what is left is making the allocator spill the settings address temp instead of a 32-bit padSlot.

## Open questions
- CastleFireObj.pos starts at 0x9C. StadiumObject.pos starts at 0xA0. Check which other hazards use the earlier offset.
- Identify body part 4 in getAnimationCollisionOffset. The game status enum does not name 0x29.
- Check hazard types 4, 5 and 6, animation frames 0x19 and 0x1A, and the resource offset 0x3C4.
