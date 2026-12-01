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

void fn_2_12B60(void) {
    s32 previous[2];
    s32 side;
    previous[0] = lbl_2_bss_F410.selections[0];
    previous[1] = lbl_2_bss_F410.selections[1];
    fn_2_15E80(0);
    if (g_d_GameSettings._10 == 1) fn_2_15E80(1);
    for (side = 0; side < 2; side++) {
        while (fn_2_15104(lbl_2_bss_F410.selections[side], previous[side], side, 1) == 0 &&
               lbl_2_bss_100B8.actionFlags[side] != 0) {
            previous[side] = lbl_2_bss_F410.selections[side];
        }
    }
}
