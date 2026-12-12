# game/game/animation/scene_effects  (.text 99.27%, 51/57 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_BA7F4 | pending | 99.91 | Division result and inlined size register order |
| drawSun | pending | 93.35 | FPR allocation and constant-pool loads at projection setup |
| sunRelated | pending | 99.64 | Half-width and height register order |
| fn_3_BD80C | pending | 96.45 | Marker base versus the position and rotation field addresses |
| fn_3_BD8FC | pending | 99.06 | Color word and alpha mask setup |
| fn_3_C0134 | pending | 97.48 | Batter scan and trail vertex loop registers |

## Open questions
- In the contact word effect table, identify the file role for each index. The table has 44 offsets. The model table has seven entries. The loader assigns six model slots and ten effect entries.
- The star hit overlay uses the first actor in slots 0 through 8 with a matching pitcher character ID. Check the actor order when two slots share an ID. A matching model with both draw flag bits 0 and 3 clear makes the overlay transparent.
