# main/Unknown/team_management_screens  (.text 99.36%, 16/21 functions matched)
readability pass pending: fn_80059458, teamManagementGraphics_fieldingAlignmentScreen, fn_8005B760, challengeTeamManagementRelated, teamManagementGraphics_fieldingAlignmentInfo, teamManagementGraphics_battingOrderInfo, fn_8005C5C4, fn_8005C830, fn_8005DE14, fn_8005EC88, fn_8005F734, fn_8005F9D0, fn_8005FCA0

| function | status | pct | what is left (one line) |
|---|---|---|---|
| starMissionRelated1 | pending | 99.94 | Registers in the mission description lookup |
| battingOrderProcessInputs | pending | 99.95 | r26 and r27 exchanged in the text block loop |
| teamManagementGraphics_battingOrderScreen | pending | 99.74 | Saved global bases differ |
| fn_8005CCE4 | pending | 95.27 | Pointer-base reuse, register assignment and load scheduling in stat and superstar loops |
| teamManagementGraphics_steadyState | pending | 99.88 | Volatile registers in the inlined teamManagementShowScoutFlags (playedFlag r4 vs r7) |

## Team state
Use the local view through offset 0xCFA5. The compiler now reuses the port base across the team fields. A full-sized view changed the store order and the star menu reload.

## starMissionRelated1
Load the tracker first, then read the variant, requirement row and class. Keep the cursor in a signed local for the mission lookup.
The remaining mismatch starts at +0x424. The target uses r4 for the frame record and r3 for the team base.
Reading the cursor from the global on each access and separating the displayed rank did not help.

## battingOrderProcessInputs
Only the three text block releases differ. The target uses r26 for the counter and r27 for the team base. The compiler reverses them.
Moving the counter declaration, changing its signedness and reusing the selection did not fix it.

## teamManagementGraphics_battingOrderScreen
Use a signed byte for the team that paused. The saved team and scene registers match. The global bases still differ. Check the lifetime of the player and scout flag operands.

## fn_8005CCE4
dead ends:
- left-associated explicit scene and index accesses: reverted
- raw per-field state byte views: reverted
- u8 swapSelection: reverted
- explicit BOOL initialization guard and small inline BOOL guard helper: no effect
- diagnostic only: deleting the final charSel[port] = 0xFF store raised the score from 91.95 to 93.93, so that store drives the cursor-field CSE
worked:
- split the unified superstar loop into three target-faithful scopes (batting, ordinary fielding, pause fielding), with per-branch marker resets and no local UIRecord caching
- removed the prematurely cached teamOffset; port*9 computed at each branch use
next: pointer-base lifetimes in the stat and superstar loops, and the alias/layout effects of those accesses.

2026-12-09: ours is 8 bytes short; one block in the batting-order branch is laid out very differently (about 180
target instructions against about 10). The sweep's only win, the first `for (player...)` loop as do/while (+0.23),
is not kept (one fixed-count loop of several respelled is not a believable form). Its sweep_wins.json entry must not
be applied.
## teamManagementGraphics_steadyState
dead ends:
- duplicate the final two completion calls for case 39: 85.93, reverted
- u8 playedFlag in SHOW_SCOUT_FLAGS: reverted
worked:
- per-store record lookups; cached input-byte and group stride removed
- separate ordinary and pause 3E paths with roster switches
- accumulator initialization localized to 3C and 43; unsigned frame extraction
- deferred signed lineup-byte extraction; separate 44 and 45 guards and sound calls
- separate 3D mode completion paths; 3C roster switch
next: setup helper lowering and case 39 accumulation scopes, without losing the register lifetime already gained.

2026-12-09: six declaration orders of playedFlag / flags / flag / player 99.82-99.88; `playedFlag = FALSE` inside
the step-start test 99.65.
## Open questions
- The .sdata2 section has 16 extra bytes of unused dolsqrtf2 constants (_half and _three statics). The latest note says they remain.
- extabindex is 99.60%. Saved-register descriptor bytes and function sizes still differ.
- Symbol-name suggestions from match_classify are instruction-alignment artifacts. Do not rename from them.
- Some opaque state codes, UI element indexes and text IDs have no established enums. They stay as literals.
