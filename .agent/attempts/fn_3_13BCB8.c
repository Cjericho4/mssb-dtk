// 15 lines (2026-12-04, fable-3); every instruction present, only registers / three addi lines differ.
// Matters: decl order `ballIdx, i, slot`; `for (ballIdx = 0; ...)` as the second ball loop's own init;
// `s32 difficulty` local with `lbl_3_data_21A88[(u8)difficulty]` for the clrlslwi; `*(s8*)&_1D6D = -1`.
// No effect / worse: ballIdx initialised before or inside the clear loop's for-init (17), `state3D = ballIdx`,
// chained `i = ballIdx = 0` (23), u8 ballIdx (54), moving `slot++`, explicit spawn pointer (34-42).
void fn_3_13BCB8(void) {
    Rep3520Bss_B700* bss = &lbl_3_bss_B700;
    Fielder* fielder;
    s32 ballIdx;
    s32 i;
    s32 slot;
    u8 strength;
    s32 difficulty;

    if (g_GameLogic._125 == 0) {
        fn_3_59A90();
        resetMinigameRound();
        if (g_Minigame.multiPlayerInd == 0) {
            g_Minigame._17C4 = lbl_3_data_21984[g_Minigame.soloMinigameDifficulty] * 60;
            strength = lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            g_Minigame.players.aIStrength[0] = strength;
            g_Minigame.players.aIStrength[1] = strength;
            g_Minigame.players.aIStrength[2] = strength;
            g_Minigame.players.aIStrength[3] = strength;
        } else {
            if (g_Minigame._1A3C != 0) {
                strength = lbl_3_data_2127C[7][0];
                g_Minigame.players.aIStrength[0] = strength;
                g_Minigame.players.aIStrength[1] = strength;
                g_Minigame.players.aIStrength[2] = strength;
                g_Minigame.players.aIStrength[3] = strength;
            }
            g_Minigame._17C4 = lbl_3_data_21984[4] * 60;
        }
        fn_3_58870();
        for (i = 0, slot = 0; i < 4; i++) {
            if (g_Minigame.players.characterIndex[i] < 0) {
                continue;
            }
            g_Minigame.players.fielderRosterIDs[slot] = i;
            g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]] = slot + 2;
            setFielderValues(i, g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]]);
            fielder = &g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]]];
            g_Minigame.starDashStunType[i] = 0;
            fielder->unk20D = i;
            fielder->pos[0] = lbl_3_data_2198C[slot].x;
            fielder->pos[2] = lbl_3_data_2198C[slot].z;
            fielder->pos[1] = 0.0f;
            fielder->unk_0xC = 0.0f;
            fielder->unk1D2 = 0;
            fielder->unk48 = -1.5707964f;
            slot++;
        }
        for (i = 0; i < 100; i++) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        }
        g_Minigame._1D50 = 30;
        g_Minigame._1D6C = 0;
        g_Minigame._1D54 = 0;
        g_Minigame._B6C._40[0] = 0;
        g_Minigame._72A = 0;
        g_Minigame._1D52 = 600;
        /* FAKEMATCH: the s8 store gives `li -1`; the shared field is declared u8. */
        *(s8*)&g_Minigame._1D6D = -1;
        g_Minigame._1D72 = 0;
        g_Minigame._1D73 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.wallBallBeams[i].start.y = lbl_3_data_21A48.y;
            g_Minigame.wallBallBeams[i].end.y = lbl_3_data_21A48.y;
            g_Minigame.starDashAngles[i] = i * 0x400;
        }
        for (i = 0; i < 40; i++) {
            g_Minigame.objects[i].active = 0;
            g_Minigame.objects[i].pos.y = lbl_3_data_21A48.y;
            g_Minigame.objects[i].unk_0x22 = 0;
        }
        if (g_Minigame.multiPlayerInd == 0 && g_Minigame._1A3C == 0) {
            difficulty = g_Minigame.soloMinigameDifficulty;
            bss->unk_0x81 = difficulty;
            bss->ballCount = lbl_3_data_21A88[(u8)difficulty];
        } else {
            bss->unk_0x81 = 3;
            bss->ballCount = 4;
        }
        for (i = 0; i < 4; i++) {
            memset(&g_Minigame.wallBallBalls[i].pos, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].vel, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].rot, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].rotVel, 0, sizeof(Vec));
            g_Minigame.wallBallBalls[i].state3D = 0;
        }
        for (ballIdx = 0; ballIdx < bss->ballCount; ballIdx++) {
            g_Minigame.wallBallBalls[ballIdx].timer38 =
                lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0] * 60 +
                fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][1] -
                            lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0]) * 60);
            g_Minigame.wallBallBalls[ballIdx].unk_0x30 = 360 / bss->ballCount * ballIdx;
            g_Minigame.wallBallBalls[ballIdx].unk_0x34 =
                g_Minigame.wallBallBalls[ballIdx].unk_0x30 + 360 / lbl_3_data_21A88[bss->unk_0x81];
        }
        for (i = 0; i < 4; i++) {
            g_Minigame._1D78[i] = 0;
        }
        g_Minigame._1D76 = 0;
        g_Minigame._CCC = lbl_3_data_21B10[0];
        g_Minigame._CCE[0] = 0;
        g_Minigame.playerIDWithPowerup[0] = -1;
        initWallBallBeamTexture(bss);
        fn_3_169600();
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        fn_3_C39C8();
        g_GameLogic._125++;
    } else {
        fn_3_5A6D4(5);
    }
}
