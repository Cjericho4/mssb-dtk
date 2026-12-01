## Roster and option screens

- `fn_2_7E194` resolves the other side’s captain ID through the nine team slots, then uses that slot’s order value for the on-screen animation. Retail assumes the captain is present.
- `fn_2_837D8`, `fn_2_83974`, `fn_2_84194`, and `fn_2_84388` all use byte 0x2B of the input state. The menu waits for its panes before publishing the selected option. The closing path writes -1.
- `fn_2_85310` resets the prompt’s idle timer to 600 on input. `fn_2_854B0` asks about progressive display mode, applies the answer, and waits for acknowledgement.
- `fn_2_73994` uses the two captain table indices for its non-Challenge preview. In Challenge it takes the player and opponent captain IDs from the save data. The two IDs select 0xA0-byte stat rows. Byte 0x34 selects an icon through `lbl_2_data_2B3A4`.
- Six drafts in `.agent/attempts/` record the closest results for `fn_2_7EF68`, `fn_2_74E14`, `fn_2_75B58`, `fn_2_80E0C`, `fn_2_834F0`, and `fn_2_7D85C`. Start from those before trying new forms. For the two-instruction count scheduling difference in `fn_2_80E0C`, compare the matched `fn_2_7E194` counter increments before each pane call.
- The closest two-sided star preview candidate is now in `.agent/attempts/fn_2_73994.c` (33 differing lines). The Challenge-only preview `fn_2_760CC` matches with the named `captainStar` field. `fn_2_7D85C` remains at 14 scheduling differences after three scheduling strikes.
