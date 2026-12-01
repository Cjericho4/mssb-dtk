extern Vec lbl_3_data_219AC;
extern f32 lbl_3_rodata_3640;
extern f32 lbl_3_data_47BC[];
extern VecXYZ lbl_3_data_21A54;
void fn_3_25844(s32 fielderIdx, s32 arg1);

void fn_3_135A64(void) {
    s32 player;
    if (g_Minigame.turnOverStatus != 0) return;
    if (g_Minigame._1D48 < lbl_3_rodata_3640) return;
    for (player = 0; player < 4; player++) {
        Fielder* fielder;
        s32 beam;
        s16 heading;
        if (g_Minigame.minigameFielderIndex[player] < 0 || player == (s8)g_Minigame._1D6D || g_Minigame.starDashStunType[player] != 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
        if (fielder->unk203 && fielder->unk204 > 3) {
            continue;
        }
        heading = ((s32 (*)(f32, f32))fn_3_9FB8C)(fielder->pos[0] - lbl_3_data_219AC.x, fielder->pos[2] - lbl_3_data_219AC.z);
        for (beam = 0; beam < 4; beam++) {
            if (fn_3_9FCF8(heading, g_Minigame.starDashAngles[beam]) <= 0x200) {
                f32 d = fn_3_9EFD0(&g_Minigame._1CE8 + beam * 2, &g_Minigame._1CF4 + beam * 2, (VecXYZ*)fielder->pos, NULL);
                if (d < lbl_3_data_21A54.z + lbl_3_data_47BC[fielder->unk1C9] && d >= 0.0f) {
                    fn_3_1360BC(player);
                    g_Minigame.starDashStunType[player] = 3;
                    (&g_Minigame._1D5A)[player] = 0;
                    fn_3_25844(g_Minigame.minigameFielderIndex[player], 2);
                    fn_3_6C854(g_Minigame.players.characterIndex[player], 2);
                    break;
                }
            }
        }
    }
}
