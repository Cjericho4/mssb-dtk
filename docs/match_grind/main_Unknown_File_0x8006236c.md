# main/Unknown/File_0x8006236c  (.text 98.01%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| SetMenuNumber | pending | 98.01 | superstar scan loop: target keeps found in r5 and runs a stride-8 counter in r4 (li r4,0; addi r4,r4,8; mtctr 6); ours has no counter, so two instructions are missing and later branch offsets are off by two |

## SetMenuNumber
worked:
- superstar scan as 6 iterations of 9 checks, with `*++p` pre-increment loads (lbzu form): 79.42
- tail as `if (code != 2 && code != 3) { conditional fn_8006CF6C insert; teamManagement insert } else { scout/star block }`: 98.01
- `if (found) menu = 4; else menu = 3;` (kept, matches the target's branch)
dead ends:
- flat 54-byte loop with break: 75.38
- 6 x 9 unrolled checks with p++ after each check: 75.38 (lbz with displacement; the target uses lbzu)
- scout/star block placed first in the tail: 79.42 (layout wrong)
next: an explicit index for the stride-8 counter (for example `for (j = 0; j < 0x30; j += 8)`, or an explicit offset). Try this before changing declaration order.

## Open questions
- extab (@etb_80006388, 8 bytes) and extabindex (@eti_800080AC, 12 bytes) score 0%. This object has no extab or extabindex entry for the function. The target's frame is flagged "Large Frame: Yes". This may be a compiler-flag or frame-shape question.
- The g_d_GameSettings._06 != 2 guard is left as a literal. The header says 1 is Menu and 2 is InGame, Minigame or Practice. No enum exists for the field.
- Menu values 0x16, 3 and 4 have no enum in the repo. Left as literals.
- aiPosSwapInputs._CF5F[0xCF70 - 0xCF5F] is an unnamed byte at 0xCF70. It is a candidate for a named field in UnknownHomes_Static.h.
- The meaning of the superstarUnlocked[0..53] scan (6 groups of 9) and of the check at superstarUnlocked[0xE4] is not identified.
