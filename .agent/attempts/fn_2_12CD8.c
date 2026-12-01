/* Candidate only. Extend MenusSaveState at +0x4380 with six entries of this type:
typedef struct MenusChallengePreset {
    s8 characters[9];
    u8 _pad09[0x48 - 9];
} MenusChallengePreset;
STATIC_ASSERT(sizeof(MenusChallengePreset) == 0x48);
*/
#include "menus/rep_0438.h"
#include "menus/gap_1254.h"
#include "menus/gap_8782C.h"
#include "Dolphin/OS/OSError.h"

extern char lbl_2_rodata_488[];
extern char lbl_2_rodata_498[];
extern u8 lbl_800FE930[][6];
extern u8 lbl_80108EC4[];
extern void fn_2_15E80(u8 side);
extern s32 fn_2_15104(s32 current, s32 previous, u8 side, u8 force);
extern void fn_8004D460(s32 convert, s32 value);
extern void fn_8004D990(u8 mode, BOOL players, u8 group);
extern u32 fn_800628D4(s32 charID);
extern u8 lbl_2_bss_100B4;
#include "menus/gap_4B1AC.h"
#include "menus/gap_D08.h"
#include "menus/rep_0568.h"
#include "string.h"
#include "menus/gap_71EC4.h"
#include "UnknownHeaders.h"
extern u16 lbl_2_bss_AE0;

static inline void loadChallengeCaptainPreset(void) {
    s32 captain = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_2_bss_F410.selections[0]];
    s32 preset, i;
    for (i = 0; i < 6; i++) {
        if (lbl_80108EC4[i] == captain) {
            preset = i;
            break;
        }
    }
    if (i == 6) OSPanic(lbl_2_rodata_488, 0x459, lbl_2_rodata_498);
    for (i = 0; i < 9; i++) {
        lbl_803C6724.teams[0][i] = lbl_8034E9A0.challengePresets[preset].characters[i];
        lbl_803C6724.order[0][i] = i;
        starMissionCompletionTracker.lineup[i].order = i;
    }
    fn_800678CC(0);
}

void fn_2_12CD8(void) {
    if (lbl_803CBBCC->previousSelection == 5) {
        lbl_2_bss_F410.selections[0] = 0;
        lbl_2_bss_F410.selections[1] = 1;
    }
    lbl_8034E9A0.unk48AD = 0;
    if (g_d_GameSettings.GameModeSelected == 5) {
        g_d_GameSettings._10 = 0;
        lbl_2_bss_100B8.count = 1;
    } else {
        lbl_2_bss_100B8.count = 2;
    }
    lbl_803C66B0.unk0 = 1;
    lbl_8034E9A0.unk4755 = 0;
    lbl_8034E9A0.timeHigh = lbl_803C7898.high;
    lbl_8034E9A0.timeLow = lbl_803C7898.low;
    fn_2_18FBC();
    if (g_d_GameSettings.GameModeSelected == 5) loadChallengeCaptainPreset();
    if (g_d_GameSettings.GameModeSelected == 5) {
        fn_8004D990(lbl_8034E9A0.controllerIndices[0], 0, lbl_80361B20.challengeCaptainPage);
        fn_8004D460(0, lbl_2_bss_F410.selections[0]);
    }
    lbl_8034E9A0.unk4701 = 1;
}
