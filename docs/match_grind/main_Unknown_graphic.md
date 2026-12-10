# main/Unknown/graphic  (.text 86.04% report, 3/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| drawThreadMain | pending | 99.63 | no note in primary log |
| addDrawCallback | pending | 50.00 | no note in primary log |
| fn_800A7E00 | pending | 82.71 | no note in primary log |
| fn_800A7F10 | pending | 77.42 | no note in primary log |
| initRenderMode | pending | 85.33 | no note in primary log |

## fn_800A7F10
dead ends:
- Overscan adjust in the true branch only, then one shared configureDisplayCopy() call after the if: 48.73 (reverted).

## drawThreadMain
dead ends:
- Declaration order of node, link and rmode (six orders at block and function scope), reversed compare, nested ifs, function-pointer local, u32 node, phase local, mask spelling: no gain.
worked:
- Render-thread loop: OSSleepThread, viewport (jitter when field_rendering), callback-list walk, OSSignalSemaphore.
- Callback walk written as `while (1) { link = node->link; if (link == 0) break; ... }`.
next: swap the node and link temporaries between r3 and r4 (the target puts link in r3). The .sdata2 literals this function reads are shared with File_0x800a80e8, so the unit needs a merge before it can flip.

## Open questions
- g_Graphic's type moved to include/Unknown/graphic_state.h (GraphicState) so File_0x800a7ad8.c can share it; graphic.h stays free of Dolphin/os.h because its includers declare OS functions with clashing signatures.
- fn_800A7BAC (end of File_0x800a7ad8, 0x800A7BAC) sets drawPhase and wakes wakeQueue for drawThreadMain; it is likely this unit's head.
- .sdata2 is 50%. The target has the int-to-float magic double first, then 0.0f and 1.0f. Ours has 0.0f, 1.0f, then the double. The pool follows which function first uses each literal, so this is a code issue, not data.
