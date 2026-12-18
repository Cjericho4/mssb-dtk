# game/game/animation/scene_effects  (.text 99.98%, 56/57 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_BD80C | pending | 97.63 | Marker base versus the position and rotation field addresses |

## fn_3_BD80C
dead ends:
- The active flag read through the global, a static inline getter for the marker, a SceneFx pointer local (three declaration orders, either test), a static inline taking the SceneFx pointer: same code. The two pointer declarations swapped, or the marker assigned inside the `if`: 94.78. A static inline taking the marker pointer: 74.37.
next: The target forms the g_SceneEffects address in r5, adds 0x3E4 into r30 for the marker and reads the flag as 0x40A(r5); ours folds every offset onto one base register. MWCC gives the target's shape for a pointer to a second object in the same section, so the marker may be its own .bss object after a 0x3E4-byte g_SceneEffects. Testing that needs a .bss and symbols.txt change.

## Open questions
- In the contact word effect table, identify the file role for each index. The table has 44 offsets. The model table has seven entries. The loader assigns six model slots and ten effect entries.
- The star hit overlay uses the first actor in slots 0 through 8 with a matching pitcher character ID. Check the actor order when two slots share an ID. A matching model with both draw flag bits 0 and 3 clear makes the overlay transparent.
- The batter trail checks slots 0 through 12. At game.rel .text+0xC017C the loop selects the first actor whose character byte at +0x252 matches the batter ID. The trail uses part 25 from .data+0x11614. The halfword at actor +0x162 + 2 × part is a bone index. Index 0xFFFF skips the sample.
