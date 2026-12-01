static inline void setPreviewSoundMode(u8 mode) {
    if ((s32)mode == 1) lbl_800EF808.soundMode = 1;
    else if ((s8)mode == 0) lbl_800EF808.soundMode = 0;
    else lbl_800EF808.soundMode = 2;
}

void fn_2_195DC(void) {
    switch (lbl_2_bss_1033C.selected) {
    case 0:
        if (lbl_2_bss_1033C.enabled != 0 && lbl_800EF808.unk398 == 0) {
            initializeUnknown();
            fn_800B0A5C_insertQueue(fn_80062A94, 0x1000);
        } else if (lbl_2_bss_1033C.enabled == 0 && lbl_800EF808.unk398 != 0) {
            fn_80062A74();
        }
        lbl_800EF808.unk398 = lbl_2_bss_1033C.enabled;
        lbl_2_bss_1033C.appliedEnabled = lbl_2_bss_1033C.enabled;
        break;
    case 1:
        if ((s8)lbl_2_bss_1033C.soundMode != lbl_800EF808.soundMode) {
            fn_80062A74();
            setPreviewSoundMode(lbl_2_bss_1033C.soundMode);
            fn_80021228(lbl_800EF808.soundMode);
            fn_800B0A5C_insertQueue(fn_80062A94, 0x1000);
            lbl_800EF808.soundMode = lbl_2_bss_1033C.soundMode;
        }
        break;
    case 2:
        if ((s8)lbl_2_bss_1033C.unk8 != 0) {
            lbl_80366158.unk1F = 1;
            fn_800A97EC(0, 50, 1);
        } else lbl_80366158.unk1F = 0;
        break;
    }
    lbl_2_bss_1033C.flagB = 0;
}
