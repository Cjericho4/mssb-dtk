# game/game/animation/animation_init  (.text 100.00%, 7/7 functions matched)
Status: complete

## Open questions
- AnimateCharacter and QueueCharacterAnimation are declared locally with the `s16` frame offset and `u8` handedness flag, as animation_dispatch.c does. include/main/model/File_0x8001b918.h and the definitions in src/main/model/model.c still take `int` for both.
- Enum-shaped values with no enum: the animation IDs 0x69..0x74 that ignore the fielder's throwing hand in fn_3_24ADC, and the script bytes 0xFD (random extra delay) and 0xFE (end of list) in fn_3_24F24.
