# main/main/graphics/camera_projection  (.text 100.00%, 14/14 functions matched)
Status: complete

## Open questions
- Switching this unit to Matching fails the main.dol SHA-1 check. The first four floats at 0x803CC870 are 0, 0.25, -1, 1. The compiler emits -1, 0, 1 and puts 0.25 eighth. Entries from 0x803CC890 onward match.
- Two named constants at the front duplicate literals. Declaring the two floats together reproduces the bytes but changes the camera code.
- fn_80052634 starts the fade task in model/actor_fade. Check its unit boundary and return type. The caller in character_viewer stores the result but model.c and challenge/challenge_map_models.c declare a void return.
