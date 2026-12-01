/* Nine scheduling/register differences at the end of case 2. */
void fn_2_18148(MenusAnimationTask* task) {
    u8 mode;
    switch (task->stage) {
    case 0:
        task->animation = &g_hugeAnimStruct.fielderStructs[task->side];
        task->animation->unk252 = task->captains[task->side];
        task->enabled = lbl_2_bss_100B8.values[task->side];
        g_hugeAnimStruct.fielderStructs[task->side].unk_25D = 0;
        task->animation->unk68 = -1;
        lbl_2_bss_100B4[1] = 1;
        task->stage++;
        break;
    case 1:
        ARAMTransfer(&lbl_2_data_241C[(s8)task->captains[task->side]], task->animation->aux, 0, NULL);
        task->stage++;
        break;
    case 2:
        if (lbl_803C6CF8.allowLoad != 1) break;
        fn_2_16F78(task->side);
        mode = g_d_GameSettings._10;
        if (mode == 0 && lbl_803C66B0.padSide[0] == 0 && task->side == 1) {
            g_hugeAnimStruct.fielderStructs[task->side].unk_25D = 0;
        } else {
            g_hugeAnimStruct.fielderStructs[task->side].unk_25D = task->enabled != 0;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE || mode != 0 || lbl_803CBBCC->previousSelection == 5) {
            fn_2_14BB8(task->side, 1);
        } else if (lbl_2_bss_100B8.actionFlags[0] != 0) {
            fn_2_14BB8(task->side, task->side != 0);
        }
        task->stage = 0;
        lbl_2_bss_100B4[1] = 0;
        lbl_2_bss_100B8.flags32[0] = 1;
        lbl_2_bss_100B8.active[4] = 1;
        lbl_2_bss_100B8.flags[task->side + 2] = 0;
        break;
    }
}
