# game/game/stadium/sta_c4  (.text 99.91%, 26/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadPeachGarden | pending | 99.65 | GPR swaps only: slot/i in the block loop, k/seat pointer in the crowd loops, and volatile temps in the size calculation |

## loadPeachGarden
worked:
- Use ActorObjectEntry for the animation slots. Clear animPending on the nine debris models.
- At 0xFABF0 the shadow branch enters the common draw setup at 0xFAD50. Update the entry pointer there.
- Chain the allocation of _34. Index both crowd seat tables directly.
- Hit functions, placement table (50 entries) and object type list as three separate statics, used directly with no `data` local: MWCC pools them on one .data base (offsets 0, 0x10, 0x3F8) and the .bss base moves to r27 (98.67 -> 99.49)
- Shadow loop indexes `blocks[k]` instead of walking `cfg` (99.49 -> 99.65; a separate walking pointer gave 99.58)
dead ends (current code):
- declaration order: every single move (156) and every placement of slot/i/k together (1320): none better
- forms of the size expression (`!x`, `x != 0 ? 0 : 0xEC`, count first, objectCount read back) and objectCount store before or after it: none better
- loop setup orders of slot/shadowsDone/nBlockObj and b->index/cfg: no change
- `*slot++` split, `slot[0]`, store moved earlier or later in the debris branch: 98.9-99.65
- `slot` or `shadowsDone` initialised in the declaration: 98.45 / 99.36
- shadow loop with `k++, cfg++` order, init inside the for, incrementing i after o: 99.46
- crowd loops: sta_c0 twin forms (`fans[i * 3]`, `crowd` local for the rand branch): tie; roles of i/k swapped, `j` counter, separate counter for the block loop: 99.1-99.58; seat pointer `&tbl[i]` tie, seat walked in the for: 98.6
- decomp-permuter, 5 minutes at -j 4 twice: only volatile/temp junk, nothing usable
next: the block-loop slot/i swap and crowd-loop k/pointer swap are colour order only; try the sta_c0 twin crowd form combined with declaration moves of k and wave, or a long permuter run (`python3 permuter.py -j 4 --best-only ../mssb-dtk/build/.match_grind/permuter/loadPeachGarden` after setup.py).

## Open questions
- symbols.txt still has `blocks` as one 0x3FC object; the source now has blocks (0x3E8 at 0x1BA98) and the type list (0x11 at 0x1BE80). Section .data is 100%, but objdiff shows the `blocks` symbol at 99.01 until symbols.txt is split there.
- The spray pause flag ends at .bss 0xB665. The use of the next four words at 0xB668 is unknown.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads overlap the object type list and first camera slot.
- The first group reads the entries before vertexOffsets and hazardData. Confirm how the cleared allocation groups all four arrays.
