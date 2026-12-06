# main/Unknown/File_0x80049220  (.text 83.09%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| controlOptionsScreen | pending | 83.09 | first half: target loads `lis r4 Static` before `lis r5 g_d_GameSettings` (ours swaps); r6/r31 roles differ; zero stores at 0x8/0xa missing; the 0x5E guard branch sense; `processed & 8` kept in r6 in the target |

## controlOptionsScreen
worked:
- controller input copy as a local controllerInputStruct, assigned field by field. This frame (0x20) matches the target.
dead ends:
- `u16 inputs[3]` array: optimised away, frame 0x10, no gain
- whole-struct assignment (compiles to an lwz/stw copy): 81.44 (reverted)
- early return guard instead of the nested `if (found)`: 83.00, same score (reverted)
next: keep the `= {0,0,0}` initialiser so the zero stores at 0x8/0xa appear, reorder the Static and g_d loads, and check the branch sense of the 0x5E guard.

## Open questions
- gameSettingsLeftRightPressed is declared `void (void)` in include/Unknown/File_0x80049d8c.h, but the target calls it with (dir, idx). This file declares its own two-argument prototype. The definition in src/Unknown/File_0x80049d8c.c should take the two arguments. That is a sibling file.
- gameSetUpStep has no shared header declaration. It is declared here as `extern u8 gameSetUpStep[];` and indexed raw ([0x5D], [0x5E]).
- gameSettings (GameSettingsScreenState) has no named fields at 0x36 or 0x65..0x69. They are accessed as raw bytes.
- menuNumber[0], [8] and [9] hold the 0x14 and 0x6 values. These look like a menu-id enum, which the repo does not define. Left as literals.
- sndFXRelated ids (0x8, 0x4, 0x200), the sndFXStartEx id 0x1B7 and its pan 0x3F are literals. No SND_FXID names found.
