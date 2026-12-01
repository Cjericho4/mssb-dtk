/* Wait for the side's panels. Best difference: two scheduled instructions for the first required count. Include rep_0568.h for its actionFlags view. */
#include "menus/rep_0568.h"

void fn_2_80E0C(DrawingSceneStruct* scene, s32 side) {
    s32 ready, total;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[side]) >> 5) {
        ready = !!fn_80042DA8(scene, side, 20);
        total = 2;
        ready += !!fn_80042DA8(scene, side + 2, 20);
        if (side == 0 || lbl_2_bss_100B8.actionFlags[0] != 0 || g_d_GameSettings._10 != 0) {
            ready += !!fn_80042DA8(scene, side + 0x85, 10);
            ready += !!fn_80042DA8(scene, side + 0x87, 10);
            ready += !!fn_80042DA8(scene, side + 0x89, 5);
            total += 4;
            ready += !!fn_80042DA8(scene, side + 0x8B, 10);
        }
        if (ready == total) {
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}
