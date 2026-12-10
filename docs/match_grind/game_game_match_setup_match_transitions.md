# game/game/match_setup/match_transitions  (.text 99.34%, 5/6 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| championshipScreenGraphics | pending | 94.67 | the `hugeAnimStruct` base, the 0 / 1 constants and the roster entry are in swapped registers (r6/r7/r5 in the target) |

## championshipScreenGraphics
dead ends:
- whole setup nested inside `if (animRelated[0x9B] == 0)`, with a `CharacterStats*` entry and `stats.CharID` / `stats.FieldingArm` / `stats.BattingStance`: 94.73
- the same with `slot` declared before `team`: 95.18
next: the order in which the constants 0 and 1 are first used. The target loads 1 (r5) before 0 (r7).

## Open questions
- Enum-shaped values with no enum: the object slots 9..12 passed to fn_80011BE4 and fn_8001500C (one per base runner), and slot 12 in fn_3_6B4C8.
- `animRelated[0x9A]` / `[0x9B]` are per-transition step counters and `[0x9E]`, `[0xA0]`, `[0xA2]` are s16 character IDs. `animRelated` is still a byte array here.
