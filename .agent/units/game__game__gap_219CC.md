# Captain and camera scene selection

The field drawing order in `fn_3_219CC` uses the selected team’s captain roster index. It compares each loaded animation object's player index at +0x257. It assigns zero to the captain and assigns 1–8 to the other fielders in field order. The raw model ID is never consulted. A replay of the original GYQE01 PowerPC routine passed all nine captain choices on both teams after changing their field order. The test alternated raw IDs 29/30 on the actors.

`fn_3_21AA8` is a separate drawing queue callback called by `fn_3_23890`. It chooses an initial wait state for runner 0 only for raw character IDs 2 (DK) and 9 (Bowser). A replay of the original first state confirmed all 54 IDs. The wait path can start the five-tick camera-shake callback on animation flag bits 0 or 1. Other runner IDs go directly to scene cleanup. The full in-game appearance was not tested.

The current `.agent/attempts/fn_3_219CC.c` builds against the live AnimationStruct and differs on 39 lines. The original retains the game-logic base and uses indexed word loads for the captain, while the candidate hoists the whole address.
