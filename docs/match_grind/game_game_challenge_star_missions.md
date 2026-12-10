# game/game/challenge/star_missions  (.text 96.98%, 11/22 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| starMissionsOffensive_StarChange_DoublePlay | pending | 90.66 | IV and register naming in the 9x10 fielder loop (ct-tracker IV vs req IV order) |
| starMissionsWholeGame | pending | 91.86 | not examined yet (2712 bytes) |
| shouldScoutMissionBeEnabled | pending | 95.48 | target saves an unused r28; the inlined fillRosterCharIDs loads come off one base |
| challenge_postPitchStarMissionTracking | pending | 96.83 | register-only: r5..r12 and r31 permutation; not attempted |
| scoutFlag_checkMissionSuccess | pending | 97.75 | no attempts logged in this file |
| starMissionsMinigamesTotalPoints | pending | 98.26 | no attempts logged in this file |
| starMissionsQuantityBased | pending | 98.35 | no attempts logged in this file |
| awardScoutFlagsSequential | pending | 98.94 | no attempts logged in this file |
| decideScoutFlagMission | pending | 99.44 | no attempts logged in this file |
| assignScoutFlagRewardRandom | pending | 99.69 | no attempts logged in this file |
| starMissionsMinigamesSpecialAction | pending | 99.94 | no attempts logged in this file |

## shouldScoutMissionBeEnabled
dead ends:
- Removing the `#pragma dont_inline` wrapper: decideScoutFlagMission 99.44 -> 0, because the compiler inlines this function into it. The target calls it 10 times. The wrapper is required; reverted.
next: make the inlined fillRosterCharIDs loads share one base, as the target does.

## starMissionsOffensive_StarChange_DoublePlay
dead ends:
- Dropping the `mreq = &req[i]` local in the fielder double-play loop: the load order (trackerIdx before requirementRow) is fixed, but the score fell from 89.99 to 89.85.
- `(mreq = &req[i])->type` inside the condition: 90.06 (+0.07), rejected for readability.
next: IV and register naming in the 9x10 fielder loop (ct-tracker IV vs req IV order).

## challenge_postPitchStarMissionTracking
next: register-only permutation of r5..r12 and r31. Not attempted.

## Open questions
- None recorded.
