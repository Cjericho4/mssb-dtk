# game/game/ball/collision_primitives  (.text 100.00%, 5/5 functions matched)
Status: complete

checkCollision has one shared return block at +0x174. Returning early duplicates the result move (96.51%). Guarding the box test with !ret adds a comparison (91.09%). Branching to the common exit matches.
