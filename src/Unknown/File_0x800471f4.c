#include "Unknown/File_0x800471f4.h"
#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/stl.h"

extern struct {
    /* 0x0000 */ u8 _0000[0x18];
    /* 0x0018 */ u8 unk18[2][2];
    /* 0x001C */ u8 _001C[0xCF46 - 0x1C];
    /* 0xCF46 */ s8 teamManagement_cursorPos[2];
    /* 0xCF48 */ u8 _CF48[0xCF52 - 0xCF48];
    /* 0xCF52 */ E(u8, ROSTER_VIEW) rosterView[2];
} g_TeamManagement;

extern CharacterStats lbl_803C5144[2];
extern u8 lbl_802E4B00[0x14];
extern u8 lbl_802E4B14[0x14];
extern u8 lbl_803CBCCC[4];
extern u8 lbl_803CBCD0[8];
extern s8 lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM][4];

static inline void copyCharacterStats(CharacterStats* dst, CharacterStats* src) {
    memcpy(dst, src, 0x1E);
    dst->stats.CharID = src->stats.CharID;
    dst->stats.FieldingArm = src->stats.FieldingArm;
    dst->stats.BattingStance = src->stats.BattingStance;
    memcpy(&dst->stats.SlapContactSize, &src->stats.SlapContactSize, 2);
    memcpy(&dst->stats.SlapHitPower, &src->stats.SlapHitPower, 2);
    dst->stats.BuntingContactSize = src->stats.BuntingContactSize;
    dst->stats.HitTrajectoryPushPull = src->stats.HitTrajectoryPushPull;
    dst->stats.HitTrajectoryHighLow = src->stats.HitTrajectoryHighLow;
    dst->stats.Speed = src->stats.Speed;
    dst->stats.ThrowingArm = src->stats.ThrowingArm;
    dst->stats.CharacterClass = src->stats.CharacterClass;
    dst->stats.Weight = src->stats.Weight;
    dst->stats.Captain = src->stats.Captain;
    dst->stats.CaptainStarHitPitch = src->stats.CaptainStarHitPitch;
    memcpy(&dst->stats.NonCaptainStarSwing, &src->stats.NonCaptainStarSwing, 2);
    dst->stats.FieldingStats = src->stats.FieldingStats;
    memcpy(&dst->stats.BattingStatBar, &src->stats.BattingStatBar, 4);
    memcpy(&dst->chemistry, &src->chemistry, sizeof(ChemistryTable));
    dst->BytesAfterChemistry[0] = src->BytesAfterChemistry[0];
    dst->UnusedShorts[0] = src->UnusedShorts[0];
    dst->UnusedShorts[1] = src->UnusedShorts[1];
    dst->UnusedShorts[2] = src->UnusedShorts[2];
    dst->UnusedShorts[3] = src->UnusedShorts[3];
    dst->UnusedShorts[4] = src->UnusedShorts[4];
    dst->UnusedShorts[5] = src->UnusedShorts[5];
    dst->UnusedShorts[6] = src->UnusedShorts[6];
    dst->UnusedShorts[7] = src->UnusedShorts[7];
    dst->UnusedShorts[8] = src->UnusedShorts[8];
    dst->UnusedShorts[9] = src->UnusedShorts[9];
    dst->UnusedShorts[10] = src->UnusedShorts[10];
    dst->UnusedShorts[11] = src->UnusedShorts[11];
    dst->UnusedShorts[12] = src->UnusedShorts[12];
    dst->UnusedShorts[13] = src->UnusedShorts[13];
    dst->UnusedShorts[14] = src->UnusedShorts[14];
    dst->UnusedShorts[15] = src->UnusedShorts[15];
    dst->UnusedShorts[16] = src->UnusedShorts[16];
    dst->UnusedShorts[17] = src->UnusedShorts[17];
    dst->UnusedShorts[18] = src->UnusedShorts[18];
    dst->UnusedShorts[19] = src->UnusedShorts[19];
    dst->UnusedShorts[20] = src->UnusedShorts[20];
}

u8 fn_800471F4(u8 charSelected, u8 team) {
    s32 i;

    if (charSelected == 0) {
        for (i = 0; i < 9; i++) {
            if (i == g_TeamManagement.teamManagement_cursorPos[team] - 1) {
                lbl_803CBCCC[team] = i;
                copyCharacterStats(&lbl_803C5144[team], &inMemRoster[team][lbl_803CBCCC[team]]);
                lbl_803CBCD0[team * 4 + 2] = lineUpInfoStruct[team][lbl_803CBCCC[team]][2];
                memcpy(&lbl_802E4B14[team * 9], Static_Stats_Tables.highChemTeammates[team][lbl_803CBCCC[team]], 9);
                memcpy(&lbl_802E4B00[team * 9], Static_Stats_Tables.charIsStarred[team], 9);
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (i == g_TeamManagement.teamManagement_cursorPos[team] - 1) {
                if (g_TeamManagement.rosterView[team] == ROSTER_VIEW_BATTING_ORDER) {
                    u8 tmp;

                    copyCharacterStats(&inMemRoster[team][lbl_803CBCCC[team]], &inMemRoster[team][i]);
                    memcpy(Static_Stats_Tables.highChemTeammates[team][lbl_803CBCCC[team]], Static_Stats_Tables.highChemTeammates[team][i], 9);
                    lineUpInfoStruct[team][lbl_803CBCCC[team]][2] = lineUpInfoStruct[team][i][2];
                    copyCharacterStats(&inMemRoster[team][i], &lbl_803C5144[team]);
                    memcpy(Static_Stats_Tables.highChemTeammates[team][i], &lbl_802E4B14[team * 9], 9);
                    lineUpInfoStruct[team][i][2] = lbl_803CBCD0[team * 4 + 2];

                    tmp = lbl_802E4B14[team * 9 + i];
                    lbl_802E4B14[team * 9 + i] = lbl_802E4B14[team * 9 + lbl_803CBCCC[team]];
                    lbl_802E4B14[team * 9 + lbl_803CBCCC[team]] = tmp;

                    tmp = lbl_802E4B00[team * 9 + i];
                    lbl_802E4B00[team * 9 + i] = lbl_802E4B00[team * 9 + lbl_803CBCCC[team]];
                    lbl_802E4B00[team * 9 + lbl_803CBCCC[team]] = tmp;
                    memcpy(Static_Stats_Tables.charIsStarred[team], &lbl_802E4B00[team * 9], 9);

                    g_TeamManagement.unk18[team][0] = lbl_803CBCCC[team];
                    g_TeamManagement.unk18[team][1] = i;
                } else {
                    lineUpInfoStruct[team][lbl_803CBCCC[team]][2] = lineUpInfoStruct[team][i][2];
                    g_TeamManagement.unk18[team][0] = lbl_803CBCCC[team];
                    g_TeamManagement.unk18[team][1] = i;
                    lineUpInfoStruct[team][i][2] = lbl_803CBCD0[team * 4 + 2];
                }
            }
        }
    }
    return lbl_803CBCCC[team];
}
