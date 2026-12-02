# Chemistry throw effects

`fn_3_168FA0` creates a visual effect for the fielder who throws and the fielder who receives the ball. In `rep_EA0`, the call sites near game.rel .text+0x68AF8 and .text+0x68B3C run on throw frame 1. The normal path reads the fielder's chemistry throw state. The alternate path reads the ball's anti-chemistry flag.

`fn_3_168DFC` offsets the queued attachment coordinate before submitting a draw record to `fn_800A7D4C`. The vertical offset is `s32(game.rel .data[0x285A8 + 4 * rawCharID]) / 100000.0f`. There are 54 four-byte entries before the effect settings at +0x28680. `fn_3_168704` uses the same row after obtaining fresh attachment coordinates. Only the visual effect position is established.

| Character or build | ID | Signed row | Draw Y from initial Y=4 |
| --- | ---: | ---: | ---: |
| Retail DK | 2 | -250000 | 1.5 |
| Retail Blue Toad | 29 | -200000 | 2.0 |
| DK cloned into Blue Toad | 29 | -200000 | 2.0 |

These values came from 12 calls to the relocated retail PowerPC code using actor indices 0 and 4 and both normal and anti-chemistry calls. Each case began with attachment XYZ (12, 4, 27). The cloned game used Cloner `origin/main` at `df297cf`. The clone kept its donor's effect height. A future Cloner fix can copy this four-byte row from the clean source ID to each donor. Validate the draw that is submitted for both participants. This test did not measure ball trajectory or throw accuracy.

The source and header patch in `.agent/attempts/fn_3_168414.patch` supplies four complete typed candidates. Apply it once for the unit. Best harness differences were 22 lines for 168414, 10 register differences for 168A6C, 69 for 168704, and 44 for 168DFC. The two renderers differ in the initial 0x5C-stride clip/timer lookup. Their transform, animation, and draw code is recovered. The two queue functions retain the static-pool issue in the older short attempts. Retail uses one pool with sub-bases +0, +D8, +120, +360, +36C and +376. Preserve the existing matched event constructors while testing a data split.
