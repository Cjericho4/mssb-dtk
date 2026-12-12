# game/game/minigame/kinoko  (.text 99.97%, 14/15 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| kinoko_updateRibbons | pending | 99.93 | The five inlined bone lookups after the first use r19 instead of r20. |

## kinoko_updateRibbons
dead ends:
- Keeping a decrementing cursor changes the inlined queue helper. Changing the ribbon argument or the last point expression does not help.
- Reordering the count, index, alpha and cursor declarations has no effect. A separate shift helper changes more registers.
- A local Vec pointer in kinoko_setRibbonHead changes both the helper and its caller.
worked:
- Increment each color and subtract six at the limit.
- Walk backwards through the flat history. Index the source by the previous point.
- Index the current point in the queue helper. Keep the previous point in a local.
next: Compare the position pointer lifetime in kinoko_initRibbonHistory with the frame update.

## Powerup holder

- Use the signed player slot for the pulse and the ribbon. Star Dash extends the same byte before both calls in sD_UpdateLoosePowerup at +0x3E0 and +0x404.
- Use -1 for an empty holder at g_Minigame + 0x1D74. The ribbon keeps its slot at +0x19DC.
- fn_80011604 accepts slots 0 through 12. It loads the object from hugeAnimStruct + 0x2C50 + 4 * slot. It stores the callback at object + 0x5C if the object exists.
- getAnimationCollisionOffset uses the same object table for the ribbon bones.

## Open questions
- GXEnum.h assigns 1 to GX_TG_MTX3X4. Check the matrix selection against the SDK before changing the shared enum.
