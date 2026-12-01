/* The second input flag at +0x58 is enabled after accepting a stadium. */
/* This REL caller sign-extends the value before passing it to the DOL. */
extern void fn_800203E0(u8 request, s32 value);
extern BOOL fn_80062578(void);
extern BOOL fn_80050F78(s32 mode);
extern void fn_80062A74(void);
extern BOOL fn_80021410(void);
extern void fn_80035CA4(s32 resource);
extern void fn_80021AC0(s32 side, s32 slot);
extern u8 lbl_2_data_3CE0[8];
extern u8 lbl_2_data_130C[];
void fn_2_11340(u8 pad) {
    u8 allowed = 0;
    s32 next;
    s32 previous;
    s32 i;
    u16 directions;
    u16 pressed;
    if (lbl_803CBCD8.unk0 != 0) {
        previous = lbl_2_bss_F410.option;
        do {
            if (lbl_80361B20.unkF5 != 0) next = fn_2_14F8(0, 5);
            else next = fn_2_14F8(0, 4);
        } while (previous == next);
        lbl_2_bss_F410.option = next;
        lbl_803CBCD8.unk1--;
        fn_800625A4(0, 0x28);
        return;
    }
    if (lbl_803C66B0.unk55 != 0) return;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        s8 port = lbl_8034E9A0.controllerIndices[pad];
        for (i = 0; i < 2; i++) if (g_d_GameSettings.PlayerPorts[i] == port) allowed = 1;
        lbl_8034E9A0.controllerIndices[pad] = port;
        if (!allowed) return;
    } else if (pad != 0) return;
    directions = lbl_8034E9A0.input[pad].buttons;
    pressed = lbl_8034E9A0.input[pad].unk2;
    if (directions & PAD_BUTTON_LEFT) {
        if (lbl_803C66B0.flags5D[0] != 0x24) {
            next = lbl_2_bss_F410.option - 1;
            if (next < 0) next = 5;
            lbl_2_bss_F410.option = next;
            fn_800625A4(0, 0x28);
            fn_2_1C34(PAD_BUTTON_LEFT);
        }
    } else if (directions & PAD_BUTTON_RIGHT) {
        if (lbl_803C66B0.flags5D[0] != 0x24) {
            next = lbl_2_bss_F410.option + 1;
            if (next == 6) next = 0;
            lbl_2_bss_F410.option = next;
            fn_800625A4(0, 0x28);
            fn_2_1C34(PAD_BUTTON_RIGHT);
        }
    } else if (pressed & PAD_TRIGGER_R) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            lbl_803CBCD8.unk0 = 1;
            lbl_803CBCD8.unk1 = 6;
        }
    } else if (pressed & PAD_BUTTON_A) {
        if (lbl_2_bss_F410.option < 6) {
            if (lbl_80361B20.unkF5 == 0 && lbl_2_data_130C[lbl_2_bss_F410.option] == 1) {
                sndFXStartEx(0x1BA, lbl_800EFBA4.unk3, 0x3F, 0);
            } else if (lbl_803C66B0.flags5D[0] == 0) {
                g_d_GameSettings.StadiumID = lbl_2_data_130C[lbl_2_bss_F410.option];
                lbl_2_bss_F468._pad57[1] = 1;
                fn_2_328();
                fn_2_1C34(PAD_BUTTON_A);
                fn_800625A4(0, 0x25);
                lbl_803CBBCC->state = 4;
            }
        }
    } else if (pressed & PAD_BUTTON_B) {
        if (lbl_803CBCD8.unk0 == 0 && lbl_803C66B0.flags5D[0] == 0) {
            fn_2_2DC();
            fn_2_1C34(PAD_BUTTON_B);
            lbl_803CBBCC->previousSelection = 12;
            fn_800625A4(0, 0x24);
            lbl_803CBBCC->state = 3;
        }
    }
}
