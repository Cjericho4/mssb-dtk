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
- Probe base, any intermediate at a nonzero offset (`effects` 0x14, `flags` 0x3AC, 0x3B0, 0x3B8, 0x3E0) gives the same 99.80, so the offset does not identify a sub-struct. No unit takes a pointer into 0x3AC..0x40C, nothing reads +0x3E4, and stadium_star.c reads the marker fields flat from the global, so no evidence for a nested object; not kept.
- On the 99.80 base: rotation floats in locals, a block-local `k`, `rot.x * k`, a table local before the rotation call, `(Control*)&entries[0]`, `h` declared first (99.12), active read through `star` (97.63): the rotation table load stays in r4. Test file: with `#pragma scheduling off` the control pointer is always evaluated first and the constant `lis` takes r4, so the r3/r4 choice comes from the pre-allocation schedule. Permuter, about 35,000 tries from the 99.80 base (build/.match_grind/permuter/fn_3_BD80C.tt, base 10): nothing below its score.
- Fresh-reader pass: scalar `radToDeg(f32)` inline for the three rotation arguments (plain, with a temp, by pointer), a `starCtrl(h)` inline for the first argument, both together: same code on the plain and the 99.80 probe base. Globals instead of `h` (63-68). A one-iteration `for` over the entry as in charView_updateModels (60.10). Marker pointer through `(T*)&star->_00`, `(f32*)star`, a `void*` copy, `(u8*)&g_SceneEffects + 0x3E4`, `&stars[0]`, the sunPos array plus 3: all fold to the constant base like the plain form. `f32* f = &star->pos.x` with `f[0..5]` keeps r30 at 0x3E8 (99.57).
worked:
- `VecXYZ* rot = &star->rot;` declared with the marker pointer and used for the rotation reads: the compiler keeps a derived pointer in r30 as the target does, but at 0x3F4 instead of the marker's 0x3E4.
next: find what makes the rotation call load the constant before the actor table (target `lis r3` then `lwz r3`); the argument-helper and pointer-shape families are spent (two fresh-reader passes), so a person or another model next

## Open questions
- In the contact word effect table, identify the file role for each index. The table has 44 offsets. The model table has seven entries. The loader assigns six model slots and ten effect entries.
- The star hit overlay uses the first actor in slots 0 through 8 with a matching pitcher character ID. Check the actor order when two slots share an ID. A matching model with both draw flag bits 0 and 3 clear makes the overlay transparent.
- The batter trail checks slots 0 through 12. At game.rel .text+0xC017C the loop selects the first actor whose character byte at +0x252 matches the batter ID. The trail uses part 25 from .data+0x11614. The halfword at actor +0x162 + 2 × part is a bone index. Index 0xFFFF skips the sample.
