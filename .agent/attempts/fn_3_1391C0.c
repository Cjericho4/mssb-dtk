// 89 register-only lines (2026-12-04, fable-3); instructions, float schedule and stack all match.
// Target: bonus r31, loop-1 i r30, g_Minigame r29, angle r28, &21A04 r27, &219B8 r26, slot pointer r25;
// loop 2 uses different registers for i/angle (r26/r30), so the two bursts are probably separate scopes or inlines.
// No effect: every declaration order tried, block-scoped i/slot/angle per loop, bounce written out by hand or as
// an inline over (pos, vel), `bonus` initialised at its declaration, dropping the `slot` local (176, worse).
// Whole body as `static inline f(UnkStructMinigame* bonus)` is not inlined by MWCC (too large).
// Same symptom as fn_3_135A64 and fn_3_139CA0: user variables sit above loop temporaries in the target.
void fn_3_1391C0(void) {
    VecSrcDst segment;
    CollisionStruct hit;
    UnkStructMinigame* bonus;
    Fielder* fielder;
    s32 i;
    s32 taker;
    s32 slot;
    s32 angle;
    f32 speed;
    f32 best;
    f32 distSq;
    f32 reach;
    f32 dx;
    f32 dz;
    f32 scale;

    bonus = &g_Minigame._B6C;
    segment.src.x = bonus->_0.x;
    segment.src.y = -bonus->_0.y;
    segment.src.z = bonus->_0.z;
    bonus->_C.y += lbl_3_data_219B8.coinGravity;
    bonus->_0.x = bonus->_C.x + bonus->_0.x;
    bonus->_0.y = bonus->_C.y + bonus->_0.y;
    bonus->_0.z = bonus->_C.z + bonus->_0.z;
    bounceBonusOffWalls(bonus, &segment, &hit);
    segment.dst.x = bonus->_0.x;
    segment.dst.y = -bonus->_0.y;
    segment.dst.z = bonus->_0.z;
    if (fn_3_1373E0(&segment, (Vec*)&bonus->_C, &hit, lbl_3_data_219B8.bonusRadius)) {
        bonus->_0.x = hit.position.x;
        bonus->_0.y = hit.position.y;
        bonus->_0.z = hit.position.z;
        memcpy(&bonus->_C, &hit.normal, sizeof(bonus->_C));
        bounceBonusOffWalls(bonus, &segment, &hit);
    }
    if (bonus->_0.y < lbl_3_data_219B8.unk38) {
        for (i = 0; i < 10; i++) {
            slot = bonus->coinSlots[i];
            g_Minigame.wallBall_coinCoordinates[slot].x = bonus->_0.x;
            g_Minigame.wallBall_coinCoordinates[slot].y = bonus->_0.y;
            g_Minigame.wallBall_coinCoordinates[slot].z = bonus->_0.z;
            angle = fn_3_9EE24(0x1000);
            fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                       &g_Minigame.wallBall_coinVelocity[slot].x, &g_Minigame.wallBall_coinVelocity[slot].z);
            scale = RandomF32_Game_Range(-lbl_3_data_219B8.burstSpeedMin, lbl_3_data_219B8.burstSpeedMax);
            g_Minigame.wallBall_coinVelocity[slot].x *= scale;
            g_Minigame.wallBall_coinVelocity[slot].z *= scale;
            g_Minigame.wallBall_coinVelocity[slot].y =
                RandomF32_Game_Range(lbl_3_data_219B8.burstLiftMin, lbl_3_data_219B8.burstLiftMax);
            g_Minigame.wallBall_coinsVisibleInd[slot] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[slot] = 0;
        }
        bonus->_40[0] = 0;
        return;
    }
    best = 99999.9f;
    for (i = 0, taker = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->unk203 != 0 && fielder->unk204 > 3) {
            continue;
        }
        if (fielder->unk16C + fielder->unk_0xC < bonus->_0.y) {
            continue;
        }
        reach = lbl_3_data_219B8.bonusRadius + lbl_3_data_47BC[fielder->unk1C9];
        dz = fielder->pos[2] - bonus->_0.z;
        dx = fielder->pos[0] - bonus->_0.x;
        reach *= reach;
        distSq = dx * dx + dz * dz;
        if (distSq < reach && distSq < best) {
            best = distSq;
            taker = i;
        }
    }
    if (taker >= 0) {
        g_Minigame.miniGameCurrentPoints[taker] += lbl_3_data_21A04.unk_0x0A * 10;
        for (i = 0; i < 10; i++) {
            slot = bonus->coinSlots[i];
            g_Minigame.wallBall_coinCoordinates[slot].x = bonus->_0.x;
            g_Minigame.wallBall_coinCoordinates[slot].y = bonus->_0.y;
            g_Minigame.wallBall_coinCoordinates[slot].z = bonus->_0.z;
            angle = fn_3_9EE24(0x1000);
            speed = RandomF32_Game_Range(lbl_3_data_219B8.coinSpeedMin, lbl_3_data_219B8.coinSpeedMax);
            g_Minigame.wallBall_coinsVisibleInd[slot] = 3;
            fn_3_9F9C8(angle, &g_Minigame.wallBall_coinVelocity[slot].x, &g_Minigame.wallBall_coinVelocity[slot].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
            g_Minigame.wallBall_coinVelocity[slot].x *= scale;
            g_Minigame.wallBall_coinVelocity[slot].z *= scale;
            g_Minigame.wallBall_coinVelocity[slot].y =
                RandomF32_Game_Range(lbl_3_data_219B8.coinLiftMin, lbl_3_data_219B8.coinLiftMax);
            g_Minigame.wallBall_coinsVisibleFrameCounter[slot] = 0;
        }
        fn_3_90064(0x30A);
        bonus->_40[0] = 0;
        lbl_3_common_bss_34C58._30 = lbl_3_data_88DC[1];
    }
}
