# game/game/minigame/star_dash  (.text 100.00%, 71/71 functions matched)
Status: complete. The flip to Matching waits on a splits.txt change.

## Flip
- With `Object(Matching, ...)` game.rel fails its sha1. The split's `.bss` ends at 0xB790, but the last object (sD_thwompDifficulty) ends at 0xB782, and our object's `.bss` is 0x82 bytes. chain_chomp_sprint's `.bss` is only 8-aligned, so it moves from 0xB790 to 0xB788. Only relocations in chain_chomp_sprint's code differ, and piranha_panic's `.bss` realigns at 0xB7C0, so the REL's sizes don't change.
- Fix, per docs/matching/flip-to-matching.md: end the `.bss` split at 0xB782 and leave 0xB782-0xB790 outside both splits. `.rodata` also ends 4 bytes early (0x36D4, split end 0x36D8). That moves nothing, because chain_chomp_sprint's `.rodata` is 8-aligned, but the same rule applies. Then flip and check that all four hashes pass.

## Open questions
- sD_UpdateStar reads the sweep start's Z (`probe.src.z`) through `hit`, past its end. The compiler gives such a read no alias, so it is scheduled after the reflection's stores, as in the target; `probe.src.z` itself is tracked and scheduled early. The developers' exact spelling is unknown.
- sD_UpdateStar passes STAR_MISSION_MINIGAME_EVENT_CHAIN_CHOMP_SPRINT (3), the same event chain_chomp_sprint.c sends, so the enum name may cover more than one minigame.
