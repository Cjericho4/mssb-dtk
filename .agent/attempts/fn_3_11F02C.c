/* Place after rep3448ShouldClose in src/game/rep_3448.c. */
u8 fn_3_107CD0(void);
s32 fn_3_107C88(void);

extern u8 lbl_3_data_24E04[];

void fn_3_11F02C(void) {
    u32 player;
    DrawingSceneStruct* scene = lbl_803CC1B8;
    u32 i;
    u32 points;
    u32 leader;
    u32 tied;
    u32 changed = 0;
    s32 delta;

    if (rep3448ShouldClose()) {
        fn_80034CEC((u32)scene);
        fn_800B0A14_removeQueue();
        return;
    }
    switch (scene->eventID) {
    case 0:
        fn_80034E20(scene, lbl_3_data_24E04);
        for (i = 0; i < 4; i++) {
            fn_800363D8(scene, i + 9, 1, 0x65, i);
            lbl_80371C30[17 + scene->unkIndex + i].obj->field_0x5C = inMemRoster[0][i].stats.CharID << 16;
        }
        i = 0;
        do {
            lbl_80371C30[37 + scene->unkIndex + i].obj->flags &= ~2;
            i++;
        } while (i < 4);
        scene->eventID = 1;
        break;
    case 1:
        leader = fn_3_107CD0();
        tied = fn_3_107C88();
        for (player = 0; player < 4; player++) {
            if (g_Minigame._1DFC[player] != 0) {
                g_Minigame._1DFC[player] = 0;
                lbl_80371C30[1 + scene->unkIndex + player].obj->field_0x5C = 0;
                lbl_80371C30[1 + scene->unkIndex + player].obj->field_0x68 = 1;
            }
            if (g_Minigame.targetPointsArray[player] > g_Minigame.miniGameCurrentPoints[player]) {
                g_Minigame.targetPointsArray[player] = g_Minigame.miniGameCurrentPoints[player];
            }
            delta = g_Minigame.targetPointsArray[player] - g_Minigame.minigamePointsPair[player].current;
            if (delta > 0) {
                g_Minigame.minigamePointsPair[player].current++;
                scene->field14_0x24[player] = 1;
                changed = 1;
            } else if (delta < 0) {
                g_Minigame.minigamePointsPair[player].current--;
                changed = 1;
            } else if (scene->field14_0x24[player] != 0) {
                scene->field14_0x24[player] = 0;
                lbl_80371C30[25 + scene->unkIndex + player].obj->field_0x5C = 0;
                lbl_80371C30[25 + scene->unkIndex + player].obj->field_0x68 = 1;
                lbl_80371C30[29 + scene->unkIndex + player * 2].obj->field_0x5C = 0;
                lbl_80371C30[30 + scene->unkIndex + player * 2].obj->field_0x5C = 0;
            }
            points = g_Minigame.minigamePointsPair[player].current;
            if (points > 99) {
                points = 99;
            }
            fn_800363D8(scene, 29 + player * 2, 1, 0x66, (points % 100) / 10);
            fn_800363D8(scene, 30 + player * 2, 1, 0x66, points % 10);
            if (!tied && g_Minigame.minigamePointsPair[player].current == g_Minigame.minigamePointsPair[leader].current) {
                lbl_80371C30[37 + scene->unkIndex + player].obj->flags |= 2;
            } else {
                lbl_80371C30[37 + scene->unkIndex + player].obj->flags &= ~2;
            }
        }
        break;
    }
    if (changed != 0) {
        sndFXStartEx(0x1C0, lbl_800EFBA4._pad9[0], 0x3F, 0);
    }
}

