/* MenusSaveState.controllerFlags is a signed-byte array at 0x46FC covering the four existing controller fields. The DOL grid symbol is 0x744 bytes. */
void fn_2_EAE0(void) {
    s32 side;
    s32 sides = (g_d_GameSettings._10 == 1) + 1;

    for (side = 0; side < sides; side++) {
        if (lbl_803C5EA4.flags8[side] != 0) {
            if (lbl_8034E9A0.charTaken[lbl_800FDE84[lbl_2_bss_F410.gridPick[side]]] != 0) {
                do {
                    if (++lbl_2_bss_F410.gridPick[side] == NUM_CHOOSABLE_CHARACTERS) {
                        lbl_2_bss_F410.gridPick[side] = 0;
                    }
                } while (lbl_8034E9A0.charTaken[lbl_800FDE84[lbl_2_bss_F410.gridPick[side]]] != 0 ||
                         lbl_2_bss_F410.gridPick[0] == lbl_2_bss_F410.gridPick[1]);
            }
            for (;;) {
                u8 controller;
                if (lbl_8034E9A0.controllerFlags[lbl_8034E9A0.controllerIndices[side]] == 0) {
                    controller = lbl_8034E9A0.controllerIndices[side];
                } else {
                    controller = lbl_8034E9A0.controllerIndices[0] == 0;
                }
                fn_2_1D54(&lbl_2_bss_F410.gridPick[side], controller, NUM_CHOOSABLE_CHARACTERS);
            }
        }
    }
}
