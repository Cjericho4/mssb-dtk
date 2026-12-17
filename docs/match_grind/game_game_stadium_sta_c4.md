# game/game/stadium/sta_c4  (.text 99.70%, 26/27 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadPeachGarden | pending | 98.79 | Register numbering and two .data and .bss base loads. |

## loadPeachGarden
dead ends:
- Splitting the placement table from the object IDs restores the shared .data base. It leaves two placement reads outside the 50-entry array.
- A combined 52-slot union over the file IDs and cameras adds an address calculation in fn_3_FBCD0.
worked:
- Use ActorObjectEntry for the animation slots. Clear animPending on the nine debris models.
- At 0xFABF0 the shadow branch enters the common draw setup at 0xFAD50. Update the entry pointer there.
- Chain the allocation of _34. Index both crowd seat tables directly.
next: Keep the full 52-slot read range. Check whether the camera address can fold into the data relocation.

## Open questions
- The spray pause flag ends at .bss 0xB665. The use of the next four words at 0xB668 is unknown.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads overlap the object IDs and first camera slot at offsets 0x3FA and 0x40E from blocks.
- The first group reads the entries before vertexOffsets and hazardData. Confirm how the cleared allocation groups all four arrays.
