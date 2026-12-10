# game/game/match_setup/character_loading  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- `sound_crowd_EffectsStruct._2C` is the load step counter and `_2D` the character being loaded; neither is named.
- fn_800216F8 is declared locally with a `u8` file index, as its definition in src/Unknown/File_0x800211f0.c takes. Six other files declare it with `s32` / `int`.
