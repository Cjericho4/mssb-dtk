# game/game/animation/scene_effects  (.text 99.51%, 52/57 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_BA7F4 | pending | 99.91 | Division result and inlined size register order |
| drawSun | pending | 94.04 | FPR allocation and constant-pool loads at projection setup |
| sunRelated | pending | 99.64 | Half-width and height register order |
| fn_3_BD80C | pending | 97.63 | Marker base versus the position and rotation field addresses |
| fn_3_BD8FC | pending | 99.70 | Reuse the initial white color in r30 and reverse the final OR operands |

## Open questions
- In the contact word effect table, identify the file role for each index. The table has 44 offsets. The model table has seven entries. The loader assigns six model slots and ten effect entries.
- The star hit overlay uses the first actor in slots 0 through 8 with a matching pitcher character ID. Check the actor order when two slots share an ID. A matching model with both draw flag bits 0 and 3 clear makes the overlay transparent.
- The batter trail checks slots 0 through 12. At game.rel .text+0xC017C the loop selects the first actor whose character byte at +0x252 matches the batter ID. The trail uses part 25 from .data+0x11614. The halfword at actor +0x162 + 2 × part is a bone index. Index 0xFFFF skips the sample.
