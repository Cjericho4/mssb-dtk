/* Draft. MenusRosterState.recruited begins at 0xF8 (54 bytes). The target directly relocates this subobject. */
void fn_2_4C3EC(void) {
    s32 active[6];
    s32 i, j;
    u8* recruited = lbl_80361B20.recruited;
    active[0] = active[1] = active[2] = active[3] = active[4] = active[5] = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) recruited[i] = 0;
    for (i = 0; i < 6; i++) {
        if (active[i]) {
            for (j = 0; j < 9; j++) {
                recruited[lbl_8034E9A0.savedRosters[i].variants[0].characterIDs[j]] = 1;
            }
        }
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        Gap3C03CObj* row = &lbl_2_bss_1A8248->gap3C03CObjects[i];
        if (row->unk5 <= 3 && (s32)(u8)row->unk31 == 1) recruited[i] = 1;
    }
}
