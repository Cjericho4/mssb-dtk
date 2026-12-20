# game/game/challenge/star_missions  (.text 99.92%, 20/22 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| starMissionsMinigamesTotalPoints | pending | 99.23 | register order for the slot, mode and tracker |
| decideScoutFlagMission | pending | 99.52 | retail compares the two empty cases against 6 |

## starMissionsMinigamesTotalPoints
- Direct tracker indexing improves the score. Caching the rank, points and time pointers or moving the mode load does not help.

## decideScoutFlagMission
- Both empty cases (6 and 7) drop out of the switch. Keeping only case 6 yields beq where retail has bge. Both cases remain explicit.

## Open questions
- The retail target lookup sets found only when a matching character has a nonzero flag limit. An explicit FALSE initializer changes two instructions in shouldScoutMissionBeEnabled. Keep the existing behavior for matching. Do not assume a defined result for a missing target.
