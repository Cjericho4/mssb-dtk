/* Requires Dolphin/vec.h, math.h, string.h. Full update, 29 register/scheduling differences. */
typedef struct Rep3310CoinPhysics {
    u8 _pad0[0xC];
    f32 rotationScale;
} Rep3310CoinPhysics;

extern Rep3310CoinPhysics lbl_3_data_2188C;

void fn_3_119934(void) {
    StadiumObjEntry* actor;
    s32 i;
    Vec velocity;
    f32 angle;
    StadiumObjEntry* actors = (StadiumObjEntry*)g_hugeAnimStruct.entries_2D94;

    actors[165].visible = 0;
    for (i = 0; i < 15; i++) {
        s32 id = i + 130;
        u8 state;
        s32 type;
        actor = (StadiumObjEntry*)&g_hugeAnimStruct.entries_2D94[id];
        actor->visible = 0;
        state = g_Minigame.wallBall_coinsVisibleInd[i];
        type = ((u8*)&g_Minigame)[0x1B19 + state] - 2;
        if (type == 2) {
            if (state >= 1 && state <= 6) {
                actors[165].visible = 1;
                actors[165].pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
                actors[165].pos.y = g_Minigame.wallBall_coinCoordinates[i].y;
                actors[165].pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
                fn_8001D0D0(165, lbl_3_data_22650[type]);
                actors[165].rot.y += 0.005f;
                if (actors[165].rot.y > 3.1415927f) {
                    actors[165].rot.y -= 6.2831855f;
                }
            }
        } else if (state >= 1 && state <= 6) {
            actor->visible = 1;
            actor->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            actor->pos.y = g_Minigame.wallBall_coinCoordinates[i].y;
            actor->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            fn_8001D0D0(id, lbl_3_data_22650[type]);
            actor->rot.y += 0.005f;
            if (actor->rot.y > 3.1415927f) {
                actor->rot.y -= 6.2831855f;
            }
        }
    }
    for (i = 15; i < 35; i++) {
        s32 id = i + 130;
        actor = (StadiumObjEntry*)&g_hugeAnimStruct.entries_2D94[id];
        actor->visible = 0;
        if (g_Minigame.turnOverStatus == 0 && g_Minigame.wallBall_coinsVisibleInd[i] == 1) {
            actor->visible = 1;
            actor->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            actor->pos.y = -g_Minigame.wallBall_coinCoordinates[i].y;
            actor->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            fn_8001D0D0(id, 5.0f);
            if (g_Minigame.wallBall_coinsVisibleFrameCounter[i] == 0) {
                actor->rot.x = RandomF32_Game_Range(-3.1415927f, 3.1415927f);
                memcpy(&velocity, &g_Minigame.wallBall_coinVelocity[i], sizeof(velocity));
                velocity.y = 0.0f;
                PSVECNormalize(&velocity, &velocity);
                angle = acos(velocity.x);
                if (velocity.z < 0.0f) {
                    angle = 6.2831855f - angle;
                }
                actor->rot.y = angle;
            } else if (lbl_80366158._28 == 0) {
                memcpy(&velocity, &g_Minigame.wallBall_coinVelocity[i], sizeof(velocity));
                velocity.y = 0.0f;
                actor->rot.x += 0.05f * PSVECMag(&velocity) / lbl_3_data_2188C.rotationScale;
            }
        }
    }
}
