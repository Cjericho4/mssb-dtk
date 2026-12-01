/* Register-allocation near match; see menus__menus__rep_04B0.md. */
static inline void assignCaptainCursor(s32 side, s32 controller) {
    switch (controller) {
    case 0: fn_8004E504(0, lbl_2_bss_F410.selections[side], -1, -1, -1); break;
    case 1: fn_8004E504(0, -1, lbl_2_bss_F410.selections[side], -1, -1); break;
    case 2: fn_8004E504(0, -1, -1, lbl_2_bss_F410.selections[side], -1); break;
    case 3: fn_8004E504(0, -1, -1, -1, lbl_2_bss_F410.selections[side]); break;
    }
}

static inline s32 selectedExhibitionCaptain(u8 side) {
    return lbl_800FE5D4[lbl_2_bss_F410.selections[side]];
}

static inline s32 captainsShareSelection(u8 pad) {
    s32* selections = lbl_2_bss_F410.selections;
    return selections[pad] == selections[pad ^ 1];
}

void fn_2_15E80(u8 pad) {
    MenusPlayerInput input;
    s32 cursorWord = lbl_8034E9A0.controllerIndices[pad] + 4;
    s32 side = lbl_803C66B0.padSide[pad];
    s32 original;
    s32 previous;

    if (lbl_2_bss_100B8.active[5] == 0 || lbl_2_bss_100B8.active[6] != 0 ||
        lbl_803C66B0.disabled[pad] != 0 || lbl_803297E0.captainPickerOpen[side] != 0) {
        input.unk0 = input.unk2 = input.buttons = 0;
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && lbl_803CBBC4.unk3 == 1) {
        input.unk0 = input.unk2 = input.buttons = 0;
    } else if (lbl_2_bss_100B8.actionFlags[side] != 0) {
        input.unk0 = lbl_8034E9A0.input[pad].unk0 & PAD_BUTTON_B;
        input.unk2 = lbl_8034E9A0.input[pad].unk2 & PAD_BUTTON_B;
        input.buttons = lbl_8034E9A0.input[pad].buttons & PAD_BUTTON_B;
        goto dispatch;
    } else if (lbl_2_bss_F468.flags45[side] != 0) {
        if (lbl_8034E9A0.input[pad].unk2 & PAD_BUTTON_RIGHT) {
            if (lbl_2_bss_F468.unk47[side] == 0) {
                lbl_2_bss_F468.unk47[side] = 1;
                lbl_2_bss_F468.unk49[side] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4.menuVolume, 0x3F, 0);
            }
            input.unk0 = 0;
            input.unk2 = 0;
            input.buttons = 0;
        } else if (lbl_8034E9A0.input[pad].unk2 & PAD_BUTTON_LEFT) {
            if (lbl_2_bss_F468.unk47[side] == 1) {
                lbl_2_bss_F468.unk47[side] = 0;
                lbl_2_bss_F468.unk49[side] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4.menuVolume, 0x3F, 0);
            }
            input.unk0 = 0;
            input.unk2 = 0;
            input.buttons = 0;
        } else {
            if (lbl_8034E9A0.input[pad].unk2 != 0 &&
                   !(lbl_8034E9A0.input[pad].unk2 & PAD_BUTTON_UP) &&
                   !(lbl_8034E9A0.input[pad].unk2 & PAD_BUTTON_DOWN)) {
                lbl_2_bss_F468.flags45[side] = 0;
                sndFXStartEx(0x1B9, lbl_800EFBA4.alertVolume, 0x3F, 0);
            }
            input.unk0 = 0;
            input.unk2 = 0;
            input.buttons = 0;
        }
    } else {
        input.unk0 = lbl_8034E9A0.input[pad].unk0;
        input.unk2 = lbl_8034E9A0.input[pad].unk2;
        input.buttons = lbl_8034E9A0.input[pad].buttons;
    }

    lbl_2_bss_100B8.unk4A = 0;
    lbl_2_bss_100B8.unk4B = 0;
    if (lbl_2_bss_100B8.unk4A != 0) {
        if (lbl_2_bss_100B8.unk4B != 0) lbl_2_bss_100B8.unk4A = 0;
        else fn_2_14574(&input);
        return;
    }
    if (lbl_2_bss_100B8.unk4B != 0) {
        fn_2_14220(&input);
        return;
    }
    if (lbl_803CBBCC->previousSelection == 10 && lbl_8034E9A0.players[pad] != -1 && g_d_GameSettings._10 == 0) {
        fn_8004E5B4(0, selectedExhibitionCaptain(0), 1);
        for (original = 0; original < 2; original++) assignCaptainCursor(original, lbl_8034E9A0.controllerIndices[original]);
    }
    if (lbl_2_bss_100B8.actionFlags[side] != 0 && input.unk0 == 0 && input.unk2 == 0 && input.unk2 == 0) goto dispatch;
    lbl_803C6724.captainTableIndex[pad] = lbl_2_bss_F410.selections[side];
    original = lbl_2_bss_F410.selectionWords[cursorWord];
    do {
        previous = lbl_2_bss_F410.selectionWords[cursorWord];
        fn_2_14CA0(side, &input);
    } while (lbl_8034E9A0.charTaken[lbl_800FE5D4[lbl_2_bss_F410.selectionWords[cursorWord]]] != 0 &&
             original != lbl_2_bss_F410.selectionWords[cursorWord] &&
             previous != lbl_2_bss_F410.selectionWords[cursorWord]);
    if (captainsShareSelection(pad) && lbl_803C5EA4.unk5 != 0) {
        lbl_2_bss_F410.selectionWords[cursorWord]++;
        if (lbl_2_bss_F410.selectionWords[cursorWord] >= 12) lbl_2_bss_F410.selectionWords[cursorWord] = 0;
        return;
    }
    if (!(input.buttons & 0xF) || (input.buttons & PAD_TRIGGER_R)) {
dispatch:
        fn_2_15AFC(pad, input.unk0, input.unk2, input.buttons);
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (input.buttons & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
            fn_2_12238();
            fn_800625A4(0, 3);
            lbl_803CBBC4.unk0 = 3;
        }
    } else if (!(input.unk2 & PAD_BUTTON_START) && (input.buttons & 0xF)) {
        fn_800625A4(side, 3);
    }
}
