# game/game/stats/result_stats  (.text 99.96%, 5/6 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| winningPitcher | pending | 99.73 | The signed starter (and the +0xB3 byte) and the second loop's candidate pointer swap r30 and r31. |

## winningPitcher
dead ends:
- Changing the width of the winner or the loop index alone leaves the allocation unchanged.
- Combining the two loop counters or walking the pitching record and pitcher stats with parallel pointers changes the first loop too.
- Changing the signed starter to an int, saving its raw value separately or moving the pointers into nested blocks does not recover the allocation.
- Starter read: straight from `g_Scores._AF[winner]` (97.50); slot or starter set before the lead-change test (90.78 to 94.21); writeback through `g_Scores._AF[winner]` (95.57 direct, 93.66 from the slot); `(s8)` writeback cast (same).
- Starter type: u8 with `(s8)` compare (96.08); a u8 or s8 saved copy for the writeback (96.34 or same); int starter with an s8 copy (97.62); `u8*` slot (96.36).
- Sharing one s8 local for the +0xB3 byte and the starter (same score, other registers); `pitcherAtLeadChange` in the `_BB == 2` store (97.54).
- Second loop: indexing `&pitchers[j]` or `&PitcherStats_P1_P2[team][j]` (99.55); walking a `PitchingInfo*` as well (reallocates everything); init in the `for`, `while` form, base from `PitcherStats_P1_P2[team]` (same).
- Incumbent: dropped for `pitchers[bestSlot].` (99.55); a block-local pointer (99.17).
- `j != starter` compare order (99.57); starter declared first/last or in the block (same or 99.17 to 99.23).
- Sweep, plain (56 variants) and `--perm` over starter, starterSlot, candidate, incumbent, j, pitcherAtLeadChange: no gain.
- Writeback as a self-assignment of the slot (through the pointer or g_Scores, int or s8 starter): the store disappears (91.54 to 91.70). With an `(s8)` cast: same as now. A raw s8 local beside an s8 starter: same; beside an int starter 97.19; a u8 raw local 96.02.
- With readStarter: declaration order (six orders), candidate assigned before or after the starter or in the `for`, `pitchers + bestSlot`, a separate pointer for the +0xB3 pitcher's outs check (99.61), readStarter on the +0xB3 read, its store or the `_AF` compare: same or worse; the +0xB3 pitcher's slot read before or after the out-count pointer, or through readStarter (97.48, 99.57): same or worse.
- A separate pointer local for the second loop (declared after, before or with the other pointers): 99.19 to 99.65. `pitcherAtLeadChange` as s8 (95.94); best/slot reset after the `_BB == 2` return (98.12); `j++, candidate++`, `pitchers` assigned inside the starter block: same; `j != starter && j != pitcherAtLeadChange` 99.67.
- `pitchers` assigned at the +0xB3 read (before or after it) and the first candidate taken from it: 97.98; from `PitcherStats_P1_P2` with `pitchers` set first: 94.45.
- Permuter, about 25,000 more tries from the current source (base 75): only ties.
worked:
- Reuse the best candidate and out count. Read +0xB3 directly in the winning pitcher assignment and walk the pitcher stats in the second loop.
- The starter read through `static inline s8 readStarter(s8* slot)` (found by the permuter) puts the raw byte in r12 as in the target; with `candidate++, j++` the loop steps are in the target order too.
next: the permuter is spent on this source; look for a source change that makes the second loop's candidate pointer a value created before the +0xB3 byte (it takes r31 in the target), then permute from that.

## Open questions
- MVPPointWeights at game.rel .data +0x60F8 has ten byte weights and two trailing zeros. The byte at +3 gives five points per unit of StatisticsBatter._22. Its meaning remains unknown.
- On a tie the retail MVP routine leaves the roster side at -1. At .text +0x75AF4 through +0x75B0C it uses a random side for the captain slot but reads the character from the preceding 0x5A0 bytes. Check whether this initial choice can affect the final award.
