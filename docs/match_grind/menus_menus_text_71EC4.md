# menus/menus/text_71EC4  (.text 90.25%, 15/31 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_73EFC | pending | 84.06 | graphics record access; no residual recorded beyond the rowRecord form |
| fn_2_73CBC | pending | 82.34 | fn_2_73B94 is inlined here; the early-return form cost this function |
| fn_2_73BF0 | pending | 96.08 | no residual recorded |
| fn_2_73B94 | pending | 91.30 | no residual recorded |
| fn_2_73994 | pending | 79.57 | (firstHandle + idx) + K is not folded into the base (same open question as text_744C8 fn_2_7630C) |
| fn_2_7308C | pending | 95.37 | phase helpers are hand copies; the target inlines the real helpers (see next) |
| fn_2_7302C | pending | 58.75 | target loop is not a counted ctr loop (b to the test, then cmpw i,bound; blt); the compiler keeps making a ctr loop |
| fn_2_72E54 | pending | 90.04 | no residual recorded |
| fn_2_72CB4 | pending | 90.00 | scene/address register swap with fn_2_72814 and fn_2_7293C |
| fn_2_72A88 | pending | 94.93 | no residual recorded |
| fn_2_7293C | pending | 89.51 | scene/address register swap with fn_2_72814 and fn_2_72CB4 |
| fn_2_72814 | pending | 90.00 | scene/address register swap with fn_2_72CB4 and fn_2_7293C |
| cssCheckSomethingAboutCharacters | pending | 96.09 | no residual recorded |
| fn_2_72594 | pending | 91.41 | no residual recorded |
| fn_2_7207C | pending | 83.86 | 1304 bytes with 4 cntlzw tests |
| fn_2_71F60 | pending | 92.94 | no residual recorded |

## Bool tests (file-wide)
worked:
- The target materialises `flag == k` (cntlzw or srwi.) before branching. This only works when the test reads the global (lbl_803CBBC4[i] or gameSetUpStep) through `(x == k) ? TRUE : FALSE`. The helpers selectionFlagIs and cursorLockStateIs do this.
dead ends:
- A local `u8 *flags = lbl_803CBBC4` pointer, a plain `!=`, or a helper taking the byte value all fold back to cmplwi.

## fn_2_7308C
worked:
- graphics records: index graphicsRelatedArray directly (GFX_RECORD), so `firstHandle + K` folds K into the base (addi base,8 / lwz 0x10). Kept here.
next: replace the hand-copied phase helpers with the real calls. The target inlines fn_2_72E54 with fn_2_72DDC (step 1), fn_2_728C0 with fn_2_72814 (step 2), fn_2_72A88 with fn_2_72A58 (step 3), and fn_2_72D60 with fn_2_72CB4 (step 0x47). The pairs 728C0/72D60 and 72814/72CB4 are byte-identical, so which of each the original called is a guess.

## fn_2_7302C
dead ends:
- for, while, break and bound-inline loop forms all give the ctr form (54-59%)
next: the construct is unknown. The loop must be written so the compiler emits the branch to the test first. Not found yet.

## fn_2_73994
worked:
- graphics records indexed through graphicsRelatedArray directly. Kept for fn_2_73994 and fn_2_73EFC (through rowRecord).
dead ends:
- Static_Stats table indexed inline, with no table local: 79. The int-parameter helper gfxRecord blocks the constant fold, so it is kept only where it scores better.
next: (firstHandle + idx) + K is still not folded. Same open question as text_744C8 fn_2_7630C.

## fn_2_73CBC
dead ends:
- changing the if/else chain of the inlined fn_2_73B94 to early returns cost fn_2_73CBC (reverted)

## fn_2_7207C
next: 1304 bytes with 4 cntlzw tests. Start with the bool test form (see Bool tests).

## Open questions
- lbl_803CBBC4 is the selection step flag array: [0] is the step id (1, 2, 3, 0x47), [2] started, [3] waiting, [4] done. It is enum-shaped, and no enum exists.
- FLAGS and the fn_2_7308C phase helpers: the pairs noted above are byte-identical, so the original call targets are not known.
