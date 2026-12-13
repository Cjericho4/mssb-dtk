# main/Unknown/particle_effects  (.text 99.54%, 59/69 functions matched)
readability pass pending: fn_800340F4, fn_80034120, fn_800335EC; GX enum names in every draw function except minigamesGXStuff, fn_80033CC8 and fn_80033B58 (codegen-neutral, do in one sweep)

The 0x79A40-byte .bss now matches. The 1025 cosine entries end at 0x8017FD6C. The next 0x20C bytes have no known type. The rotation, inverse and view matrices start at 0x8017FF78, 0x8017FFA8 and 0x8017FFE0. The view matrix has 32-byte alignment. The four corners start at 0x80180010. Use the per-array declarations and check the symbols with nm. The layout follows nlopez99/mssb-decomp at 07169dc9d, a94c3534b and a84a9760d.

Before linking, recover .data, .sdata and .sbss. The float pools, extab and extabindex still differ. The group and node pools occupy 0x600 and 0x78000 bytes. Both use 0x60-byte records.

Functions are defined highest address first (`-inline deferred`), after the static inline helpers, the data and a forward-declaration block for all 69 functions. Insert new code at its address position. Each function that was inside a `#pragma dont_inline` range has its own on/reset pair; fn_800332B8 must stay `dont_inline` (callers lose 25 to 60 points when it inlines).

| function | status | pct | what is left |
|---|---|---|---|
| fn_80027968 | exhausted | 94.97 | `divwu` by 7 for the hop count; prologue frame; gfx+0x90 pointer form (3052 vs 3012) |
| fn_80031F34 | exhausted | 96.92 | `slwi` scheduled before `li r3,0x20` at the alloc call |
| maybeTexOrSpriteRelated | exhausted | 98.64 | register assignment after the depth sort, 1436 bytes on both sides |
| fn_8002B014 | exhausted | 98.19 | inlined sort's `n = count` copy before the alloc; list B link/removedTail registers |
| fn_80031034 | exhausted | 99.93 | Six depth-sort count uses differ. Target uses r22 and the object uses r27. |
| fn_8002B400 | exhausted | 98.78 | node[0x4E] zero from delay's register; delay/node register swap (1020 vs 1016) |
| fn_80030D88 | exhausted | 98.80 | arg copy `mr r5,r4` scheduled after the count load |
| fn_80029CC8 | exhausted | 98.84 | stack layout: proj at 0x34, texObj at 0x40 (target texObj 0x34, proj 0x54) |
| fn_80028F48 | exhausted | 99.02 | node r24 / prevTex r27 swapped against the target |
| spawnDaisyStarEffect | exhausted | 99.15 | lifeLo/lifeRange/delayLo registers; float callee-saved groups; spill slots |

## fn_80027968
dead ends:
- Every C form of the hop count divides by a constant through mulhw/mulhwu: u32 q, u32 hops, a `period = 7` local, `while (m--)`, `q += hops * -7` (93.81), a divCount(a, 7) helper as static or static inline. See docs/matching/unsolved.md.
- Half read straight into the vertices: 87.09. No second half computation: 91.71.
worked:
- `cur = *(u8**)(node + 4)` read before the node[0x59] ring update (from fn_80028628): 93.84 to 94.09.
next: a non-constant divisor read from memory (struct field or non-const static) is untested. Also open: target keeps gfx in r27 and the identity blob base in r20 with a 0x10 smaller frame, and walks pts/colors/widths with `addi` from gfx+0x90 (ours copies with `mr`).

## fn_80031F34
The stand-alone copy of the depth sort; fn_8002B014 inlines it twice and fn_80031034 and maybeTexOrSpriteRelated share its body through `sortNodesByDepth(head, count, Mtx)`.
dead ends:
- Allocation size as n * 16, count << 4, count * 8 * 2, (u32)count * 16: same.
- `n = count` inside the if: fn_8002B014 98.19 to 99.42, this function 96.92 to 96.00. Rejected trade (checked in check-ins 40 and 44).
- Early return guard: 97.38 here, fn_8002B014 94.48.
next: none. A spelling that gives the stand-alone the early copy and the inlined copies the late one was not found.

## maybeTexOrSpriteRelated
dead ends:
- Sort through sortNodesByDepth / fn_80031F34: 91.79 to 96.70. The sort is written out here (no inner count re-test or copy in the target).
- drawQuadVerts: 97.75 to 97.03. TextureBody index form: -1.65 (the target uses lhzx here).
- Corner stores through gfx->quad or q in any split: the compiler still folds every store to gfx+offset.
- tlutObj and sort temp declaration positions: no change.
worked:
- Keep the explicit sort. Call fn_8003403C and fn_80033CC8 inside the loop. Both inline. All 359 instruction mnemonics now agree.
next: check the live ranges at the sort. The target assigns alive to r24 and the node to r28. The current build uses r28 and r27.

