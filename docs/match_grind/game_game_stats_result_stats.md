# game/game/stats/result_stats  (.text 99.91%, 5/6 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| winningPitcher | pending | 99.28 | The byte at +0xB3, the starting pitcher and the incumbent use different registers. The second loop advances the pointer after the index. |

## winningPitcher
dead ends:
- Changing the width of the winner or the loop index alone leaves the allocation unchanged.
- Combining the two loop counters or walking the pitching record and pitcher stats with parallel pointers changes the first loop too.
- Changing the signed starter to an int, saving its raw value separately or moving the pointers into nested blocks does not recover the allocation.
worked:
- Reuse the best candidate and out count. Read +0xB3 directly in the winning pitcher assignment and walk the pitcher stats in the second loop.
next: Check the starter load and writeback through the same +0xAF address.

## Open questions
- MVPPointWeights at game.rel .data +0x60F8 has ten byte weights and two trailing zeros. The byte at +3 gives five points per unit of StatisticsBatter._22. Its meaning remains unknown.
- On a tie the retail MVP routine leaves the roster side at -1. At .text +0x75AF4 through +0x75B0C it uses a random side for the captain slot but reads the character from the preceding 0x5A0 bytes. Check whether this initial choice can affect the final award.
