# game/game/stats/result_stats  (.text 100.00%, 6/6 functions matched)

Status: complete

## Open questions
- MVPPointWeights at game.rel .data +0x60F8 has ten byte weights and two trailing zeros. The byte at +3 gives five points per unit of StatisticsBatter._22. Its meaning remains unknown.
- On a tie the retail MVP routine leaves the roster side at -1. At .text +0x75AF4 through +0x75B0C it uses a random side for the captain slot but reads the character from the preceding 0x5A0 bytes. Check whether this initial choice can affect the final award.
- winningPitcher reads the winning side's starter through `readStarter` and writes the unchanged byte back after the relief-pitcher loop. Both are needed for the match; the original source shape behind them is unknown.
