/* Register-allocation near match; see menus__menus__rep_04B0.md. */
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
    return (u32)__cntlzw(lbl_2_bss_100B8.holdTimers[index]) >> 5;
}

static inline void assignCaptainCursor(s32 side, s32 controller) {
    switch (controller) {
    case 0: fn_8004E504(0, lbl_2_bss_F410.selections[side], -1, -1, -1); break;
    case 1: fn_8004E504(0, -1, lbl_2_bss_F410.selections[side], -1, -1); break;
    case 2: fn_8004E504(0, -1, -1, lbl_2_bss_F410.selections[side], -1); break;
    case 3: fn_8004E504(0, -1, -1, -1, lbl_2_bss_F410.selections[side]); break;
    }
}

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

static inline s32 selectedExhibitionCaptain(u8 side) {
    return lbl_800FE5D4[lbl_2_bss_F410.selections[side]];
}

void fn_2_1560C(u8 side) {
    s32 controller;
    s32 sideIndex;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (lbl_2_bss_100B8.holdTimers[0] != 0 || lbl_2_bss_100B8.flags[2] != 0) return;
        lbl_8034E9A0.players[0] = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_2_bss_F410.selections[0]];
        lbl_2_bss_100B8.actionFlags[0] = 1;
        lbl_2_bss_100B8.pendingActions[0] = 1;
        fn_8004D4F0(lbl_8034E9A0.controllerIndices[0], lbl_8034E9A0.players[0], 1);
        animateCaptainPreview(0, 0);
        lbl_803CBBCC->state = 4;
    } else {
        sideIndex = side;
        if (lbl_2_bss_100B8.holdTimers[sideIndex] != 0 || lbl_2_bss_100B8.flags[2 + side] != 0) return;
        if (g_d_GameSettings._10 == 0 && g_hugeAnimStruct.AnimationStructPtrs[side]->unk_25D == 0 && side != 0) return;
        animateCaptainPreview(side, 0);
        if (lbl_2_bss_100B8.actionFlags[sideIndex] != 0) return;
        lbl_8034E9A0.players[sideIndex] = selectedExhibitionCaptain(side);
        if (g_d_GameSettings._10 == 0 && side != 0) {
            if (lbl_8034E9A0.controllerIndices[0] == 0) fn_8004E5B4(1, lbl_8034E9A0.players[sideIndex], 1);
            else fn_8004E5B4(0, lbl_8034E9A0.players[sideIndex], 1);
        } else {
            fn_8004E5B4(lbl_8034E9A0.controllerIndices[side], lbl_8034E9A0.players[sideIndex], 1);
        }
        lbl_2_bss_100B8.actionFlags[sideIndex] = 1;
        lbl_2_bss_100B8.pendingActions[sideIndex] = 1;
        lbl_8034E9A0.charTaken[selectedExhibitionCaptain(side)] = 1;
        if (side == 0 && g_d_GameSettings._10 == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            fn_800625A4(1, 6);
            controller = lbl_8034E9A0.controllerIndices[0] == 0;
            lbl_803C66B0.padSide[side] = 1;
            lbl_803C6028.unk74[controller] = 1;
            if (lbl_2_bss_F410.selections[0] == 0) lbl_2_bss_F410.selections[1] = 1;
            else lbl_2_bss_F410.selections[1] = 0;
            assignCaptainCursor(1, controller);
            lbl_803C6724.captainTableIndex[1] = lbl_2_bss_F410.selections[1];
            updateCaptainHold(lbl_2_bss_F410.selections[1], -1, 1, 1);
        }
    }
}
