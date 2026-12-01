/* Exact assembly with fn_2_460EC(s32 team). The owning unit still declares fn_2_460EC(void). */
void fn_2_51A1C(void) {
    MenusRosterTransition* state = &lbl_2_bss_33FBCC;
    switch ((s32)state->dialogState) {
    case 0:
        if (state->dialogPage == 0) fn_8004A34C(&lbl_2_bss_33FB4C, 0, 0x2E, 0, 0);
        else fn_8004A34C(&lbl_2_bss_33FB4C, 0, 0x2F, 0, 0);
        state->dialogState = 1;
        break;
    case 1:
        state->dialogState = 2;
        break;
    case 2:
        switch (fn_8004CA6C(lbl_8034E9A0.input[0].unk2)) {
        case 0: break;
        case 1: fn_8004CC2C(); break;
        case 3:
            if (++lbl_2_bss_33FBCC.dialogPage == 2) {
                fn_2_460EC(lbl_8034E9A0.unk4754);
                fn_8003BF54(0, 0, 0, 0, 1, 5, 3, lbl_8034E9A0.unk4754, 3);
                lbl_803C50E8.rosterAction = 4;
                lbl_803CC1B8->loadingState = 0;
                lbl_2_bss_33FBCC.dialogPage = 0;
                state->dialogState = 3;
            } else state->dialogState = 0;
            break;
        case 2: fn_8004CC2C(); break;
        case 4:
            lbl_2_bss_33FBCC.command = 0x52;
            lbl_2_bss_33FBCC.pending = 1;
            lbl_2_bss_33FBCC.unkF = -1;
            state->dialogState = 0;
            lbl_2_bss_33FBCC.dialogPage = 0;
            lbl_2_bss_9E08 = 5;
            break;
        }
        break;
    case 3:
        if (lbl_803CC1B8->loadingState) {
            state->unk17 = 0x50;
            state->command = 0x52;
            state->pending = 1;
            state->unkF = -1;
            state->dialogState = 0;
            state->dialogPage = 0;
            lbl_2_bss_9E08 = 5;
        }
        break;
    }
}
