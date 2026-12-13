# game/game/ball/ball_physics  (.text 100.00%, 44/44 functions matched)
Status: complete

## Open questions
- `ball_physics.c` and `fielder.c` declare `fieldingStartingCoords_regular[9]` separately. Find the shared header for the two declarations.
- ballBounceConstants (.data 0x4388, 7 stadiums of 0x14 bytes) has no header declaration. Field layout: +0x00 y1stBounceSpeedKept, +0x04 yOtherBouncesSpeedKept, +0x08 x1stBounceSpeedKept, +0x0C xOtherBouncesSpeedKept, +0x10 rollingSpeedKept. lbl_3_data_4414 is one row of the same type.
