# menus/menus/text_94854  (.text 87.18%, 6/16 functions matched)
readability pass pending: fn_2_95F3C, fn_2_95B28, fn_2_95604, fn_2_948B8, fn_2_9486C, fn_2_94854

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_96D20 | pending | 90.79 | menuNumber stores: target stores [9] before [0] |
| fn_2_96AD4 | pending | 92.60 | target recomputes i+15 and i+21 per call; ours reuses them (one more saved register). Pair helper gives the same score; inner part as loops is worse (85.9) |
| fn_2_96698 | pending | 82.28 | no attempts logged in this file |
| fn_2_96118 | pending | 83.99 | no attempts logged in this file |
| fn_2_95FE0 | pending | 79.26 | no attempts logged in this file |
| fn_2_95E80 | pending | 90.72 | no attempts logged in this file |
| fn_2_95B78 | pending | 91.43 | no attempts logged in this file |
| fn_2_95654 | pending | 98.24 | no attempts logged in this file |
| fn_2_94A8C | pending | 81.77 | `(firstHandle + sel) + K` is not folded (same open question as text_744C8 and text_71EC4). Target loads lbl_2_bss_1033C after the state test |
| fn_2_9493C | pending | 86.45 | no attempts logged in this file |

## fn_2_96D20
dead ends:
- Source order, [0] stored before [9]: 90.45.
- A local for menuNumber: 89.4.
next: target stores [9] first. Try reversing the two stores.

## fn_2_96AD4
dead ends:
- Pair helper: same score. Inner part as loops: 85.9.
next: target recomputes i+15 and i+21 per call. Ours reuses them, which costs one saved register.

## fn_2_94A8C
next: fold `(firstHandle + sel) + K`. Target loads lbl_2_bss_1033C after the state test.

## Open questions
- gameSetUpStep.stepFlags[13][0] takes the values 0, 1 and 2. It is enum-shaped and no enum exists. The `stepStateIs(k)` helper stands in for the test.
- `(firstHandle + sel) + K` folding is an open question here and in text_744C8 and text_71EC4.
- fn_2_96AD4 indexes record i+16 with i left at 3 by the loop. Quirk kept and commented.
