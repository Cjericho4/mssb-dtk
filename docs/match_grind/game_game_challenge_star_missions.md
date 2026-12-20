# game/game/challenge/star_missions  (.text 99.96%, 21/22 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| starMissionsMinigamesTotalPoints | pending | 99.23 | register order for the slot, mode and tracker |

## starMissionsMinigamesTotalPoints
- Direct tracker indexing improves the score. Caching the rank, points and time pointers or moving the mode load does not help.

## Open questions
- The retail target lookup sets found only when a matching character has a nonzero flag limit. An explicit FALSE initializer changes two instructions in shouldScoutMissionBeEnabled. Keep the existing behavior for matching. Do not assume a defined result for a missing target.
