/* Seven register-allocation differences in the second controller cursor switch. */
static inline s32 updateCaptainHold(s32 previous, s32 current, u8 index, u8 value) {
    if (current != previous) {
        lbl_2_bss_100B8.holdTimers[index] = 1;
    } else if (lbl_2_bss_100B8.holdTimers[index] != 0) {
        if (++lbl_2_bss_100B8.holdTimers[index] >= 15) {
            lbl_2_bss_100B8.active[index] = 1;
            lbl_2_bss_100B8.holdTimers[index] = 0;
            fn_2_16A48(index, value);
        }
    }
    return lbl_2_bss_100B8.holdTimers[index];
}

static inline void assignCaptainCursor(s32 side, s32 controller) {
    switch (controller) {
    case 0: fn_8004E504(0, lbl_2_bss_F410.selections[side], -1, -1, -1); break;
    case 1: fn_8004E504(0, -1, lbl_2_bss_F410.selections[side], -1, -1); break;
    case 2: fn_8004E504(0, -1, -1, lbl_2_bss_F410.selections[side], -1); break;
    case 3: fn_8004E504(0, -1, -1, -1, lbl_2_bss_F410.selections[side]); break;
    }
}

void fn_2_14790(void) {
    s8 joiningPort = -1;
    s32 port;
    s32 previous;

    if (lbl_2_bss_100B8.active[5] == 0 || lbl_2_bss_100B8.active[6] != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) return;
    if (lbl_803C66B0.flags[1] == 1) return;
    for (port = 1; port < 4; port++) {
        if (lbl_8034E9A0.controllerFlags[port] != 0 && (lbl_803C77B8.controllers[port].pressed & PAD_BUTTON_A)) {
            joiningPort = port;
            break;
        }
    }
    if (joiningPort == -1) return;
    if (lbl_803C5EA4.unk5 != 0) return;
    if (lbl_2_bss_100B8.actionFlags[1] != 0) {
        lbl_2_bss_100B8.actionFlags[1] = 0;
        lbl_2_bss_100B8.pendingActions[1] = 0;
        fn_8004E5B4(1, lbl_8034E9A0.players[1], 0);
        lbl_8034E9A0.charTaken[lbl_8034E9A0.players[1]] = 0;
        lbl_8034E9A0.players[1] = -1;
    }
    lbl_8034E9A0.controllerFlags[joiningPort] = 0;
    lbl_803C5EA4.unk5 = 1;
    lbl_8034E9A0.controllerIndices[joiningPort] = lbl_8034E9A0.controllerIndices[1];
    lbl_8034E9A0.controllerIndices[1] = joiningPort;
    lbl_803C66B0.padSide[0] = 0;
    lbl_803C66B0.padSide[1] = 1;
    if (lbl_8034E9A0.charTaken[0] != 0 || lbl_2_bss_F410.selections[0] == 0) {
        lbl_803C6724.captainTableIndex[1] = 1;
    } else {
        lbl_803C6724.captainTableIndex[1] = 0;
    }
    lbl_803C6028.unk74[lbl_8034E9A0.controllerIndices[1]] = 0;
    fn_800625A4(1, 1);
    g_d_GameSettings._10 = 1;
    lbl_803297E0.captainPickerOpen[1] = 0;
    lbl_803C6028.randomTimer[1] = -1;
    if (lbl_2_bss_F410.selections[0] == 0) lbl_2_bss_F410.selections[1] = 1;
    else lbl_2_bss_F410.selections[1] = 0;
    {
        s32 controller = lbl_8034E9A0.controllerIndices[1];
        lbl_803C6028.unk74[controller] = 0;
        assignCaptainCursor(1, controller);
    }
    previous = -1;
    while ((u32)updateCaptainHold(lbl_2_bss_F410.selections[1], previous, 1, 1) != 0) {
        previous = lbl_2_bss_F410.selections[1];
    }
    lbl_8034E9A0.unk4704 = 0;
    if (lbl_2_bss_F468.flags45[1] != 0) {
        lbl_2_bss_F468.flags45[1] = 0;
        sndFXStartEx(0x1B9, lbl_800EFBA4.alertVolume, 0x3F, 0);
    }
    lbl_8034E9A0.input[1].unk0 = lbl_8034E9A0.input[1].unk2 = lbl_8034E9A0.input[1].buttons = 0;
    sndFXStartEx(0x1B8, lbl_800EFBA4.confirmVolume, 0x3F, 0);
}
