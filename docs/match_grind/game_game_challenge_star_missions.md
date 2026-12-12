# game/game/challenge/star_missions  (.text 99.77%, 18/22 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| starMissionsWholeGame | pending | 99.95 | MVP mission loop swaps the requirement row and tracker loads |
| shouldScoutMissionBeEnabled | pending | 96.11 | target saves an unused r28; the inlined fillRosterCharIDs loads come off one base |
| starMissionsMinigamesTotalPoints | pending | 99.23 | register order for the slot, mode and tracker |
| decideScoutFlagMission | pending | 99.52 | retail compares the two empty cases against 6 |

## starMissionsWholeGame
- Use the outer roster index for the starter mission loop. Use the tracker as an index again to find most requirement rows. The MVP uses the character ID for both lookups.
- Retail reads the MVP requirement row before the tracker. Swapping the C assignments and using an entry pointer both leave differences.

## starMissionsMinigamesTotalPoints
- Direct tracker indexing improves the score. Caching the rank, points and time pointers or moving the mode load does not help.

## decideScoutFlagMission
- Both empty cases (6 and 7) drop out of the switch. Keeping only case 6 yields beq where retail has bge. Both cases remain explicit.

## shouldScoutMissionBeEnabled
dead ends:
- Removing the `#pragma dont_inline` wrapper: decideScoutFlagMission 99.44 -> 0, because the compiler inlines this function into it. The target calls it 10 times. The wrapper is required; reverted.
- Expanding the roster loop in isScoutTargetFlagAvailable still uses two bases. Keep the helper there.
- The random and sequential rewards both use the inline copy of anyScoutFlagIncomplete. Its roster loop needs a signed long index. Use direct flag limit reads in the comparison.

## Open questions
- None recorded.
