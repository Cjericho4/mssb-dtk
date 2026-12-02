# Ball presentation

The ball’s ground marker (`fn_3_695F8`) uses the saved ground height and a 0.04 world-unit offset. Wario/Waluigi garlic hits or pitches move it on alternating frames. A fielder action overrides the position with the recorded catch coordinates, and a note block overrides X/Z. The marker is visible only on supported collision codes when the caller enables it. It does not use a character table.

## Character-specific batted and pitched ball trails

The character-indexed bytes at game.rel .data+0x6940 select trail textures. Only the first 54 bytes apply to character IDs. `fn_3_685F0` chooses mode 11 on a connected non-captain star swing at contact frame 2, and mode 10 for the pitch halo flag when a captain star pitch is inactive. `fn_3_67620` uses the raw batter ID (+0x62) or pitcher ID (+0x11A). It selects texture header `33 + table[character]` in the archive loaded from descriptor .data+0x11380. The trail renderer `fn_3_67C34` passes that header to SetDisplayStateTexture.

The GYQE01 Cloner at df297cff leaves this byte on the donor. DK in Blue Toad slot 29 binds blue texture 34 instead of reddish texture 33. Goomba in Green Toad slot 31 binds green texture 36 instead of brown texture 39. The decoded 64×64 RGBA images differed on 3,689 and 3,708 of 4,096 texels respectively. Replaying the native dispatch and renderer with just the one source byte copied restored the original texture for both roles and both models. The game did not need a separate custom texture archive. The experiment used the generated games’ real assets and instructions, a controlled runtime archive base and active-effect inputs. It did not capture the composited game screen. See `.agent/attempts/fn_3_67620.trail-receipt.json`.

The full typed 664-byte setup is in `.agent/attempts/fn_3_67620.patch`. It reproduces the trail texture selection, fade setup and history setup. The remaining 43 lines reflect register and addressing choices when emitting the two GPU strips.

The landing marker (`fn_3_692E0`) checks fielding preferences for the fielding team. Practice can enable the ordinary marker directly. The marker hides on dead balls, low hits, garlic effects and certain star swings. Its size depends on the estimated frames until landing. These conditions do not use a per-character ID.

The complete trail drawing callback `fn_3_67C34` binds the texture selected during setup. With a texture it modulates vertex color and uses additive blending. With no texture it renders vertex color with ordinary alpha blending. The two GPU strips each provide separate positions, colors and UVs.

The 492-byte trail-update candidate in `.agent/attempts/fn_3_67A48.patch` differs on three lines. Both remaining loads use the parent +0x1438; retail first takes the history subobject address at +0x1430 and reads +8. Per distinct point, this code samples the fielder action’s saved catch position when active, otherwise the ball position; draw jobs require two history entries.

The complete effect dispatcher (`fn_3_685F0`) chooses modes 8 and 9 for favorable and adverse chemistry throws. It calls `fn_3_168FA0` for the target and then the throwing fielder. It assigns 90 frames to either throw effect. A separate path handles modes 10 and 11 for character-specific star trails.

`fn_3_68BB4` calculates the rendered ball’s three rotation angles. Its 5/6 ball-effect models spin in opposite directions depending on the current pitcher or batter’s handedness. The other model branches use pitch stage, ball velocity, contact result or bounce state; this function has no character-indexed table.
