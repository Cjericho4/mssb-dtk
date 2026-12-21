# game/game/stadium/sta_c1  (.text 99.96%, 48/49 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadBowserCastle | pending | 99.67 | The clique, thwomp and fire registers match. Left: the u16 padSlot's extra `mr r5`, and the pad loop's done/j registers (ours colour j last). |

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
- The old named shadowBit local in objects 1 and 2 (one shared or one each), with u16 or u32 padSlot: the frontend turns it back into the same temps, so the same .text and spill choice.
- Casts on the insertSceneTask and addGraphicsElementToScene arguments: no change.
- A second variable for the slot (a u16 copy for the call and a u32 for the pad loop, a copy made before the pad loop, or one variable per call argument): the copies are folded and a u32 padSlot is still spilled.
- The sixth call with `idx + 1` in one or both arguments, padSlot set after the call: no gain. `padSlot = idx; padSlot++`: 95.51, no spill.
- The settings address in a local forced to memory: volatile gives a single colouring round with a different register order (95.90); a one-element array or an inline that takes its address still spills padSlot.
worked:
- Store the file indices in the shared collision structure. Use a separate animation slot for the pad.
- Keep the signed zero-fill loop and the table of prop offsets.
- Use the typed actor table. Advance the animation slot in the fire loop and derive the second pad slot from it.
- Clear the end flag before setting the second object. The effect address now reaches actRelated in r4.
- `padSlot = idx + 1` before the sixth animateBallRelated call, used for that call and the pad loop's second model (95.27 -> 96.10, frame now 0x70 with the spill at 8(r1)).
- n counted up from 0 with `n++` after each object, as loadDKJungle does (96.10 -> 96.67): the target keeps n in a register for `lbl_3_bss_9DE4 = n` instead of storing the constant 2.
- declarations in reverse order (96.67 -> 96.83).
- `o->_90b1 = o->hasShadow && o->triangles != NULL`, as the other stadium loaders write it, in place of the shadowBit local: same .text, one local fewer.
- A separate u16 argument for the sixth animation call, a saved first slot, a shared zero for the thwomp counter and alternative settings pointer lifetimes did not fix the spill. Keep the 16-bit slot until the settings address spills at stack offset 8.
- The ACTActorRelated loop counts with j instead of i (96.83 -> 96.96). j's first live range is then that loop, so the compiler splits the thwomp loop's `j = 0` into a temp, and that temp shares the zero register of object 2's last stores as in the target. j in the anim or storeActorDrawArgs loop instead: 96.41.
- The hazard loops index their tables directly, a `CastleFireObj* fire` carried beside o through the fire loop (`fire = (CastleFireObj*)o` before it, `fire = (CastleFireObj*)++o` at its end) holds the fire-object stores, and the declarations run o, fire, ids, ..., idx, fireCount, animCount, done (96.96 -> 99.67). fire and o never interfere, so fire takes o's register and its copy disappears; in the last colouring round it is the extra neighbour that holds files, idx, n and ids back until the rest are pushed. A copy made inside the loop body is folded away by copy propagation and does nothing.
next: the pad loop. The target colours j (r16) before done (r17), then rodata r18, starPads r23, the table pointer r24, idx * 0x90 r25, padSlot * 0x90 r26. Ours pushes j in the same pass as the invariants, so it gets r26. In the target's pad preheader `mr r16, r17` comes before `mulli r25, r29, 0x90`, so j is live across idx's last use there; ours computes idx * 0x90 first. Then the u32 padSlot, which still needs the settings address to be the round-1 spill candidate.
allocator notes (measured by tracing mwcceppc GC/2.6 on this function):
- Opcodes: only the u16 padSlot's extra `mr` differs. With a u32 padSlot the `!= 4` arm swap also gives the target's pad preheader order (`padSlot * 0x90` before `idx * 0x90`).
- Round 1: the fire loop holds 19 long-lived values for 18 saved registers. The spill candidate is the lowest cost/degree. padSlot has degree 36 and the settings address 33, because padSlot is live across four coalesced temps that settings is not (the insertSceneTask and addGraphicsElementToScene argument temps and the && results of objects 1 and 2). u16 padSlot costs 7 (the extra `mr` is a third read), so settings (cost 5) is pushed first and spilled, as in the target. A u32 padSlot costs 5 and is spilled instead.
- Round 2: the 18 values left form a clique, each of degree 29 (17 values and 12 machine registers; the spill code makes r1 live). After the padSlot candidate the rest are pushed in vreg order, so registers run from r31 down in reverse vreg order. The target colours ids r31, n r30, idx r29, files r28 first, so those four needed one more neighbour than the others when the others were pushed. A node can stay that long only if it is in the 29-core with the clique, which no thwomp or pad value is (they reach 28 at most). The carried fire pointer is such a node: adjacent to every clique value but o. With o numbered above it and files < idx < n < ids below it, files, idx, n and ids are skipped while fire is unpushed, fire is pushed, o and the rest follow, and the four come last. o is then coloured r15 and fire reuses r15.
- Indexing a hazard table directly turns its config pointer into an induction temp numbered after that loop's done and j temps: the target's order for the thwomp and fire groups (done, j, table pointer, then the backend invariants).

## Open questions
- CastleFireObj.pos starts at 0x9C. StadiumObject.pos starts at 0xA0. Check which other hazards use the earlier offset.
- Identify body part 4 in getAnimationCollisionOffset. The game status enum does not name 0x29.
- Check hazard types 4, 5 and 6, animation frames 0x19 and 0x1A, and the resource offset 0x3C4.
