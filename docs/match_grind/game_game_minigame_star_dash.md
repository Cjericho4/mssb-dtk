# game/game/minigame/star_dash  (.text 100.00%, 71/71 functions matched)
Status: complete

## Open questions
- sD_UpdateStar reads the sweep start's Z (`probe.src.z`) through `hit`, past its end. The compiler gives such a read no alias, so it is scheduled after the reflection's stores, as in the target; `probe.src.z` itself is tracked and scheduled early. The developers' exact spelling is unknown.
- sD_UpdateStar passes STAR_MISSION_MINIGAME_EVENT_CHAIN_CHOMP_SPRINT (3), the same event chain_chomp_sprint.c sends, so the enum name may cover more than one minigame.
- `.bss 0xB788-0xB790` stays in a generated object (docs/splits.md, star_dash row). Nothing references it; it may be the end of this unit or the start of chain_chomp_sprint.c.
