#include "game/gap_90754.h"
#include "game/gap_97144.h"
#include "menus/gap_3C03C.h"

static inline s32 getLoadStadiumID(void) {
    if (g_d_GameSettings.GameModeSelected == 6) {
        return 6;
    }
    return g_d_GameSettings.StadiumID;
}

// .text:0x00090754 size:0x10 mapped:0x806CF7E8
void fn_3_90754(Gap90754Struct* arg0, u8 arg1, u8 arg2) {
    arg0->field_0x11820 = arg1;
    arg0->field_0x11821 = arg2;
}

// .text:0x00090764 size:0x34 mapped:0x806CF7F8
s32 fn_3_90764(void) {
    fn_80021518(0x33, lbl_800EF808.unkBC);
    return 0;
}

// .text:0x00090798 size:0x84 mapped:0x806CF82C
s32 fn_3_90798(void) {
    s32 idx = getLoadStadiumID() + 0x27;
    fn_80021518(lbl_3_data_81D4[getLoadStadiumID()], (s32)lbl_800EF808.files[idx]);
    return 0;
}

// .text:0x0009081C size:0x44 mapped:0x806CF8B0
void fn_3_9081C(void) {
    fn_800214D0();
    fn_800214D0();
    fn_800ACFB0(lbl_800EF808.unk8);
    lbl_800EF808.unk8 = NULL;
}

// .text:0x00090860 size:0x88 mapped:0x806CF8F4
s32 fn_3_90860(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    if (lbl_3_common_bss_34C58._2C == 0) {
        fn_800216F8(1, fn_3_910AC);
        scene->loadingState = 0;
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        return 1;
    }
    return 0;
}

// .text:0x000908E8 size:0x40 mapped:0x806CF97C
void fn_3_908E8(void) {
    fn_800214D0();
    fn_800ACFB0(lbl_800EF808.unk98);
    lbl_800EF808.unk98 = 0;
}

// .text:0x00090928 size:0x88 mapped:0x806CF9BC
s32 fn_3_90928(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    if (lbl_3_common_bss_34C58._2C == 0) {
        fn_800216F8(0x25, fn_8006285C);
        scene->loadingState = 0;
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        return 1;
    }
    return 0;
}

// .text:0x000909B0 size:0x68 mapped:0x806CFA44
void fn_3_909B0(void) {
    s32 stadiumID;
    s32 idx;

    fn_800214D0();
    stadiumID = 6;
    if (g_d_GameSettings.StadiumID != 6) {
        stadiumID = g_d_GameSettings.StadiumID;
    }
    idx = stadiumID + 0x27;
    fn_800ACFB0(lbl_800EF808.files[idx]);
    lbl_800EF808.files[idx] = NULL;
}

// .text:0x00090A18 size:0x98 mapped:0x806CFAAC
s32 fn_3_90A18(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    if (lbl_3_common_bss_34C58._2C == 0) {
        fn_800216F8((u8)(g_d_GameSettings.StadiumID + 0x27), fn_3_90798);
        scene->loadingState = 0;
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        return 1;
    }
    return 0;
}

// .text:0x00090AB0 size:0x64 mapped:0x806CFB44
void fn_3_90AB0(s32 charID) {
    s32 slot;

    if (charID < 0) {
        return;
    }
    slot = fn_800698F8(charID) + 5;
    if (lbl_800EF808.files[slot] != NULL) {
        fn_800214D0();
        fn_800ACFB0(lbl_800EF808.files[slot]);
        lbl_800EF808.files[slot] = NULL;
    }
}

// .text:0x00090B14 size:0x100 mapped:0x806CFBA8
// Loads charID's file (or altCharID's on the retry pass) and returns 1 once loading finishes or there is nothing to load.
s32 fn_3_90B14(u8 charID, s32 altCharID) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 index;

    if (lbl_3_common_bss_34C58._2C == 0) {
        lbl_3_common_bss_34C58._2C = 1;
    }
    if (lbl_3_common_bss_34C58._2C == 1 || lbl_3_common_bss_34C58._2C == 3) {
        if (lbl_3_common_bss_34C58._2C == 1) {
            lbl_3_common_bss_34C58._2D = charID;
        } else {
            if (altCharID < 0) {
                return 1;
            }
            lbl_3_common_bss_34C58._2D = altCharID;
        }
        index = fn_800698F8(lbl_3_common_bss_34C58._2D);
        scene->loadingState = 0;
        fn_800216F8((u8)(index + 5), fn_3_90F48);
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        if (++lbl_3_common_bss_34C58._2C == 5) {
            return 1;
        }
    }
    return 0;
}

// .text:0x00090C14 size:0x9C mapped:0x806CFCA8
// Starts loading charID's file on the first call, then reports when the scene finishes loading.
s32 fn_3_90C14(s32 charID) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 index;

    if (lbl_3_common_bss_34C58._2C == 0) {
        lbl_3_common_bss_34C58._2D = charID;
        index = fn_800698F8(charID);
        scene->loadingState = 0;
        fn_800216F8((u8)(index + 5), fn_3_90F48);
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        lbl_3_common_bss_34C58._2C++;
        return 1;
    }
    return 0;
}

