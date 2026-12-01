/* Replaces the older patch. Uses the on-team position at +0x30 and each chosen stat row at +0x24. */
void fn_2_18398(void) {
    MenusAnimationTask* task = (MenusAnimationTask*)lbl_803CC1B8;
    s32 side;
    u8 command;
    u8 mode;
    u8 source;
    switch (task->state) {
    case 0:
        command = lbl_2_bss_100B8.commands[lbl_2_bss_100B8.readIndex];
        if ((s8)command == -1) {
            lbl_2_bss_100B8.active[4] = 0;
            lbl_2_bss_100B8.active[7] = 1;
            lbl_2_bss_100B8.active[6] = 0;
            lbl_2_bss_100B8.flags32[0] = 0;
            lbl_2_bss_1224 = NULL;
            fn_800B0A14_removeQueue();
            break;
        }
        task->side = command;
        lbl_2_bss_100B8.commands[lbl_2_bss_100B8.readIndex] = -1;
        lbl_2_bss_100B8.readIndex = (lbl_2_bss_100B8.readIndex + 1) % 10;
        lbl_2_bss_100B8.active[6] = 1;
        lbl_2_bss_100B8.active[7] = 0;
        lbl_2_bss_100B8.selections[task->side] = task->side;
        task->state = 1;
        task->queue.unk10 = 0;
        mode = g_d_GameSettings.GameModeSelected;
        source = lbl_8034E9A0.unk4755;
        if (source == 0) {
            if (mode == GAME_TYPE_CHALLENGE) {
                task->captains[task->side] = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_2_bss_F410.selections[(u8)(s8)task->side]];
            } else {
                task->captains[task->side] = lbl_800FE5D4[lbl_2_bss_F410.selections[(u8)(s8)task->side]];
            }
            if (task->side == 2) task->side = 0;
        } else if (source == 1) {
            side = task->side;
            switch (side) {
            case 0: case 1:
                task->captains[side] = inMemRoster[side][lbl_2_bss_F410.rosterPosition[side] - (11 * side + 2)].stats.CharID;
                break;
            case 2: case 3:
                task->captains[side] = lbl_2_bss_F410.gridPick[side - 2];
                break;
            }
        }
    case 1:
        fn_2_18148(task);
        if (lbl_2_bss_100B4[0] != 0 && lbl_2_bss_100B4[1] == 0) {
            lbl_2_bss_1224 = NULL;
            lbl_2_bss_100B8.active[4] = 0;
            lbl_2_bss_100B8.active[7] = 1;
            lbl_2_bss_100B8.active[6] = 0;
            lbl_2_bss_100B8.flags32[0] = 0;
            task->state = 0;
            fn_800B0A14_removeQueue();
        } else if (lbl_2_bss_100B8.active[4] != 0) {
            lbl_2_bss_100B8.active[4] = 0;
            lbl_2_bss_100B8.active[6] = 0;
            task->state = 0;
        }
        break;
    }
}
