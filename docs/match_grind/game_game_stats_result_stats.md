# game/game/stats/result_stats  (.text 98.13%, 4/6 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| winningPitcher | pending | 97.48 | The first loop uses r10 for its index. The target uses r27 in both loops and retains the unsigned load from g_Scores +0xB3. |
| updateStatsBasedOnABResult | pending | 95.95 | The pitcher pointer and slot use r22 and r23 instead of r30 and r31. Inning totals and steals load in a different order. |

## winningPitcher
dead ends:
- Changing the width of the winner or the loop index alone leaves the allocation unchanged.
next: Reuse the best candidate and comparison value in both loops. Read the byte at +0xB3 directly in the winning pitcher assignment.

## updateStatsBasedOnABResult
dead ends:
- Reordering the initial pitcher and batter pointers leaves the same register allocation.
next: Check the final scoring assignments and the lifetime of the pitching slot across the plate appearance update.

## Open questions
- MVPPointWeights at game.rel .data +0x60F8 has ten byte weights and two trailing zeros. The byte at +3 gives five points per unit of StatisticsBatter._22. Its meaning remains unknown.
- On a tie the retail MVP routine leaves the roster side at -1. At .text +0x75AF4 through +0x75B0C it uses a random side for the captain slot but reads the character from the preceding 0x5A0 bytes. Check whether this initial choice can affect the final award.
