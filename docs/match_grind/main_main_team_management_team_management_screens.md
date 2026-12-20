# main/main/team_management/team_management_screens  (.text 99.98%, 20/21 functions matched)
readability pass pending: fn_80059458, teamManagementGraphics_fieldingAlignmentScreen, fn_8005B760, challengeTeamManagementRelated, teamManagementGraphics_fieldingAlignmentInfo, teamManagementGraphics_battingOrderInfo, fn_8005C5C4, fn_8005C830, fn_8005DE14, fn_8005EC88, fn_8005F734, fn_8005F9D0, fn_8005FCA0

| function | status | pct | what is left (one line) |
|---|---|---|---|
| teamManagementGraphics_steadyState | pending | 99.88 | Volatile registers in the inlined teamManagementShowScoutFlags (playedFlag r4 vs r7) |

## Team state
Use the local view through offset 0xCFA5. The compiler now reuses the port base across the team fields. A full-sized view changed the store order and the star menu reload.

## teamManagementGraphics_steadyState
dead ends:
- duplicate the final two completion calls for case 39: 85.93, reverted
- u8 playedFlag in SHOW_SCOUT_FLAGS: reverted
- teamManagementShowScoutFlags locals: all 24 declaration orders (current order is best, others 99.82 to 99.88), playedFlag initialised at declaration, as u8 or s8, set before the record store, cleared inside the step test (99.65), tested without the u8 cast (99.85).
- Flag count as s8, without the cast (99.79), through a u8 or s8 temporary, read in the loop condition (93.54), record index as `player * 5 + flag` (99.60).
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
- Symbol-name suggestions from match_classify are instruction-alignment artifacts. Do not rename from them.
- Some opaque state codes, UI element indexes and text IDs have no established enums. They stay as literals.
