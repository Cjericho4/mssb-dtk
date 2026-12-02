void fn_3_219CC(void) {
    s32 i;
    s32 other = 0;
    s32 team = g_d_GameSettings.humanTeamNumber;

    for (i = 0; i < 9; i++) {
        if (g_GameLogic.Team_CaptainRosterLoc[team] ==
            (s8)g_hugeAnimStruct.AnimationStructPtrs[i]->_rest256[1]) {
            g_Fielders[i].unk218 = 0;
        } else {
            g_Fielders[i].unk218 = ++other;
        }
    }
}
