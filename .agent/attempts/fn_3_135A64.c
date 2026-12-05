// 33 register-only lines (2026-12-04, fable-3). Typed arrays now exist (wallBallBeams, wallBallStunFrames).
// Tried: decl orders, block-scoped locals, if-nesting instead of continue, inner loop as static inline (38),
// whole per-player body as static inline (38). Target wants the inner strength-reduced pointers (r24/r23)
// allocated between `player` and `beam`; every form here puts them at r29/r28.
/* Non-matching: 33 register-only lines. Target allocates outer loop pointers r29/r28, base r27, fielder r26,
 * player r25, inner loop pointers r24/r23, beam r22, heading r21; this gives the inner pointers r29/r28. */
// Stuns any free player who walks into one of the four beams: drops their coins and starts the stun animation.
void fn_3_135A64(void) {
    Fielder* fielder;
    s32 player;
    s32 beam;
    s16 heading;
    f32 dist;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (g_Minigame._1D48 < 0.3f) {
        return;
    }
    for (player = 0; player < 4; player++) {
        if (g_Minigame.minigameFielderIndex[player] < 0 || player == (s8)g_Minigame._1D6D ||
            g_Minigame.starDashStunType[player] != 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
        if (fielder->unk203 != 0 && fielder->unk204 > 3) {
            continue;
        }
        /* FAKEMATCH: the heading is sign-extended after the call although rep_1838.h declares an s16 return. */
        heading = ((s32 (*)(f32, f32))fn_3_9FB8C)(fielder->pos[0] - lbl_3_data_219AC.x, fielder->pos[2] - lbl_3_data_219AC.z);
        for (beam = 0; beam < 4; beam++) {
            if (fn_3_9FCF8(heading, g_Minigame.starDashAngles[beam]) <= 0x200) {
                dist = fn_3_9EFD0(&g_Minigame.wallBallBeams[beam].start, &g_Minigame.wallBallBeams[beam].end,
                                  (VecXYZ*)fielder->pos, NULL);
                if (dist < lbl_3_data_21A54.unk_0x08 + lbl_3_data_47BC[fielder->unk1C9] && dist >= 0.0f) {
                    fn_3_1360BC(player);
                    g_Minigame.starDashStunType[player] = 3;
                    g_Minigame.wallBallStunFrames[player] = 0;
                    fn_3_25844(g_Minigame.minigameFielderIndex[player], 2);
                    fn_3_6C854(g_Minigame.players.characterIndex[player], 2);
                    break;
                }
            }
        }
    }
}
