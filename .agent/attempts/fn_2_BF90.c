/* Only 21 register/scheduling differences in the captain lookup. Both roster loops match. */
void fn_2_BF90(void) {
    s32 opponent;
    s32 i;
    s32 slot;
    s32 preset = -1;

    memset(lbl_8034E9A0.charTaken, 0, sizeof(lbl_8034E9A0.charTaken));
    opponent = (s8)starMissionCompletionTracker.opponentCaptainCharID;
    for (i = 0; i < 12; i++) {
        if (lbl_80108EC4[i] == opponent) {
            preset = lbl_8034E9A0.captainPresetIndex[1] = i;
        }
    }
    lbl_2_bss_F468.options[0] = lbl_2_bss_F468.options[1] = 0;
    for (slot = 0; slot < 9; slot++) {
        lbl_803C6724.teams[1][slot] = lbl_8034E9A0.savedRosters[preset].variants[lbl_2_bss_F468.options[1]].characterIDs[slot];
    }
    for (slot = 0; slot < 9; slot++) {
        prepareRosterSlot(slot, 1);
    }
}
