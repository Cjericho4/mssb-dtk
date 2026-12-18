# game/game/stadium/sta_c1  (.text 99.49%, 48/49 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadBowserCastle | pending | 95.27 | The target spills the settings address at 8(r1) and keeps the second pad slot in r14. |

## loadBowserCastle
dead ends:
- A separate settings pointer does not cause the spill. A saved pad index spills that value instead of the settings address.
worked:
- Store the file indices in the shared collision structure. Use a separate animation slot for the pad.
- Keep the signed zero-fill loop and the table of prop offsets.
- Use the typed actor table. Advance the animation slot in the fire loop and derive the second pad slot from it.
- Clear the end flag before setting the second object. The effect address now reaches actRelated in r4.
- The fire spawner pointer assigned once before the first scan, used for the scan and walked later with no second assignment (the form loadWarioPalace uses): 94.25, and the frame stays 0x60. In the target the scan's table address is a volatile temporary.
next: The target's 0x70 frame is one spill: the g_d_GameSettings address formed for the first game-mode test is stored at 8(r1) and reloaded for the second test after the object loops, because all eighteen saved registers are in use between them. Ours has one register free there and keeps the address in r14. Find the value the target keeps live across that span. (Older note:) Trace the first and second pad slots through the fire placement loop before changing the frame.

## Open questions
- CastleFireObj.pos starts at 0x9C. StadiumObject.pos starts at 0xA0. Check which other hazards use the earlier offset.
- Identify body part 4 in getAnimationCollisionOffset. The game status enum does not name 0x29.
- Check hazard types 4, 5 and 6, animation frames 0x19 and 0x1A, and the resource offset 0x3C4.
