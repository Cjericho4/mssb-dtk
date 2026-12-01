/* Scheduling near miss in the minigame setup prologue. */
void fn_2_4C9C4(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    settings->GameModeSelected = GAME_TYPE_MINIGAMES;
    settings->exhibitionMatchInd = 0;
    settings->_33 = lbl_2_data_2E64[lbl_2_bss_1A8248->unk4420];
    settings->_35 = 0;
    settings->_36 = lbl_2_bss_1A8248->challengeCaptainID;
    settings->challengeDifficulty = lbl_2_bss_1A8248->unk4415;
    settings->bJMatchRelated = lbl_2_bss_1A8248->unk4418;
    settings->_3A = lbl_2_bss_1A824C->facingReaction;
    restoreChallengePurchases();
}
