// 23 lines (2026-12-04, fable-3). Logic complete; see the Non-matching note in src/game/rep_3520.c.
// Tried without effect on the missing strength reduction: int/u32 count and i, `count--` as its own statement,
// `coinSlots[--count]`, `(coinSlots - 1)[count]`, pointer forms, s32 flag with `(u8)` test (same 23).
// Worse: flag and loop index as one variable (79), loop as a static inline with (bonus, count, isBonus)
// params in any order (56; that form does give the flag/`i` register sharing the target has).
void fn_3_139CA0(void) {
    UnkStructMinigame* bonus = NULL;
    u8 isBonus = FALSE;
    s32 count;
    s32 angle;
    f32 speed;
    f32 scale;
    s32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (--g_Minigame._1D50 > 0) {
        return;
    }
    count = lbl_3_data_21A04.coinsPerSpawn;
    if (g_Minigame._1D54 % lbl_3_data_21A04.bonusEvery == 0 && 100 - g_Minigame._1D6C >= 10 &&
        g_Minigame._B6C._40[0] == 0) {
        bonus = &g_Minigame._B6C;
        bonus->_40[0] = 1;
        count = 10;
        isBonus = TRUE;
    }
    angle = fn_3_9EE24(0x1000);
    speed = RandomF32_Game_Range(lbl_3_data_219B8.coinSpeedMin, lbl_3_data_219B8.coinSpeedMax);
    for (i = 0; i < 100; i++) {
        if (isBonus) {
            if (count != 0) {
                if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
                    g_Minigame.wallBall_coinsVisibleInd[i] = 2;
                    g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
                    g_Minigame._1D6C++;
                    bonus->coinSlots[count - 1] = i;
                    count--;
                }
            } else {
                bonus->_0.x = lbl_3_data_219AC.x;
                bonus->_0.y = lbl_3_data_219AC.y;
                bonus->_0.z = lbl_3_data_219AC.z;
                fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                           &bonus->_C.x, &bonus->_C.z);
                scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
                bonus->_C.x *= scale;
                bonus->_C.z *= scale;
                bonus->_C.y = RandomF32_Game_Range(lbl_3_data_219B8.bonusLiftMin, lbl_3_data_219B8.bonusLiftMax);
                break;
            }
        } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
            g_Minigame.wallBall_coinCoordinates[i].x = lbl_3_data_219AC.x;
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_219AC.y;
            g_Minigame.wallBall_coinCoordinates[i].z = lbl_3_data_219AC.z;
            fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                       &g_Minigame.wallBall_coinVelocity[i].x, &g_Minigame.wallBall_coinVelocity[i].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
            g_Minigame.wallBall_coinVelocity[i].x *= scale;
            g_Minigame.wallBall_coinVelocity[i].z *= scale;
            g_Minigame.wallBall_coinVelocity[i].y =
                RandomF32_Game_Range(lbl_3_data_219B8.coinLiftMin, lbl_3_data_219B8.coinLiftMax);
            g_Minigame.wallBall_coinsVisibleInd[i] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            g_Minigame._1D6C++;
            g_Minigame._1D54++;
            count--;
            if (count <= 0) {
                fn_3_90064(0x2E8);
                break;
            }
        }
    }
    g_Minigame._1D50 = RandomInt_Game_Range(lbl_3_data_21A04.spawnDelayMin, lbl_3_data_21A04.spawnDelayMax);
}
