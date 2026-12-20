# game/game/challenge/star_missions  (.text 100.00%, 22/22 functions matched)

Status: complete

## Open questions
- The retail target lookup sets found only when a matching character has a nonzero flag limit. An explicit FALSE initializer changes two instructions in shouldScoutMissionBeEnabled. Keep the existing behavior for matching. Do not assume a defined result for a missing target.
