# game/game/practice/practice_simulation  (.text 98.42%, 10/12 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| loadPracticeScreen | pending | 97.24 | no attempts logged in this file |
| practice_loadCharacter | pending | 92.73 | target computes team*0x24 before the lis pair and schedules `cmpwi slot,0` later |

## practice_loadCharacter
worked:
- `inMemRoster[team][slot]` with named fields, and no in-place rescale of team and slot: 90.93 -> 92.53.
- `battingOrderAndPositionMapping[team][0][0]` for the captain store: 92.53 -> 92.73.
dead ends:
- `mapping[team][slot + 1][0/1]` for the 0x44 and 0x48 stores: 88.6. A lineup u8* local: 88.4. Using the Static_Stats_Tables.characterStats source: same.
next: the target computes team*0x24 before the lis pair and schedules `cmpwi slot,0` later.

## loadPracticeScreen
next: none logged.

## Open questions
- None recorded.
