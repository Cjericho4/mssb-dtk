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

void fn_2_110B0(void) {
    switch (lbl_803CBBCC->state) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE || lbl_803CBBCC->previousSelection != 9) {
            lbl_803CBBCC->state = 5;
        } else {
            lbl_803297E0.unkCFA1 = 0;
            lbl_803CBBCC->state = 1;
        }
        break;
    case 1:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && lbl_8037169C._12 == 0) {
            fn_800203E0(10, (s8)lbl_2_data_3CE0[starMissionCompletionTracker.opponentCaptain]);
        }
        fn_2_7DDC();
        fn_2_7504();
        lbl_2_bss_F468.unk56 = 0;
        lbl_803CBBCC->state = 2;
        break;
    case 2:
        if ((g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE ? lbl_8037169C._12 : 1) != 0) fn_2_6608();
        break;
    case 3:
        if ((s8)lbl_2_bss_F468.unk36 < 0 && lbl_803C66B0.flags5D[0] == 0 && lbl_803C66B0.flags5D[1] == 0) {
            fn_2_72630();
            lbl_2_bss_F468.confirmationState = 0;
            lbl_803CBBCC->state = 4;
        } else lbl_2_bss_F468.unk36--;
        break;
    case 4: fn_2_6484(); break;
    case 5: fn_2_6D3C(); break;
    case 6: fn_2_323C(); break;
    case 7:
        if ((s8)lbl_2_bss_F468.unk36 < 0) {
            fn_800625A4(0, 0x13);
            fn_800625A4(1, 0x13);
            lbl_2_bss_F468.unk4F = 0;
            lbl_2_bss_F468.unk2E = 0;
            lbl_2_bss_100B4 = 1;
            lbl_803CBBCC->state = 8;
        } else lbl_2_bss_F468.unk36--;
        break;
    case 8: fn_2_61A0(); break;
    }
}
