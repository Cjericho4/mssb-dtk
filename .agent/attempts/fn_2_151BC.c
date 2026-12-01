/* Register-allocation near match; see menus__menus__rep_04B0.md. */
static inline void animateCaptainPreview(u8 index, s32 state) {
    switch (state) {
    case 0: {
        s32 actor = index;
        AnimateCharacter(actor, 0x6A, 0, 1, 1, 0, 0, -1);
        QueueCharacterAnimation(actor, 0x6B, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8.flags[index] = 0;
        break;
    }
    case 1:
        AnimateCharacter(index, 0x69, 1, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8.flags[index] = 1;
        break;
    }
}

void fn_2_151BC(u8 side) {
    s32 i;
    if (lbl_2_bss_100B8.actionFlags[side] != 0) {
        lbl_2_bss_100B8.actionFlags[side] = 0;
        lbl_2_bss_100B8.pendingActions[side] = 0;
        lbl_8034E9A0.charTaken[lbl_8034E9A0.players[side]] = 0;
        fn_8004E5B4(side, lbl_8034E9A0.players[side], 0);
    } else if (side != 0) {
        if (lbl_803297E0.captainPickerOpen[side] != 0) lbl_803297E0.captainPickerOpen[side] = 0;
        if (g_d_GameSettings._10 == 0) {
            s32 controller;
            fn_2_16A74(side, 0);
            controller = lbl_8034E9A0.controllerIndices[lbl_803C66B0.padSide[0]];
            lbl_803C6028.randomTimer[controller] = -1;
            lbl_8034E9A0.charTaken[lbl_8034E9A0.players[0]] = 0;
            lbl_2_bss_100B8.actionFlags[0] = 0;
            lbl_2_bss_100B8.pendingActions[0] = 0;
            lbl_803C66B0.padSide[0] = 0;
            fn_8004E5B4(0, lbl_8034E9A0.players[0], 0);
            lbl_8034E9A0.players[0] = -1;
            lbl_8034E9A0.players[1] = -1;
            fn_800625A4(0, 4);
            animateCaptainPreview(side ^ 1, 1);
        } else {
            lbl_8034E9A0.controllerFlags[lbl_8034E9A0.controllerIndices[1]] = 1;
            if (lbl_2_bss_100B8.actionFlags[0] != 0) {
                lbl_803C66B0.padSide[0] = lbl_803C66B0.padSide[1] = 1;
            } else {
                lbl_803C66B0.padSide[0] = lbl_803C66B0.padSide[1] = 0;
            }
            lbl_803C5EA4.unk5 = 0;
            lbl_803C6028.randomTimer[lbl_8034E9A0.controllerIndices[lbl_803C66B0.padSide[side]]] = -1;
            if (lbl_803CBBCC->previousSelection == 10 && lbl_2_bss_100B8.actionFlags[0] == 0) {
                lbl_8034E9A0.charTaken[lbl_8034E9A0.players[0]] = 0;
                fn_8004E5B4(0, lbl_8034E9A0.players[0], 0);
                lbl_8034E9A0.players[0] = -1;
                lbl_8034E9A0.players[1] = -1;
            }
            lbl_2_bss_100B8.actionFlags[side] = 0;
            lbl_2_bss_100B8.pendingActions[side] = 0;
            lbl_803C66B0.padSide[side] = 0;
            if (lbl_2_bss_100B8.actionFlags[0] != 0) fn_800625A4(side, 5);
            else fn_800625A4(side, 4);
        }
    } else {
        lbl_803C6028.randomTimer[lbl_8034E9A0.controllerIndices[0]] = -1;
        if (lbl_8034E9A0.controllerIndices[1] != -1) lbl_803C6028.randomTimer[lbl_8034E9A0.controllerIndices[1]] = -1;
        lbl_803297E0.captainPickerOpen[0] = lbl_803297E0.captainPickerOpen[1] = 0;
        lbl_2_bss_100B4 = 1;
        for (i = 0; i < lbl_2_bss_100B8.count; i++) fn_2_16A74(i, 0);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            lbl_803CBBC4.unk0 = 2;
        } else {
            if (g_d_GameSettings._10 == 0) {
                fn_800625A4(0, 2);
                fn_800625A4(1, 2);
            } else if (g_d_GameSettings._10 == 1) {
                fn_800625A4(0, 2);
                fn_800625A4(1, 2);
            }
            lbl_803CBCD8.unk2 = 0x14;
        }
        lbl_2_bss_F468.flags45[0] = lbl_2_bss_F468.flags45[1] = 0;
        lbl_803CBBCC->state = 8;
    }
    if (g_d_GameSettings._10 == 1) animateCaptainPreview(side, 1);
    fn_2_1C34(PAD_BUTTON_B);
}
