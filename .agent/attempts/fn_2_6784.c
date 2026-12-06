/* lbl_80109038 split off lbl_8010902C (integrator, 2026-12-05). */
extern u8 lbl_80109038[12];

void fn_2_6784(void) {
    s32 slot;
    s32 i;
    s32 character;
    u8 taken;

    for (slot = 0; slot < 9; slot++) {
        if (slot == 0) {
            lbl_8034E9A0.players[1] = CHAR_ID_MARIO;
            lbl_803C6724.teams[1][0] = CHAR_ID_MARIO;
            lbl_803C6724.unk4A[1][0] = 1;
            lbl_8034E9A0.charTaken[lbl_803C6724.teams[1][0]] = 1;
        } else {
            do {
                taken = 0;
                character = lbl_80109038[(s16)randRange(0, 9)];
                for (i = 0; i < slot; i++) {
                    if (lbl_803C6724.teams[1][i] == character) taken = 1;
                }
            } while (taken != 0);
            lbl_803C6724.teams[1][slot] = character;
            lbl_803C6724.unk4A[1][slot] = 1;
            lbl_8034E9A0.charTaken[character] = 1;
        }
        lbl_80354720[1][slot].unk1 = lbl_80354720[1][slot].unk2 = lbl_80354720[1][slot].unk0 = slot;
    }
}
