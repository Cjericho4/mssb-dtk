# menus/menus/captain_select/captain_select  (.text 98.80%, 13/17 functions matched)
readability pass pending: captainSelect_setupCameraProjection, fn_2_166CC, fn_2_16664, fn_2_16460, onlySetPort1ToActiveOnInitialCapSSLoad, captainSelectScreenInputs, fn_2_15A90, loadNewCaptainModelOnCapSelectScreen, fn_2_150D0, captainSelect_randomizeCaptainForSlot, captainSelect_handleCursor, fn_2_14BB8, fn_2_14574
| function | status | pct | what is left (one line) |
|---|---|---|---|
| captainSelect_handleInputs | pending | 99.48 | three-term guard at line 332 one branch short; register renames |
| captainSelect_APress | pending | 99.74 | lis/addi base-pair order at the Challenge lookup and the second mapCaptain lookup |
| captainSelect_BPress | pending | 96.59 | aiPosSwapInputs test-then-clear lbzu form; call-site mask; operand order in one address block |
| checkForNewPlayer | pending | 94.43 | redundant second branch in the Challenge guard (4 bytes); load/compare scheduled above three stores |

## captainSelect_handleInputs
dead ends:
- Three-term guard at line 332 split into nested ifs: byte-identical.
- Same test on a cached local: folded away by MWCC.
worked:
- Shared captainSelectScreenInputs call inside the `||` block, label inside: 91.40 -> 94.65.
- Debounce counter as `lbl_2_bss_F410[cIdx4]++`, then re-read in the compare: 94.65 -> 95.48.
- Dead block as nested `if` on the global `lbl_2_bss_100B8[0x4A]`: 96.00 -> 97.10.
- `(u8)port` at the `||` block call site, not cached `p`: 97.10 -> 98.60.
next: Three-term guard at line 332. Only the nested split was tried.

## captainSelect_APress
dead ends:
- `u8 c = idx` at every index and compare site: 92.25 -> 91.67.
- `int c` holding `(u8)idx`: 94.53 -> 91.97.
- Spelling swap (`c` vs `(u8)idx`) at word-scaled sites: 94.53 -> 90.42.
- Challenge-branch reorder, `goto exit`, inlined temp: byte-identical.
worked:
- `u8 c = idx` after the Challenge block, used only where the target reuses the cached copy: 93.42 -> 94.53.
- `{ u8 a = idx; AnimateCharacter(a, ...); QueueCharacterAnimation(a, ...); }`: 92.25 -> 93.42.
- `captainIdx` retyped `s8` -> `int`: 90.46 -> 91.19.
- Guard pair merged into `||`, then if/else inverted: 91.19 -> 92.25.
next: Fresh per-instruction diff, then the lis/addi order at the two lookups.

## captainSelect_BPress
dead ends:
- `idx == 0` block written first as an early return: 0.0%.
- `u8 c = idx` moved after the first block: 93.39 -> 89.24.
- `unk46E0[c]` spelled `(u8)idx` at one site: 93.39 -> 91.40.
- Declaration position of `c`, explicit temp for the aiPosSwapInputs test: byte-identical.
worked:
- `idx != 0` block first with `goto exit`, idx == 0 code last: 0.0 -> 84.81.
- 1-player branch: `charSelectStruct` store before `unk4757` clear: 84.81 -> 89.42.
- `int other = (u8)idx ^ 1`: 89.43 -> 90.62.
- `u8 c = idx` for index and compare sites, inline `(u8)idx` at call arguments: 90.62 -> 93.39.
next: `aiPosSwapInputs[0xCF5D + c]` test-then-clear. Target keeps a plain base with the same displacement on load and store; ours uses lbzu. Not tried.

## checkForNewPlayer
dead ends:
- Challenge guard merged by `||`, with either of two partners: 93.70 -> 93.23 and 92.73.
- Challenge guard `goto exit`: byte-identical, 4-byte gap stays.
- `s8 newPlayerPort` retyped `int`: 88.18 -> 86.35.
- Port scan as `const u16 *` or struct view: byte-identical.
- Store reorder at the p2_CPU_match_code block: 93.55 -> 92.17.
worked:
- `lbl_2_bss_F410[5] = (... != 0)` as if/else, `== 0` arm first: 93.25 -> 93.27 (first if/else had the wrong polarity).
- Three-port scan as `for (i = 1; i < 4; i++)` with `break`: 88.18 -> 93.25.
- `prevID` re-read from `lbl_2_bss_F410[5]`, no cached `newID`: 84.80 -> 87.19.
- `prevID = -1; goto loopTest;` into the do-while: 87.19 -> 88.18.
- `charSelectStruct[0x80] = -1` moved first: 93.31 -> 93.55. `newPlayerPort = -1` hoisted: 93.55 -> 93.70.
next: Break the scheduling region before the p2_CPU_match_code block so the load/compare lands after the stores. Not tried.

## Open questions
- `lbl_803CBBC2` / `lbl_803CBCD0`: probably merged in symbols.txt. Fix needs a project-wide split.
- `AtBat_ButtonInput1` is a per-port 0x20-byte array. Retype touches camera.c; untested.
- Local prototypes to promote: fn_800B806C, fn_80052D70, makeLookAtMatrix, fn_8004D4F0, fn_2_16A74, cursorSndFx, fn_2_14220, add_or_RemoveCharToATeam.
