# main/Unknown/team_management_screens  (.text 98.17%, 13/21 functions matched)
readability pass pending: fn_80059458, teamManagementGraphics_fieldingAlignmentScreen, fn_8005B760, challengeTeamManagementRelated, teamManagementGraphics_fieldingAlignmentInfo, teamManagementGraphics_battingOrderInfo, fn_8005C5C4, fn_8005C830, fn_8005DE14, fn_8005EC88, fn_8005F734, fn_8005F9D0, fn_8005FCA0

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800596D4 | pending | 99.27 | Final two stores swap (starMenuDrawStep before starMenuStepStarted in the target) |
| starMissionRelated1 | pending | 90.35 | Target loads starMenuCharID twice (again after the s16 store); ours once |
| battingOrderProcessInputs | pending | 99.38 | Remaining 108-byte scheduling/alias-layout and register differences |
| teamManagementGraphics_battingOrderScreen | pending | 99.43 | Callee-saved numbering: target team r31 / scene r30 |
| fn_8005CCE4 | pending | 92.10 | Pointer-base reuse, register assignment and load scheduling in stat and superstar loops |
| fn_8005E9D8 | pending | 98.49 | Selection/team-stride CSE boundaries and setup BOOL materialization |
| fn_8005F068 | pending | 98.19 | Target keeps `&g_TeamManagement + port` as one base for several [port] bytes |
| teamManagementGraphics_steadyState | pending | 99.88 | Volatile registers in the inlined teamManagementShowScoutFlags (playedFlag r4 vs r7) |

## Shared lead (2026-12-09)
battingOrderProcessInputs and fn_8005F068 differ only in base-register choice for g_TeamManagement.<byte array>[port]:
the target forms `g + port` once and reads several fields by displacement; ours takes each element's address. No
natural spelling found yet (one try each).

## fn_800596D4
dead ends:
- left-associated record index: 81.19, reverted
- commuted handle operands: neutral
- swapped trailing stores, chained stores, or a u8* pointer to the store: identical output
worked:
- reload input, tracker, cursor, frame base and record at each target use instead of caching them
- requirement-row index in place of the cached StarMissionDisplayRule pointer, with branch-specific rule accesses
next: inline lookup boundary that gives the equivalent add order; alias scheduling of the final setup-byte store.

2026-12-09: the two final stores swapped in source, `if (starMenuStepStarted)`, and a shared `static inline` tail with
starMissionRelated1: no change to any function.
## starMissionRelated1
dead ends:
- (s16) cast on starRankTextIDs to get lhax: 88.89, reverted
- TeamManagementState_s* tm local for every access: 82.96, reverted
- macro cast of g_TeamManagement: no change
- volatile store diagnostic on playerIndexNoVariants: no change
- explicit character reload after the tracker store: neutral
worked:
- signed variant classification, class precomputed before the switch, left-associated record index
- explicit reload of the character at the portrait frame store
next: original lookup helper boundaries around the initial tracker store and the character-class calculation.

2026-12-09: the target loads starMenuCharID again after the playerIndexNoVariants store. Reading the global
directly on either line or both, or the tracker lookup as a static inline: 90.20. Lead: something in the original
makes the s16 store look like it may alias the load (a store through a pointer, or a differently typed view).
## battingOrderProcessInputs
dead ends:
- named pointers to BattingStance and FieldingArm with a split stance increment: reverted
- u8* pointer locals for the stance fields: reverted
- deferred signed lineup-position cast: reverted
- left-associated record index: reverted
- narrow 0xCFA6 byte-array view: no effect
- one-player redirection variants (default 0 with if != 0, default 1 with if == 0): same score, both reverted
- declaration-order sweep: no change
worked:
- separate ordinary and pause popup branches with selector-specific exits
- per-use mode checks in place of cached layoutOffset
- direct global accesses to aiPosSwapInputs (the largest single gain)
- single-case switch in place of the chained equality guard for button dispatch
- separate first-result temporary and direct two-result condition
next: second pass. Test the aiPosSwapInputs alias-size prior without touching sibling functions. Compare target saved r26-r31 with source r27-r31.

2026-12-09: sweep found nothing (fold inputPort 99.05, invert the _06 test 88.91); `!= 0` dropped: no change.
## teamManagementGraphics_battingOrderScreen
dead ends:
- direct left-associated scout-loop lookup with the target compare order: reverted
- compare operand reorder alone: neutral
- explicit flagBase induction with flagBase = orderFrame = 0: reverted
- s8 requiredFlags: reverted
- 40 random declaration-order permutations: none better (one worse)
worked:
- remove cached absolute handle and record; reload scout tracking after load_Icon, as in the target
- signed requiredFlags extraction; split mode-specific sound calls
- explicit u8 superstar condition; order-frame induction
next: stop the combined flag plus player*5 induction without obscuring the source; compare original scout-record helper boundaries.

2026-12-09: sweep `s32 remainingFlags;` declared first -> 99.43 (kept). team placement and `s8 team` (98.48): no gain.
Left: the team / scene register swap.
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
## fn_8005E9D8
dead ends:
- drop the selection local: reverted
- parenthesized record macro reapplied: reverted
worked:
- remove cached first-handle, record and team stride; restore signed position uses
- nested CF3C branch with the target's redundant zero guard
- direct left-associated lookup
- u8 mode with s32 selection and an explicit u8 lineup-index cast
next: original lookup and inlining boundaries around selection plus team stride, to stop the CSE; setup helper BOOL return shape.

2026-12-09: volatile numbering in the swap-highlight block. selection/mode/position orders: no change; mode s32
97.70; selection s32 98.17; step test written out 97.53; sweep nothing.
## fn_8005F068
dead ends:
- absolute-index inline getter: reverted
- scene and handle inline getter: neutral
- swapSelection = charSel[port]; if ((u8)swapSelection != 0xFF): reverted
- tm pointer local for charSelectedToBeSwappedCharID: reverted
worked:
- expanded cached record stores; deferred signed position extraction from u8 locals
- target switch with separate branch guards and team-offset scopes
- parenthesized record macro
- narrow signed selection local with per-use port*9
next: original index-helper boundaries that stop the slot and team offset from being combined across successive record stores.

2026-12-09: a `u8 swapID` local: no change; assignment inside the condition 96.65. The later swap-ID tests cannot
reuse swapSelection (only assigned when the ID is not CHAR_ID_NONE; using it would change behaviour).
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
- extabindex is 98.41%. Saved-register descriptor bytes and function sizes still differ.
- Symbol-name suggestions from match_classify are instruction-alignment artifacts. Do not rename from them.
- Some opaque state codes, UI element indexes and text IDs have no established enums. They stay as literals.