// .text:0x00090CB0 size:0x128 mapped:0x806CFD44
void fn_3_90CB0(void) {
    s32 slot, player, earlier;
    BOOL duplicate;
    s32 bank;

    if (!g_Minigame._19AB) {
        return;
    }
    for (slot = 3; slot >= 0; slot--) {
        for (player = 0; player < 4; player++) {
            if (g_Minigame.players.characterIndex[player] == slot) {
                duplicate = FALSE;
                for (earlier = 0; earlier < player; earlier++) {
                    if (lbl_800E8558[g_Minigame.players._18D0[player]].baseCharID ==
                        lbl_800E8558[g_Minigame.players._18D0[earlier]].baseCharID) {
                        duplicate = TRUE;
                        break;
                    }
                }
                if (!duplicate) {
                    break;
                }
            }
        }
        if (player < 4) {
            bank = fn_800698F8(inMemRoster[0][slot].stats.CharID) + 5;
            if (lbl_800EF808.files[bank] != NULL) {
                fn_800214D0();
                fn_800ACFB0(lbl_800EF808.files[bank]);
                lbl_800EF808.files[bank] = NULL;
            }
        }
    }
}

// .text:0x00090DD8 size:0x170 mapped:0x806CFE6C
s32 fn_3_90DD8(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 player = lbl_3_common_bss_34C58._2C >> 1;
    s32 base, i;
    if (lbl_3_common_bss_34C58._2C == 0 || lbl_3_common_bss_34C58._2C == 2 ||
        lbl_3_common_bss_34C58._2C == 4 || lbl_3_common_bss_34C58._2C == 6) {
        if (g_Minigame.players.characterIndex[player] < 0) {
            lbl_3_common_bss_34C58._2C += 2;
            return 0;
        }
        base = lbl_800E8558[g_Minigame.players._18D0[player]].baseCharID;
        if (player != 0) {
            for (i = 0; i < player; i++) {
                if (base == lbl_800E8558[g_Minigame.players._18D0[i]].baseCharID) {
                    lbl_3_common_bss_34C58._2C += 2;
                    if (lbl_3_common_bss_34C58._2C >= 8) {
                        g_Minigame._19AB = 1;
                        return 1;
                    }
                    return 0;
                }
            }
        }
        base = fn_800698F8(base);
        fn_800216F8((u8)(base + 5), fn_3_90F48);
        lbl_3_common_bss_34C58._2C++;
    } else if (scene->loadingState != 0) {
        if (++lbl_3_common_bss_34C58._2C >= 8) {
            g_Minigame._19AB = 1;
            return 1;
        }
    }
    return 0;
}

// .text:0x00090F48 size:0x11C mapped:0x806CFFDC
extern u8 lbl_3_data_8148[];

extern u8 lbl_3_data_8148[];

s32 fn_3_90F48(void) {
    s32 charID;
    s32 idx;
    s32 slot;

    if (g_d_GameSettings.GameModeSelected == 2) {
        charID = lbl_3_common_bss_34C58._2D;
    } else if (g_d_GameSettings.GameModeSelected == 7 || g_d_GameSettings.GameModeSelected == 6) {
        charID = g_Minigame.players._18D0[(u32)lbl_3_common_bss_34C58._2C >> 1];
    } else if (g_GameLogic.gameStatus == 0xE) {
        charID = lbl_3_common_bss_34C58._2D;
    } else {
        slot = lbl_800EF808.unk39A;
        charID = inMemRoster[slot / 9][slot % 9].stats.CharID;
    }
    idx = fn_800698F8(charID);
    slot = idx + 5;
    fn_80021518(lbl_3_data_8148[idx], (s32)lbl_800EF808.files[slot]);
    return 0;
}

// .text:0x00091064 size:0x48 mapped:0x806D00F8
s32 fn_3_91064(void) {
    fn_80021518(0x1C, lbl_800EF808.unk10);
    fn_80021518(0x36, lbl_800EF808.unk10);
    return 0;
}

// .text:0x000910AC size:0x48 mapped:0x806D0140
s32 fn_3_910AC(void) {
    fn_80021518(0x1C, (s32)lbl_800EF808.unk8);
    fn_80021518(0x1D, (s32)lbl_800EF808.unk8);
    return 0;
}

// .text:0x000910F4 size:0xB4 mapped:0x806D0188
void fn_3_910F4(s32 scene) {
    s32 i;
    s32 count;
    s32 state;

    count = g_Strikes.outs;
    if (g_d_GameSettings.GameModeSelected == 6) {
        count = g_Minigame._190D - g_Minigame._1910;
    }
    for (i = 0; i < 2; i++) {
        state = 3;
        if (((DrawingSceneStruct*)scene)->eventID != count) {
            if (count >= i + 1) {
                state = 2;
            }
            fn_8003649C(scene, i + 1, i + 1, 0x107, state);
        }
    }
    ((DrawingSceneStruct*)scene)->eventID = count;
}

// .text:0x000911A8 size:0x10C mapped:0x806D023C
void fn_3_911A8(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 count;
    s32 i;
    s32 state;

    if (lbl_3_common_bss_32724.someStatusInd != 0 || g_GameLogic.gameStatus != 2) {
        lbl_3_common_bss_32724._pad3a[0] = 0;
        fn_80034CEC((u32)scene);
        fn_800B0A14_removeQueue();
        return;
    }
    scene->unk18++;
    count = g_Strikes.outs;
    if (g_d_GameSettings.GameModeSelected == 6) {
        count = g_Minigame._190D - g_Minigame._1910;
    }
    for (i = 0; i < 2; i++) {
        state = 3;
        if (scene->eventID != count) {
            if (count >= i + 1) {
                state = 2;
            }
            fn_8003649C((s32)scene, i + 1, i + 1, 0x107, state);
        }
    }
    scene->eventID = count;
}

