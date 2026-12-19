# game/game/animation/scene_effects  (.text 99.98%, 56/57 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_BD80C | pending | 99.37 | The rotation pointer is materialised instead of the marker pointer |

## fn_3_BD80C
dead ends:
- The active flag read through the global, a static inline getter for the marker, a SceneFx pointer local (three declaration orders, either test), a static inline taking the SceneFx pointer: same code. The two pointer declarations swapped, or the marker assigned inside the `if`: 94.78. A static inline taking the marker pointer: 74.37.
- A pointer derived from the marker with offset 0 (cast to a pos/rot struct, `m = star`), `pos` and `rot` both as locals (97.31), `pos` alone (94.35), a SceneFx pointer with the marker derived from it and any active test: folded like the plain form.
- Vec-pointer inline helpers for the two CTRL calls: same; one helper for both calls 76.90. Rotation written `rot.x * k`, a `k` local, a static const, a Control local: same.
- Probe (not kept, invented layout): marker derived from a pointer at a nonzero offset (`(T*)&g_SceneEffects.flags`, then `&A->m`) with the active test through that pointer gives 99.80; only `lwz r3`/`addi r3,r3,0x44` before CTRLSetRotation then differs (ours uses r4). MWCC folds a member offset into a pointer that is a constant address, but not into one derived from another derived pointer.
worked:
- `VecXYZ* rot = &star->rot;` declared with the marker pointer and used for the rotation reads: the compiler keeps a derived pointer in r30 as the target does, but at 0x3F4 instead of the marker's 0x3E4.
next: find a real enclosing object in front of the marker (a sub-struct of SceneFx that holds the marker at a nonzero offset) and read the active flag through it, then the CTRLSetRotation register. Permuter dir: build/.match_grind/permuter/fn_3_BD80C.

## Open questions
- In the contact word effect table, identify the file role for each index. The table has 44 offsets. The model table has seven entries. The loader assigns six model slots and ten effect entries.
- The star hit overlay uses the first actor in slots 0 through 8 with a matching pitcher character ID. Check the actor order when two slots share an ID. A matching model with both draw flag bits 0 and 3 clear makes the overlay transparent.
- The batter trail checks slots 0 through 12. At game.rel .text+0xC017C the loop selects the first actor whose character byte at +0x252 matches the batter ID. The trail uses part 25 from .data+0x11614. The halfword at actor +0x162 + 2 × part is a bone index. Index 0xFFFF skips the sample.
