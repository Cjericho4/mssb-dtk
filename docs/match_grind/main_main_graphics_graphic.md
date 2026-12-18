# main/main/graphics/graphic  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- configure.py builds the unit as Matching with `-cpp_exceptions on` and `-common on`: the unit owns g_Graphic as a common symbol (the split's `.bss ... common` range is the evidence, as for system/controller).
- objdiff shows extab 92.31% and extabindex 0% (7 entries against the target's 6, all index rows shifted): the plain static `configureDisplayCopy` gets an out-of-line copy with its own extab entry, which mwld dead-strips from the DOL. The helper has to stay a plain static defined above drawThreadMain, because its int-to-float conversion is what puts the bias double first in .sdata2. Believed inherent (the original most likely had the same stripped copy). Measured without success:
  - MWCC gives an extab entry to every function with a stack frame (the target's two frameless leaves have none). Every int-to-float conversion stores through the stack, so any earlier function doing it gets a frame and an entry: a leaf `static f32` y-scale helper above drawThreadMain kept extab 92.31 / extabindex 0.
  - An unreferenced static with the conversion is still emitted, with an entry (same scores).
  - `static inline` or non-static `inline` configureDisplayCopy above drawThreadMain: not compiled until inlined, .sdata2 50%, DOL fails.
  - drawThreadMain's viewport calls in a `static inline` helper (taking rmode, or taking the converted width/height): .sdata2 stays 50%; the literals are still pooled before the bias.
  - No real function precedes drawThreadMain in the split, so no game function can do the conversion earlier.
- Optional splits tidy (not applied): ending graphic's `.rodata` at 0x800E77FB and `.sdata` at 0x803CBAD4 (the rest is padding before the next unit) gave 100% in the objdiff unit view with 4 files OK; the report already scores both 100 without it.
- Draw callbacks receive the current node. Some menu callbacks still use a void parameter list.
- 0xFFFFFF in GXSetCopyClear is the max 24-bit Z value; libs/Dolphin/include/Dolphin has no GX_MAX_Z24 constant.
