void fn_2_A288(void) {
    u8 unavailable = 0;
    s32 i;
    s32 slot;
    s32 preset;

    for (i = 0; i < 12; i++) {
        if (lbl_80108EC4[i] == lbl_8034E9A0.players[0]) {
            preset = lbl_8034E9A0.captainPresetIndex[0] = i;
        } else if (lbl_80108EC4[i] == lbl_8034E9A0.players[1]) {
            lbl_8034E9A0.captainPresetIndex[1] = i;
        }
    }
    for (i = 1; i < 3; i++) {
        for (slot = 1; slot < 9; slot++) {
            if (lbl_8034E9A0.savedRosters[preset].variants[i].characterIDs[slot] == lbl_8034E9A0.players[1] &&
                (s32)lbl_8034E9A0.savedRosters[preset].variants[i].characterIDs[slot] != 0xFF) {
                lbl_2_bss_3E0[i - 1] = -1;
            }
        }
        if (lbl_2_bss_3E0[i - 1] != -1) {
            lbl_2_bss_3E0[i - 1] = 1;
        } else {
            lbl_2_bss_3E0[i - 1] = 0;
        }
    }
    for (i = 1; i < 3; i++) {
        if (lbl_2_bss_3E0[i] == 0) unavailable++;
    }
    if (unavailable == 2) lbl_2_bss_3E0[0] = -1;
}
