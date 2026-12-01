#include "string.h"
#include "menus/gap_0.h"
#include "menus/gap_194BC.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "musyx/musyx.h"
#include "menus/gap_D08.h"
#include "menus/gap_94854.h"
extern s32 lbl_2_bss_1598;
extern GXColor lbl_2_data_2E3C;
#include "menus/gap_1B1BC.h"
#include "menus/rep_10C0.h"
#include "menus/rep_0B08.h"
#include "menus/rep_08E8.h"

extern void fn_80021204(void);
extern s32 fn_8003AE70(s32 index);

// .text:0x000194BC size:0x2C
void fn_2_194BC(Rep0568Obj* obj) {
    if (obj->context != 0) fn_800B9AA8(obj->context);
}

// .text:0x000194E8 size:0x38
void fn_2_194E8(void) {
    fn_80021204();
    lbl_800E8754.unk25 = lbl_80366158.unk1F;
}

// .text:0x00019520 size:0x34
// Copies the current sound settings into the menus preferences block.
void fn_2_19520(void) {
    u8 a = lbl_800EF808.unk398;
    u8 b = lbl_80366158.unk1F;
    u8 c = lbl_800EF808.soundMode;
    lbl_2_bss_1033C.enabled = a;
    lbl_2_bss_1033C.unk8 = b;
    lbl_2_bss_1033C.soundMode = c;
}

// .text:0x00019554 size:0x84
s32 fn_2_19554(void) {
    s8 changed = 0;
    if (lbl_800EF808.unk398 != fn_8003AE70(0) || lbl_800EF808.unk397 != fn_8003AE70(1) || lbl_80366158.unk1F != fn_8003AE70(2)) {
        changed = 1;
    }
    return changed;
}

// .text:0x000195D8 size:0x4
void fn_2_195D8(void) {
    return;
}

// .text:0x000195DC size:0x19C
void fn_2_195DC(void) {
    return;
}

// .text:0x00019778 size:0x34
// Copies the current sound settings into the menus preferences block (second copy).
void fn_2_19778(void) {
    u8 a = lbl_800EF808.unk398;
    u8 b = lbl_80366158.unk1F;
    u8 c = lbl_800EF808.soundMode;
    lbl_2_bss_1033C.enabled = a;
    lbl_2_bss_1033C.unk8 = b;
    lbl_2_bss_1033C.soundMode = c;
}

// .text:0x000197AC size:0x558
void fn_2_197AC(u8 pad) {
    return;
}

// .text:0x00019D04 size:0x228
void fn_2_19D04(void) {
    return;
}

/* Arrays cleared by the menu teardown within g_hugeAnimStruct. */
typedef struct MenuSceneResourceSlots {
    void* root;
    u8 _pad4[4];
    void* firstOwner;
    void* firstSlots[21];
    void* animationOwners[7];
    u8 _pad7C[0xAC - 0x7C];
    void* lights[4];
    void* secondSlots[21];
    void* secondOwner;
    u8 _pad114[0x2CAC - 0x114];
    void* animationBanks[16];
    u8 _pad2CEC[0x2DA0 - 0x2CEC];
    void* loadedSlots[180];
} MenuSceneResourceSlots;
#define MENU_SCENE_RESOURCES (*(MenuSceneResourceSlots*)&g_hugeAnimStruct)

// .text:0x00019F2C size:0x288
void fn_2_19F2C(void) {
    s32 i;
    MenuSceneResourceSlots* retained;
    MENU_SCENE_RESOURCES.root = NULL;
    g_hugeAnimStruct.ActorPointer = NULL;
    for (i = 0; i < 180; i++) MENU_SCENE_RESOURCES.loadedSlots[i] = NULL;
    MENU_SCENE_RESOURCES.firstOwner = NULL;
    for (i = 0; i < 21; i++) MENU_SCENE_RESOURCES.firstSlots[i] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[0] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[1] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[2] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[3] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[4] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[5] = NULL;
    MENU_SCENE_RESOURCES.animationOwners[6] = NULL;
    MENU_SCENE_RESOURCES.lights[0] = NULL;
    MENU_SCENE_RESOURCES.lights[1] = NULL;
    MENU_SCENE_RESOURCES.lights[2] = NULL;
    MENU_SCENE_RESOURCES.lights[3] = NULL;
    for (i = 0; i < 21; i++) MENU_SCENE_RESOURCES.secondSlots[i] = NULL;
    retained = (MenuSceneResourceSlots*)&g_hugeAnimStruct;
    retained->secondOwner = NULL;
    for (i = 0; i < 13; i++) memset(&g_hugeAnimStruct.fielderStructs[i], 0, sizeof(AnimationStruct));
    g_hugeAnimStruct.actLayoutPtr = NULL;
    g_hugeAnimStruct.animBankPtr = NULL;
    g_hugeAnimStruct.modelDataPtr = NULL;
    for (i = 0; i < 16; i++) retained->animationBanks[i] = NULL;
    g_hugeAnimStruct.starAnimRelated = NULL;
    g_hugeAnimStruct.entries_2D94 = NULL;
    g_hugeAnimStruct.field213_0x2d98 = 0;
    g_hugeAnimStruct.funcPtr = NULL;
    g_hugeAnimStruct.funcPtr2 = NULL;
}

// .text:0x0001A1B4 size:0xF8
void fn_2_1A1B4(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch (lbl_2_bss_1598) {
    case 0:
        fn_2_19F2C();
        scene->loadingState = 0;
        GXSetCopyClear(lbl_2_data_2E3C, 0xFFFFFF);
        lbl_2_bss_1598 = 1;
        break;
    case 1:
        sndVolume(0x7F, 10, 0xFF);
        lbl_2_bss_1598 = 4;
        break;
    case 2:
        lbl_2_bss_1598 = 4;
        break;
    case 4:
        changeScene(3, 6);
        if (g_d_GameSettings.GameModeSelected != 5) fn_2_11A0(5);
        else fn_2_11A0(0x10);
        break;
    }
}

// .text:0x0001A2AC size:0x174
/* Open the scene, wait for A, then close it after the resource transition. */
void fn_2_1A2AC(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        lbl_2_bss_1A824C->unk19783E = 0;
        changeScene(1, 6);
        scene->field15_0x28 = 1;
        break;
    case 1:
        if (lbl_8037169C._12 != 0) scene->field15_0x28 = 2;
        break;
    case 2:
        if (lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].pressed & PAD_BUTTON_A) {
            changeScene(3, 6);
            scene->field15_0x28 = 3;
        }
        break;
    case 3:
        if (lbl_8037169C._13 != 0) scene->field15_0x28 = 4;
        break;
    case 4:
        scene->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
        break;
    }
    if (lbl_2_bss_1A824C->unk19783F == 1) {
        lbl_803CC1B8->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
    }
}

// .text:0x0001A420 size:0xA8
BOOL fn_2_1A420(void) {
    s32 ready = 0;
    if (lbl_2_bss_1A823C->state == 3) {
        fn_2_4AB1C();
        if (lbl_2_bss_1A824C->unk197843 == 0) {
            if (lbl_2_bss_1A8248->unk441C == 5) {
                if (fn_2_46D00()) ready = 1;
            } else {
                if (lbl_2_bss_1A8248->unk4426 & 0x20) ready = 1;
            }
        }
    }
    return (u8)(ready != 0);
}
