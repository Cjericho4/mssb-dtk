# game/game/match_setup/match_end  (.text 98.47%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| startChallengeModeMatch | exhausted | 93.93 | target re-materialises lis and addi for g_Runners in each of the three `if (flags & N)` blocks. Ours reuses the base from the rosterID = -1 stores, 24 bytes short; registers shifted |

## startChallengeModeMatch
dead ends:
- The -1 stores as a loop over i or j: identical code (unrolled).
- The three flag blocks as a loop over j with shift and mask: 84.5 and 86.5. Not unrolled.
next: none logged.

## Open questions
- Same pattern as processScoreChanges in game/game/match_setup/match_flow: the target does not reuse an available global value or address in a later conditional block.
