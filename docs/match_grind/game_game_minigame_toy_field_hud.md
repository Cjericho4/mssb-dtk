# game/game/minigame/toy_field_hud  (.text 99.68%, 21/26 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_EC014 | pending | 99.96 | no attempts logged in this file |
| fn_3_EB6E0 | pending | 99.92 | no attempts logged in this file |
| fn_3_EAEF4 | pending | 98.15 | no attempts logged in this file |
| fn_3_EA454 | pending | 99.70 | no attempts logged in this file |
| minigame_pointsTally | pending | 99.29 | no attempts logged in this file |

## Open questions
- `aIStrength[2+i]` is used as a roster slot index (s8, below 0 means none). That contradicts the field name. It is part of the 0x18CC-0x1903 retype question and was not changed.
- The direction codes in `dir` (-1 none, 2/5 + 1/2) and the `4` argument to getAnimRelatedCoordinates have no enum.
