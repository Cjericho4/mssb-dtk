# game/game/stadium/sta_c4  (.text 99.93%, 26/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadPeachGarden | pending | 99.75 | GPR swaps only: slot/i in the block loop, k/seat pointer in the crowd loops |

## loadPeachGarden
worked:
- Use ActorObjectEntry for the animation slots. Clear animPending on the nine debris models.
- At 0xFABF0 the shadow branch enters the common draw setup at 0xFAD50. Update the entry pointer there.
- Chain the allocation of _34. Index both crowd seat tables directly.
- Hit functions, placement table (50 entries) and object type list as three separate statics, used directly with no `data` local: MWCC pools them on one .data base (offsets 0, 0x10, 0x3F8) and the .bss base moves to r27 (98.67 -> 99.49)
- Shadow loop indexes `blocks[k]` instead of walking `cfg` (99.49 -> 99.65; a separate walking pointer gave 99.58)
- Size calculation in the loadMarioStadium (sta_c0) shape: `s32 size`, count term first, computed before the objectCount store (99.65 -> 99.75). `s32` alone, or `s32` with the count first but the store before it: no change.
dead ends (current code):
- declaration order: every single move (156) and every placement of slot/i/k together (1320): none better
- loop setup orders of slot/shadowsDone/nBlockObj and b->index/cfg: no change
- `*slot++` split, `slot[0]`, store moved earlier or later in the debris branch: 98.9-99.65
- `slot` or `shadowsDone` initialised in the declaration: 98.45 / 99.36
- shadow loop with `k++, cfg++` order, init inside the for, incrementing i after o: 99.46
- crowd loops: sta_c0 twin forms (`fans[i * 3]`, `crowd` local for the rand branch): tie; roles of i/k swapped, `j` counter, separate counter for the block loop: 99.1-99.58; seat pointer `&tbl[i]` tie, seat walked in the for: 98.6
- decomp-permuter, 5 minutes at -j 4 twice: only volatile/temp junk, nothing usable; about 29 minutes at -j 1 (about 3,650 tries from the 99.75 base, base score 225): nothing below the base
- on the 99.75 base: sta_c0 crowd form (`fans[i * 3]`, `crowd` local in the rand branch, any declaration slot) 99.69: gives the target's order (seat pointer < fan index < i) but one register too high; the same with `k` as the counter 99.40; `k` initialised or stepped first 99.21-99.54; walking seat pointer 98.71; `slot` declared in the block 99.10; `*slot = 0xFF; slot++;` or `cfg` set before `b->index`: no change
- permuter setup: fn_3_F8D00 and peachGardenSomething are inlined in the real build, so base.c needs them as `static inline` bodies before loadPeachGarden (base score 8685 without, 225 with); the permuter's printer turns `sizeof(StadiumObject) + (...)` into a cast, so write `0xE8U` there
next: the twin shapes moved the size calculation, so look for a matched loader with a conditional slot pointer and an index counter in one loop (sta_c2/sta_c3/sta_c5 object loops) for the block-loop slot/i swap; the crowd-loop order already comes out right in the sta_c0 form but one register high, so look for what frees r17 there; permuter time for this function is spent

## Open questions
- The spray pause flag ends at .bss 0xB665. The use of the next four words at 0xB668 is unknown.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads overlap the object type list and first camera slot.
- The first group reads the entries before vertexOffsets and hazardData. Confirm how the cleared allocation groups all four arrays.
