# main/main/graphics/camera_projection  (.text 100.00%, 14/14 functions matched)
Status: complete

## Open questions
- The unit links with a never-called static function ahead of isWorldPosOnScreen that uses 0.0f and then 0.25f. The original pool starts with those two values, which no function before isWorldPosOnScreen uses, so the original had code there that the final image dropped. Its real body is unknown; replace the stand-in if the function is ever identified.
- fn_80052634 starts the fade task in model/actor_fade. Check its unit boundary and return type. The caller in character_viewer stores the result but model.c and challenge/challenge_map_models.c declare a void return.
