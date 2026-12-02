## Held-ball attachment and impact release

- `fn_3_B940` selects the attachment for the fielder in possession. Birdo (raw slot 17) uses bone 66 while the vacuum flag is set. Petey (raw slot 38) uses bone 9. A Magikoopa family (DOL family table byte 1 equals 33) uses wand bones 79 or 78 by fielding arm. Other players use bones 25 or 19. The Magikoopa path keeps four frames of attachment offsets. Mini-games translate the fielder index through their own roster before looking up the animation.
- The native coordinate lookup clears all coordinates when the model lacks the requested bone. This caller does not check the result. `fn_3_A9354` adds the resulting offset to the fielder position to place a loose ball after impact.
- Replayed both retail functions and the DOL bone lookup on three verified Cloner outputs, both detail levels, both fielding arms and two positions. A DK on Red Magikoopa slot 34 looked up missing bones 79/78 with either UI choice. On a controlled grass surface, a fielder at (18,1,30) dropped the ball at (0,0.5,0). Blue Magikoopa on Green Toad slot 31 used hand bones 25/19 in place of its wand. Stock DK, Red Magikoopa, Green Toad, Birdo and Petey served as controls. This isolated PowerPC replay used real model bone IDs, controlled transforms, collision and randomness. It used an affine reference for the SDK matrix multiply on successful lookups. All 72 cases passed their expected assertions.
- `.agent/attempts/fn_3_B940.patch` reconstructs all branches. Six scheduled loads/stores differ in the last Magikoopa offset-history move. The per-function attempt cap was reached.

- `fn_3_C9F4` updates possession timers, ball history and all 360 forecast positions. While a fielder holds the ball, this function sets the logical ball position to that fielder’s position. The render path separately adds the attachment history for a Magikoopa in `fn_3_697CC`.

### Correcting both the hand lookup and the visible ball

The replay supplied model-source IDs through a private 54-byte donor-to-model table at two raw-ID reads. It left the six-byte DOL identity table unchanged.

- In `fn_3_B940` replace the raw model selection at game.rel .text+0xB9B4. This read selects the bone before the four-frame attachment update.
- In `fn_3_697CC` route the corresponding read at game.rel .text+0x69D3C. A possessed ball on a Magikoopa uses the average of the previous three attachment positions and enables the separate ball sprite. Ordinary held balls leave that sprite hidden.
- The two corrections together restored stock source behavior in all 24 corrected clone cases. Both fielding arms, detail levels and positions matched on the selected bone, all four history vectors, loose-ball coordinates, render visibility and render coordinates. Single-site controls demonstrated that both changes matter. With the hand fix alone, DK no longer dropped the ball at field origin but still showed a separate ball object. With the render fix alone, the drop still went to field origin.

The 112-case isolated instruction replay used the game and DOL from regenerated, verified Cloner outputs. Source and donor UI choices were tested for DK on Red Magikoopa. A Blue Magikoopa on Green Toad provided a reverse control. The conditional reads were substituted in emulator memory. The compact receipt is `.agent/attempts/fn_3_B940.held-ball-receipt.json`.