## fn_8002B014
dead ends:
- One shared inline for the two list loops: does not apply. The lists decrement different count fields and call different callbacks directly.
- Removed-list init orders in both lists, a count local passed to the sort, block-local link/removed: 97.05 to 98.19. Sweep: 29 variants, nothing.
worked:
- u32 count (keeps the inline's own signed count test, as the target): 97.05, size 1004.
- List B `removedHead = removedTail = NULL`: 98.19.
next: none without the rejected fn_80031F34 trade.

## fn_80031034
dead ends:
- Reordering texture and sort locals did not recover the count register.
- The sort variants that align the register lower fn_80031F34 or fn_8002B014.
worked:
- Use SwirlParticle fields, unlink through the previous next pointer and share sortNodesByDepth.
next: Check the lifetime of the 12-bit count across the inlined sort without changing its other callers.

## fn_8002B400
dead ends:
- node[0x4E] = delay with every init spelling (`delay = i = 0`, `i = delay = 0`, separate, at declaration, after base1): 97.42 to 97.62.
- Block-local node for loop 2, a for loop: same. Sweep: nothing.
worked:
- desc fields signed (divw); second loop's angle steps by 1 and delay by 2 (behaviour fix); loop 1 do/while.
- Loop 1's 0x48 store written `= delay` with `delay = i = 0;`, and `s32 delay` declared before `s32 i`: 98.70.
next: none. Target zeroes node[0x4E] from delay's register r30; delay r29 vs r30 and loop-2 node r30 vs r29.

## fn_80030D88
dead ends:
- Count guard as an enclosing if, `!(count <= 0)`, a count local (96.64, 97.22 at the call), Vec* locals from the s32 args (98.74), a cfg local: no gain.
- Vec* parameters: fn_80027968 drops 93.84 to 93.73, so the s32 spelling stays.
worked:
- id parameter s32 (target re-truncates with clrlwi; callers declare int): 98.80.
next: none. The target copies arg2 to r7 and loads the count through it; ours schedules the arg1 copy after the load.

## fn_80029CC8
dead ends:
- proj declared first, after texObj, after eye, last, block-scoped: 98.40 to 98.44 (proj still lands below texObj). proj inside the corners struct: 97.38.
- Texture setup as an inline helper: 98.06. `proj.z = 0` before the perp stores: 98.30. A `Vec* perp` pointer: same.
worked:
- Projection depth is p.z (behaviour fix; the old draft read an uninitialised local).
- perp and quad as one `struct { Vec perp; Vec quad[4]; } corners` (the target holds &perp and &quad[1..3] in registers): 98.44. `scaleA / 2.0f`.
next: none. Target frame: tlutObj 0x10, p 0x1c, eye 0x28, texObj 0x34, proj 0x54, corners 0x60.

## fn_80028F48
dead ends:
- Texture block as a call to fn_80033B58(base, idx, 0, 0): 98.23 here and worse at every other texture site. The blocks are written out.
- Sweep: 85 variants; node/prev*/tex init order: 6 variants. Nothing.
worked:
- Returns `count == 0` (behaviour fix). Single `link = node;` at the loop bottom with `continue` after the removal. Alpha step read through `*(s8*)(node + 0x3D)` in both the test and the add. `hc = size * 0.5f; hs = hc * sin; hc = hc * cos`.
next: none. node r24 vs r27 and prevTex r27 vs r24, a pure swap.

## spawnDaisyStarEffect
dead ends:
- Float declaration orders: fully reversed 78.59; c/d/pos first 78.75; rad/c/d/pos first 78.27; a/b group last 98.84; turn group last 89.55. Whole list reversed or each group moved first/last (19 variants): 98.65.
- 24 orders of the life/delay declarations: inert. Angle as `2048 * (val / 360) + 0.5`: 98.07.
worked:
- velRange, velLo, scaleLo declared first and `sign` last; cs/sn locals; the radius form from spawnPeachStarEffect; ranges from the lo locals (`lifeRange = c[10] - lifeLo`).
next: none. Very order-sensitive; the current order is the best seen.

## Open questions
- Particle group type ids (0xF, 0xC, 0xA, 9, 6, 5, 4, ...) and priorities (0x80, 0x11, 0x12, 0x10) are enum-shaped; no enum exists.
- ParticleNode field names beyond pos/vel/acc/size/color are guesses from use; _28.._34 are unknown. The type-9 and type-0xA groups have no payload struct (raw +0x18/+0x24/+0x30/+0x40).
- `((u8*)&g_d_GameSettings)[0x55]` has no named field.
- lbl_803C5090 (fn_8002852C) is the fog/lighting block that debug/rep_0610.c views as a local `DbgFog`; no shared type.
- Caller prototypes differ from the definitions in harmless ways: fn_80027674 and fn_80031CA4 take s32 where callers pass pointers; debug/rep_0610.c declares fn_800330CC's float parameters in another order.
