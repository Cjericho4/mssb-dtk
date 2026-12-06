# main/text/text  (.text 95.62%, 11/17 functions matched)
readability pass pending: fn_8000F3E8, somethingSetTexturePointer, fn_8000F4B8, text_initializeNewChannel, text_setSubstringIndices, text_setInsertedValues, practiceTextRelated, text_setPtrToWhereCharsAreStored, text_freeAllBlocks, text_freeBlock, initializeTextParameters

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8000F150 | pending | 97.23 | section base and entry pointer swap saved registers (r31/r30) |
| fn_8000F534 | pending | 93.58 | no open item recorded |
| fn_8000F8F4 | pending | 95.27 | no open item recorded |
| calculateTextBlockWidth | pending | 93.34 | no open item recorded |
| drawTransformedSprite | pending | 99.41 | no open item recorded |
| DrawText | pending | 92.79 | no open item recorded |

## fn_8000F150
worked:
- Objects in place of base plus offsets, and a `TextRenderEntry *` parameter: 95.31 -> 97.23.
dead ends:
- `lbl_800EE610 + screen`, a `screen` local, and a declaration-order sweep: all 97.20 (objdiff).
next: the section base and the entry pointer swap saved registers (r31/r30).

## DrawText
dead ends:
- Explicit FontMetricsTables* local at the top, or a ScreenTextPool* local: 82.98% (no pooling).
- Table pointer assigned before the loop, or per loop body: 82.97% and 82.99%. The base spills to the stack and reloads per site.
- Table pointer as the first statement (whole-function live range): 83.05%. The base spills to 0x30(r1) and spaceWidth stays in r14.
- Table pointer pooled correctly (one lis/addi pair): 82.96%. The pair sits where the assignment is, not in the prologue.
- spaceWidth as a volatile local: 83.47%, homed to the wrong slot. spaceWidth as a one-element array: byte-identical, scalar-replaced back.
- lbl_800E90F4 split as its own FontMetricsTables object: 84.37%, reverted. The target never names lbl_800E90F4; it reaches the same bytes as lbl_800E8F60 + offset.
- -opt nocse removes the speculative load hoist, but it drops the Matching siblings text_channel (100% to 88.26%) and text_block (100% to 99.54%), so the original build did not use it.
- -O3: 83.99%. It does not pool the base; the gain comes from elsewhere.
- -opt noschedule 56.94%, -opt nopeephole 78.73%, -opt nolifetimes 87.09%, -opt space 75.66%.
- Reordering the glyph fetch, the digit-path row/col pair, the bank0 temp, or computing `cell` first: byte-identical at 87.65%.
- mw_version sweep 1.0 to 3.0a5.x: no version beats the pinned default.
worked:
- Separate metric tables as their own objects: 88.17 -> 92.79.

## drawTransformedSprite
dead ends:
- p1/p2/p3 as declaration initialisers (`Vec* p1 = (Vec*)&c1;`): 95.08%.
- Reversed p3/p2/p1 assignment order: 99.10%.
- Texcoord store constants reordered: 99.21%. Merging the s and t chains into one statement: 99.34%, but the store order breaks.
- Local texMax/texMin, reassignment-then-chain, and 0x400 chained into the call argument: byte-identical to the baseline.
- DrawSprite_TexObj third parameter as u16, s16 or u32: byte-identical.
- Explicit extern f64 for the int-to-float magic constant (lbl_803CC4B0), with a union bit-pattern build: 97.57%. MWCC emits fsub plus frsp instead of fsubs.
- mw_version 1.2.5 and 1.2.5n: 53.36%. 1.3.2, 2.0 and 2.7: identical to the 2.6 default.
worked:
- Corner locals as Quaternion (0x10 stride, casts at the MultVec calls).
- p1/p2/p3 pointer locals assigned after the z-chain and used in the last three PSMTXMultVec calls.
- `Mtx trans; Mtx m;` declaration order (fixes the stack-offset swap).
- Quaternion locals declared in reverse order `c3; c2; c1; c0;` (fixes the corner offsets).
- `extern f32 lbl_803CC490` (0.0f) and `lbl_803CC4A8` (1.0f) in place of the literal floats. The instructions do not change, and the four @sda21 relocs take the target's names.

## calculateTextBlockWidth
dead ends:
- Style variable forms (named u8, int, u32, function scope, one shared local): 85.9% to 91.6%. The block-local form in the else branch was best.
- Forced (table + style) associativity at the lookup (`(&lbl_800E90F4[0][st])[row * 4]`): 89.32%. It matches the target's shape but scores 4 points lower.
- Moving the strings or bank23 load: 90.74% to 93.34%. The current position is the best of the tested ones.
- Removing the base, masked, or flag/code temporaries: no change, or byte-identical.
- `-sched off` is rejected by the compiler. `-O4,s` gives 83.40%. mw_version 1.2.5 and 1.2.5n give 71.23%. 1.3.2 to 2.7 make no change.
worked:
- Text pointer and style load hoisted out of the while loop.
- Block-local `st` for the width table lookups in the altFont == 0 path (91.64%).
- bank23 assignment placed after the style block, immediately before while(1), with the strings assigned above the loop (93.34%).

## Open questions
- `.sdata2` is 57.14%. It is the literal pool and has not been touched.
- `.data` is 98.45%. Every named object matches. The rest is the two switch jump tables, whose contents follow DrawText's code.
