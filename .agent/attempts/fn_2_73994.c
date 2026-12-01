/* Both captain star icons. Best: 33 differing instruction lines. */
void fn_2_73994(DrawingSceneStruct* scene, s32 side) {
    extern u8 lbl_2_data_2B3A4[];
    s32 current, previous;
    s32 previousStar, currentStar;
    if (g_d_GameSettings.GameModeSelected != 5) {
        current = lbl_800FE5D4[lbl_2_bss_F410.selections[side]];
        previous = lbl_800FE5D4[lbl_803C6724.captainTableIndex[side]];
    } else if (side != 0) {
        current = previous = (s8)starMissionCompletionTracker.opponentCaptainCharID;
    } else {
        current = previous = starMissionCompletionTracker.challengeCaptainID;
    }
    currentStar = lbl_8034E9A0.stats[current / 9][current % 9].captainStar;
    previousStar = lbl_8034E9A0.stats[previous / 9][previous % 9].captainStar;
    lbl_80371C30[(scene->unkIndex + side) + 0x82].obj->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    lbl_80371C30[(scene->unkIndex + side) + 0x7E].obj->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    fn_800363D8(scene, side + 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    fn_800363D8(scene, side + 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
}
