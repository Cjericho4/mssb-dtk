static inline void initializeMenuPreferences(void) {
    u8 enabled = lbl_800EF808.unk398;
    u8 rumble = lbl_80366158.unk1F;
    u8 mode = lbl_800EF808.soundMode;
    s8 enabledFlag = enabled;
    lbl_2_bss_1033C.selected = lbl_2_bss_1033C.cursor = 0;
    lbl_2_bss_1033C.flagB = 0;
    lbl_2_bss_1033C.enabled = enabled;
    lbl_2_bss_1033C.unk8 = rumble;
    lbl_2_bss_1033C.soundMode = mode;
    lbl_2_bss_1033C.appliedEnabled = enabledFlag != 0;
}

void fn_2_19D04(void) {
    s16 result;
    switch (lbl_2_bss_1033C.state) {
    case 0:
        if (lbl_8037169C._13 == 0) break;
        lbl_2_bss_1033C.state = 1;
    case 1:
        changeScene(1, 6);
        lbl_2_bss_F410.selectionWords[2] = 0;
        lbl_2_bss_F410.selectionWords[3] = 0;
        fn_2_96D20();
        fn_800625A4(0, 0x59);
        initializeMenuPreferences();
        lbl_2_bss_1033C.state = 2;
        break;
    case 2:
        if (!lbl_803C66B0.flags5D[0]) lbl_2_bss_1033C.state = 3;
        break;
    case 3: fn_2_197AC(lbl_8034E9A0.controllerIndices[0]); break;
    case 5:
        fn_80021204();
        lbl_800E8754.unk25 = lbl_80366158.unk1F;
        fn_8003BF54(0, 0, 0, 0, 1, 4, 1, 0, 4);
        lbl_803CC1B8->loadingState = 0;
        lbl_2_bss_1033C.state = 6;
        break;
    case 6:
        result = lbl_803CC1B8->loadingState;
        if (result == 0) break;
        switch (result) {
        case 1: case 11:
            fn_800625A4(0, 0x5a);
            lbl_2_bss_1033C.state = 4;
            break;
        default: lbl_2_bss_1033C.state = 5; break;
        }
        break;
    case 4:
        if (lbl_803C66B0.unk55 == 0) {
            lbl_2_bss_1033C.pending = 1;
            lbl_2_bss_1033C.state = 0;
            lbl_8034E978.unk26 = 1;
            fn_2_11A0(5);
        }
        break;
    }
}
