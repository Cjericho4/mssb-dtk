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

void fn_2_61A0(void) {
    s32 side, slot;
    if (!fn_80062578()) return;
    if (lbl_2_bss_F468.unk2E == 0) {
        if (!fn_80050F78(0)) {
            lbl_803C66B0.unk55 = lbl_803C66B0.unk56 = 1;
            return;
        }
    } else {
        if (!fn_80050F78(2)) {
            lbl_803C66B0.unk55 = lbl_803C66B0.unk56 = 1;
            return;
        }
    }
    if ((s8)lbl_2_bss_F468.unk36 > 0) {
        lbl_2_bss_F468.unk36--;
        return;
    }
    lbl_803C66B0.unk55 = lbl_803C66B0.unk56 = 0;
    if (lbl_2_bss_F468.unk2E == 0) {
        if (lbl_803297E0.mode != 0) {
            fn_2_19F2C();
            lbl_8034E9A0.unk48AD = 1;
            lbl_803C66B0.unk0 = 0;
            memset(lbl_803C66B0.resetData, 0, 6);
            lbl_8034E9A0.unk4755 = 3;
            fn_80062A74();
            fn_80021410();
            fn_80035CA4(15);
            fn_80035CA4(18);
            fn_80035CA4(9);
            fn_80035CA4(6);
            lbl_8034E9A0.unk48AF = 1;
            lbl_8034E9A0.unk48B1 = 1;
            lbl_8034E978.unk26 = 1;
            lbl_803297E0.mode = 0;
            fn_2_11A0(4);
        } else {
            lbl_2_bss_F468._pad28[0] = 0;
            lbl_2_bss_F468._pad28[1] = 0;
            lbl_2_bss_F468._pad28[2] = 0;
            lbl_2_bss_F468._pad28[3] = 0;
            lbl_2_bss_F468._pad28[4] = 0;
            fn_2_8940();
            fn_2_AEE8();
            lbl_803C66B0.unk0 = 0;
            memset(lbl_803C66B0.resetData, 0, 6);
            lbl_8034E9A0.unk48B1 = 1;
            fn_2_11A0(11);
            for (slot = 1; slot < 9; slot++) {
                fn_80021AC0(0, slot);
                fn_80021AC0(1, slot);
            }
        }
    } else {
        if (lbl_8034E978._padA[0x24 - 0xA] != 0) return;
        lbl_2_bss_F468.flags41[0] = lbl_2_bss_F468.flags41[1] = 0;
        lbl_2_bss_F468.flags37[0] = lbl_2_bss_F468.flags37[1] = 0;
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot < 9; slot++) lbl_803C6724.unk4A[side][slot] = 0;
        }
        fn_2_11A0(9);
        lbl_803CBBCC->previousState = 0;
    }
    fn_800AD038(lbl_8034E9A0.timeHigh);
    lbl_8034E9A0.unk4755 = 3;
    lbl_8034E9A0.unk472A = 0;
    lbl_8034E9A0.unk48AD = 1;
}
