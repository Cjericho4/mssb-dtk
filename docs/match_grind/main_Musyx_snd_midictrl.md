# main/Musyx/snd_midictrl  (.text 100.00%, 35/35 functions matched)
Status: complete

## Open questions
- Enum-shaped values with no enum in the headers: the controllers without a SND_MIDICTRL_ name (6 and 38 data entry, 11 expression, 31 and 79 filter, 96 and 97 RPN decrement and increment, 100 and 101 RPN number, 160 to 164 the ex-controls), the dirty-flag masks in inpGet*, CTRL_SOURCE.combine (0 set, 1 add, 2 multiply, 3 subtract, 0x10 variable) and the 0xFF "no channel" sentinel.
- The INP_RPN_ macros and inpDefaultLPFLowerFrq / inpDefaultLPFUpperFrq are our names, taken from the fields they set.
- inpSetRPNLo and inpSetLPFDefaultRange have no address in the game: they are inlined, and mwld strips the standalone copies. The inlined copies match.
