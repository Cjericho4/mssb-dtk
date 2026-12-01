/* Four scheduling differences. Insert in src/menus/gap_1254.c. */
extern void fn_800203E0(u8 request, s32 value);
extern u8 lbl_2_data_3CE0[8];

void fn_2_86EC(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && lbl_8037169C._12 == 0) {
        fn_800203E0(10, (s8)lbl_2_data_3CE0[starMissionCompletionTracker.opponentCaptain]);
    }
    fn_2_7DDC();
    fn_2_7504();
    lbl_2_bss_F468.unk56 = 0;
    lbl_803CBBCC->state = 2;
}
