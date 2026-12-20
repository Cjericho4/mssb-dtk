# main/main/graphics/sprt  (.text 97.52%, 20/23 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DrawSprite | pending | 99.76 | The merged dirty flag sits in r6 instead of r30; hdr and size swap r27/r29 on the append path. |
| fn_800B251C | pending | 92.91 | The target addresses the pool objects through MWCC's data pool, which needs a .bss change. |
| fn_800B2854 | pending | 78.29 | Same pool addressing as fn_800B251C. |

## DrawSprite
worked:
- Use the GD prototypes and one inline per state update. Keep the dimensions at 32 bits through the draw call.
- The vertex tests are two inlines that return the dirty flag they were given on both paths (spriteCheckColor, spriteCheckCorners). MWCC keeps the compares and drops the branches, as the target does: one `cmplwi` on the first colour, x and y for three corners, x for the fourth, with 0.0f reloaded for each corner.
- `!tex` in the textured test gives the target's `cntlzw`; `tex == NULL` gives `neg` + `cntlzw`.
- `(s32)prim == GX_QUADS` gives the target's signed compare.
dead ends:
- The same tests as plain statements, empty `if` bodies, a dead flag assignment, an empty inline call, `do { } while (0)` with breaks, or inlines that return a constant nobody reads: MWCC removes them all.
- A `for` loop over the four vertices keeps the compares but loads 0.0f once and tests y on the fourth vertex.
- For r30: passing `changed | dirty`, merging before the call, merging inside the inline, one inline nested in the other, the result routed through `changed`, both declaration orders. All leave the merged flag in r6.
- For r27/r29: a block-local size, the command pointer reused for the header.
- All 720 orders of the six local declarations: same code.
- The colour test written in DrawSprite itself as `if (...) dirty = changed; else dirty = changed;` after `changed |= dirty`: the copy appears as in the target but into r6, and before the compare.
- decomp-permuter, 13 minutes at -j 12 from the 99.76 base: nothing usable (best candidate changed behaviour).
- Use a second header pointer for the value after spriteReserve. The reserve can move the display list. This puts the new pointer in r29 and the append size in r27. A probe with the colour test between two copies of the merged expression also put the move at the correct instruction. That repeated expression is redundant. Do not use it as the final source.
next: the probe differs only at instruction indices 449, 511 and 522. The move, load of 1 and comparison use r6 instead of r30. Check the lifetime of the command pointer in the texture update. It also uses r30.

## fn_800B251C
worked:
- Use the pool base as a local. Restore the optional per-layer lengths while walking backwards. Reset the cursor after adjusting the start.
dead ends:
- Separate pointers to each array give a different address sequence.
- The six pool symbols used directly while they are only `extern` at that point: 83.5 (each address is formed on its own).
- One global struct for the whole pool, or the handles plus one struct for the rest: MWCC does not pool one or two objects (86.3, 86.8).
next: see "Pool addressing" below.

## fn_800B2854
worked:
- Copy size to a local after memcpy. Halve the local before finding the second buffer. Initialize both display lists before each projection.
dead ends:
- Computing size / 2 twice lets the compiler reuse the first result. Holding the projection base across the loop drops the second load.
next: see "Pool addressing" below. Retry the size and projection spellings after that change; they were measured on the struct-pointer form.

## Pool addressing
The target forms every pool address as `addi rX, r31, offset` from lbl_802FE8B8 (`addi r29, r31, 0x0` for the handles, then 0x60, 0x340 and 0x1e40) and adds the index afterwards. MWCC emits that only for separate .bss objects defined above the function, where it pools them. A probe with the six definitions moved above the functions and the `SpritePool` cast removed gave fn_800B251C 98.4 and fn_800B2854 84.5 (objdiff-cli figures), with only register numbers and pool offsets left in fn_800B251C. It was not kept:
- MWCC lays pooled objects out in order of first use in code and puts unused ones last, in reverse definition order. Definitions at the top gave lbl_802FEBF8, lbl_802FE918, lbl_802FE8B8, lbl_803006F8, then the two unused objects, so the pool offsets and the link order are wrong.
- The target order is the address order, with lbl_802FEBB8 (never referenced) and lbl_802FF978 (referenced only by the .sdata initializer) in the middle. First-use order cannot produce that unless lbl_802FEBB8 belongs to lbl_802FE918 and lbl_802FF978 to lbl_802FEBF8, and something before selectSpriteRenderState uses handles, projections, states and lists in that order.
- selectSpriteRenderState must keep two separate `lis`/`addi` pairs, which it does when it references only two pool objects.
What this needs: the .bss definitions moved above their uses, and probably `symbols.txt` sizes merged (lbl_802FE918 0x2E0, lbl_802FEBF8 0x1B00).

## Open questions
- The .bss pool spans 0x802FE8B8 to 0x803009F8. The 0x40 bytes before the render states have no confirmed type. Keep the existing .bss boundaries until the link order permits a split.
- The .sdata2 constants are present in a different order. The target places the signed conversion before the file name.
- Check local declarations of fn_800B21A8 and fn_800B0D28 across game and menus before unifying the headers.
