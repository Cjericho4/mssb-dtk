#include "main/ui/File_0x800203e0.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80035838.h"
#include "main/ui/File_0x8003649c.h"
#include "main/system/memory_stack.h"
#include "main/graphics/texture_header.h"
#include "main/file/dvdsys.h"
#include "game/match_setup/match_loading.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/dvd_cancel.h"

// 0x80020278-0x80021188: one translation unit by its .sdata and .data order
// (docs/splits.md, 2026-11-21): the former File_0x800203e0.c and
// File_0x800204cc.c plus loadSceneTransitionTexture, loadStadiumUIFile, fn_8002059C, fn_80020624,
// fn_800206FC and initSceneTransition, which have no C yet.

extern SceneChangeState lbl_8037169C;
extern int rand(void);
extern void fn_8001FE00(DrawingSceneStruct* item);

MatchFileDescriptor CommonUIFiles_main[62] = {
    { 0x0000040B, 0x4013764C, 0x1A635000, 0x0007DB48 },
    { 0x0000040B, 0x4003E3DC, 0x1A6B3000, 0x00021420 },
    { 0x0000040B, 0x4002EC10, 0x1A6D4800, 0x00013108 },
    { 0x0000040B, 0x400E72C0, 0x1A6E8000, 0x00060768 },
    { 0x0000040B, 0x40049404, 0x1A748800, 0x00020E34 },
    { 0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8 },
    { 0x0000040B, 0x4010FD70, 0x1A769800, 0x0005E284 },
    { 0x0000040B, 0x400DB738, 0x1A7C8000, 0x00049AB4 },
    { 0x0000040B, 0x400E9864, 0x1A812000, 0x00059DC0 },
    { 0x0000040B, 0x400B7718, 0x1A86C000, 0x00050288 },
    { 0x0000040B, 0x400D87FC, 0x1A8BC800, 0x00047BC4 },
    { 0x0000040B, 0x400D643C, 0x1A904800, 0x0004E3AC },
    { 0x0000040B, 0x400D5C7C, 0x1A953000, 0x00048D9C },
    { 0x0000040B, 0x400B767C, 0x1A99C000, 0x00047518 },
    { 0x0000040B, 0x400441F8, 0x1A9E3800, 0x0001AA84 },
    { 0x0000040B, 0x40106568, 0x1A9FE800, 0x00068C10 },
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
    { 0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758 },
    { 0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818 },
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
    { 0x0000040B, 0x4006C850, 0x06C96000, 0x0002C884 },
    { 0x0000040B, 0x4005B178, 0x06CC3000, 0x0003555C },
    { 0x0000040B, 0x401EB174, 0x18D43800, 0x000FB220 },
    { 0x0000040B, 0x4001ED60, 0x1AA67800, 0x0000CFF0 },
    { 0x0000040B, 0x4000BF30, 0x1AA74800, 0x000026E0 },
    { 0x0000040B, 0x40003498, 0x1AA77000, 0x00000E28 },
    { 0x0000040B, 0x4000BDE0, 0x1AA78000, 0x000024F4 },
    { 0x0000040B, 0x40006088, 0x1AA7A800, 0x00001290 },
    { 0x0000040B, 0x400049F0, 0x1AA7C000, 0x000018F4 },
    { 0x0000040B, 0x40005ECC, 0x1AA7E000, 0x00001D38 },
    { 0x0000040B, 0x40002670, 0x1AA80000, 0x00000BE8 },
    { 0x00000000, 0x00028240, 0x1AA81000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAA9800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAD2000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAFA800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB23000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB4B800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB74000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB9C800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ABC5000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ABED800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC16000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC3E800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC67000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC8F800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ACB8000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ACE0800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AD09000, 0x00028240 },
};

UIRecordDescriptor lbl_800EF3B0[6] = {
    { 0, 0x14, { 0 }, 0x00000000, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x15, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x10, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0xD, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 1, 0xE, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor lbl_800EF470[2] = {
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 13, { 0 }, 1, 0 },
    { UI_DESC_END },
};

u32 lbl_800EF4B0[6] = {0, 1, 2, 3, 4, 5};

u16 lbl_803CB7C8[2] = {0x15, 0x09};
__declspec(section ".sdata") u8 lbl_803CB7CC[12] = {0, 1, 2, 3, 4, 5, 6};

#define ITEM_U16(item, off) (*(u16*)((u8*)(item) + (off)))
#define ITEM_FRAME(item) ITEM_U16(item, 0x18)
#define ITEM_TEXT(item) ITEM_U16(item, 0x1C)
#define REC(item, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(item))->firstHandle + (n)].object)

void fn_80020624(void);

void fn_80020624(void);

BOOL loadSceneTransitionTexture(s32 file) {
    MatchFileDescriptor* desc;

    if (lbl_8037169C.textureStage == 0) {
        desc = &CommonUIFiles_main[file + 0x2D];
        lbl_8037169C.texture = allocateAlignedMemoryBlock(0x20, desc->_4 & 0x0FFFFFFF);
        ARAMTransfer(desc, (s32)lbl_8037169C.texture, 1, 0);
        lbl_8037169C.textureFile = file;
        lbl_8037169C.textureAlpha = 0;
        lbl_8037169C.textureStage++;
    } else if (lbl_8037169C.textureStage == 1) {
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            return FALSE;
        }
        convertTextureHeader(lbl_8037169C.texture);
        lbl_8037169C.textureEnd = (u8*)lbl_8037169C.texture + *(u16*)((u8*)lbl_8037169C.texture + 0x20) * 0x20 + 4;
        lbl_8037169C.textureStage = 2;
        return TRUE;
    }
    return FALSE;
}

BOOL loadStadiumUIFile(void) {
    return diskReadRelated(&CommonUIFiles_main[lbl_803CB7CC[g_d_GameSettings.StadiumID] + 0x26], 0xD) != 0;
}

void challenge_setTransitionScreenCharacterPortrait(E(u8, SCENE_TRANSITION) scene, s8 charID) {
    if (charID >= 0) {
        lbl_8037169C.transitionPortraitCharID = charID;
    }
    if (scene == SCENE_TRANSITION_OVERLAY_PLAY) {
        lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_PLAY;
        lbl_8037169C.sceneArg = 1;
        insertSceneTask(fn_80020624, 2);
        return;
    }
    if (scene == SCENE_TRANSITION_FADE_IN || scene == SCENE_TRANSITION_RANDOM_IN || scene == SCENE_TRANSITION_LOADING_IN) {
        u8 current = lbl_8037169C.currentScene;

        if (current >= SCENE_TRANSITION_RANDOM_OUT && current <= SCENE_TRANSITION_RANDOM_IN) {
            scene = SCENE_TRANSITION_RANDOM_IN;
        } else if (current >= SCENE_TRANSITION_PORTRAIT_IN && current <= SCENE_TRANSITION_PORTRAIT_OUT) {
            scene = SCENE_TRANSITION_PORTRAIT_IN;
        } else if (current >= SCENE_TRANSITION_LOADING_IN && current <= SCENE_TRANSITION_LOADING_OUT) {
            scene = SCENE_TRANSITION_LOADING_IN;
        } else {
            scene = SCENE_TRANSITION_FADE_IN;
        }
    }
    lbl_8037169C.nextScene = scene;
    lbl_8037169C.sceneArg = 1;
}

void fn_80020624(void);

void changeScene(E(u8, SCENE_TRANSITION) scene, u16 arg1) {
    if (scene == SCENE_TRANSITION_OVERLAY_PLAY) {
        lbl_8037169C.sceneArg = arg1;
        lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_PLAY;
        insertSceneTask(fn_80020624, 2);
        return;
    }
    if (scene == SCENE_TRANSITION_FADE_IN || scene == SCENE_TRANSITION_RANDOM_IN || scene == SCENE_TRANSITION_LOADING_IN) {
        u8 current = lbl_8037169C.currentScene;

        if (current >= SCENE_TRANSITION_RANDOM_OUT && current <= SCENE_TRANSITION_RANDOM_IN) {
            scene = SCENE_TRANSITION_RANDOM_IN;
        } else if (current >= SCENE_TRANSITION_PORTRAIT_IN && current <= SCENE_TRANSITION_PORTRAIT_OUT) {
            scene = SCENE_TRANSITION_PORTRAIT_IN;
        } else if (current >= SCENE_TRANSITION_LOADING_IN && current <= SCENE_TRANSITION_LOADING_OUT) {
            scene = SCENE_TRANSITION_LOADING_IN;
        } else {
            scene = SCENE_TRANSITION_FADE_IN;
        }
    }
    lbl_8037169C.nextScene = scene;
    lbl_8037169C.sceneArg = arg1;
}

void fn_8002059C(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_8037169C.currentScene == SCENE_TRANSITION_OVERLAY_PLAY && REC(item, 0)->unk69[0] == 2) {
        lbl_8037169C.done = TRUE;
        lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
    } else {
        lbl_8037169C.done = FALSE;
        return;
    }
    lbl_8037169C.overlayActive = FALSE;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void fn_80020624(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_8037169C.overlayActive != 0) {
        removeCurrentDrawingItem();
    } else {
        addGraphicsElementToScene(item, lbl_800EF470);
        if (lbl_8037169C.currentScene == SCENE_TRANSITION_OVERLAY_PLAY) {
            REC(item, 0)->playMode = UI_PLAY_FORWARD;
            REC(item, 0)->frame = 0;
        }
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        lbl_8037169C.overlayActive = TRUE;
        currentDrawingItem->func = fn_8002059C;
    }
}

void fn_800206FC(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8 prev = lbl_8037169C.currentScene;
    s32 i;

    lbl_8037169C.covered = FALSE;
    if (prev == SCENE_TRANSITION_NONE) {
        if (lbl_8037169C.nextScene == SCENE_TRANSITION_FADE_OUT) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_FADE_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_FADE_OUT;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_RANDOM_OUT) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_RANDOM_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_RANDOM_OUT;
                ITEM_FRAME(item) = 0;
                REC(item, 1)->elementIndex = lbl_803CB7C8[rand() % 2];
                REC(item, 1)->frame = 0;
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_OVERLAY_PLAY) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_PLAY;
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                ITEM_FRAME(item) = 0;
                insertSceneTask(fn_80020624, 2);
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_OVERLAY_SHOW) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                lbl_8037169C.currentScene = SCENE_TRANSITION_OVERLAY_SHOW;
                insertSceneTask(fn_80020624, 2);
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_PORTRAIT_IN) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_PORTRAIT_OUT) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_OUT;
                REC(item, 2)->frame = 0;
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_LOADING_IN) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_LOADING_OUT) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_OUT;
            }
            ITEM_TEXT(item) = text_initializeNewChannel((UnkText988Arg*)item, 4, 0, 0, 0x92, 0);
            REC(item, 4)->flags |= UI_FLAG_VISIBLE;
            REC(item, 4)->rgba &= ~0xFF;
            screenTextArray.blocks[ITEM_TEXT(item)].justify = 1;
            screenTextArray.blocks[ITEM_TEXT(item)].verticalAlign = 1;
        }
    }

    switch (lbl_8037169C.currentScene) {
    case SCENE_TRANSITION_FADE_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.currentScene = SCENE_TRANSITION_FADE_HOLD;
            lbl_8037169C.fade = 0xFF;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_FADE_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.nextScene == SCENE_TRANSITION_FADE_IN) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_FADE_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_FADE_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.currentScene = SCENE_TRANSITION_RANDOM_HOLD;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.nextScene == SCENE_TRANSITION_RANDOM_IN) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_RANDOM_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_RANDOM_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_OUT:
        REC(item, 2)->playMode = UI_PLAY_FORWARD;
        lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_HOLD;
        break;
    case SCENE_TRANSITION_PORTRAIT_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.nextScene == SCENE_TRANSITION_PORTRAIT_IN) {
            lbl_8037169C.currentScene = SCENE_TRANSITION_PORTRAIT_IN;
            lbl_8037169C.duration = 6;
            ITEM_FRAME(item) = 0;
        }
        if ((REC(item, 2)->frame >> 16) >= 10) {
            lbl_8037169C.covered = TRUE;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_HOLD;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.nextScene == SCENE_TRANSITION_LOADING_IN) {
            if (lbl_8037169C.sceneArg == 0) {
                lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.sceneArg;
                lbl_8037169C.currentScene = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_LOADING_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
            lbl_8037169C.textureStage = 0;
            text_freeBlock(ITEM_TEXT(item));
            fn_8000F8F4(item);
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    }

    if (lbl_8037169C.currentScene >= SCENE_TRANSITION_FADE_IN && lbl_8037169C.currentScene <= SCENE_TRANSITION_FADE_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        REC(item, 0)->rgba = (REC(item, 0)->rgba & ~0xFF) | lbl_8037169C.fade;
    } else {
        REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.currentScene >= SCENE_TRANSITION_RANDOM_OUT && lbl_8037169C.currentScene <= SCENE_TRANSITION_RANDOM_IN) {
        lbl_8037169C.done = FALSE;
        REC(item, 1)->flags |= UI_FLAG_VISIBLE;
        REC(item, 1)->rgba = (REC(item, 1)->rgba & ~0xFF) | lbl_8037169C.fade;
    } else {
        REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.currentScene >= SCENE_TRANSITION_PORTRAIT_IN && lbl_8037169C.currentScene <= SCENE_TRANSITION_PORTRAIT_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 2)->flags |= UI_FLAG_VISIBLE;
        for (i = 2; i <= 13; i++) {
            setIndicatorSlotState(item, 2, i, 0x13, lbl_800EF4B0[*(u8*)&lbl_8037169C.transitionPortraitCharID]);
        }
    } else {
        REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.currentScene >= SCENE_TRANSITION_LOADING_IN && lbl_8037169C.currentScene <= SCENE_TRANSITION_LOADING_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 3)->flags |= UI_FLAG_VISIBLE;
        REC(item, 3)->rgba = (REC(item, 3)->rgba & ~0xFF) | lbl_8037169C.fade;
        fn_8001FE00(item);
    } else {
        REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
        REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (lbl_8037169C.nextScene == SCENE_TRANSITION_FADE_IN) {
        if (lbl_8037169C.currentScene == SCENE_TRANSITION_FADE_OUT || prev == SCENE_TRANSITION_FADE_OUT) {
            return;
        }
    } else if (lbl_8037169C.nextScene == SCENE_TRANSITION_FADE_OUT) {
        if (lbl_8037169C.currentScene == SCENE_TRANSITION_FADE_IN || prev == SCENE_TRANSITION_FADE_IN) {
            return;
        }
    }
    lbl_8037169C.nextScene = SCENE_TRANSITION_NONE;
}

void initSceneTransition(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    addGraphicsElementToScene(item, lbl_800EF3B0);
    REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    lbl_8037169C.fade = 0;
    lbl_8037169C.currentScene = SCENE_TRANSITION_NONE;
    lbl_8037169C.nextScene = SCENE_TRANSITION_NONE;
    lbl_8037169C.covered = FALSE;
    lbl_8037169C.done = FALSE;
    lbl_8037169C.overlayActive = FALSE;
    lbl_8037169C._17 = 0;
    lbl_8037169C.texture = NULL;
    lbl_8037169C.textureStage = 0;
    lbl_8037169C.textureAlpha = 0;
    lbl_8037169C.textureFileLast = 0xFF;
    ITEM_TEXT(item) = 0;
    ITEM_U16(item, 0x1E) = 0;
    ITEM_FRAME(item) = 0;
    ITEM_U16(item, 0x1A) = 0;
    currentDrawingItem->func = fn_800206FC;
}

// Restores full master volume. The callback argument is unused.
s32 restoreMasterVolume(void (*callback)(void)) {
    sndMasterVolume(0x7F, 1, TRUE, TRUE);
    return 0;
}

// Mutes the master volume. The callback argument is unused.
s32 muteMasterVolume(void (*callback)(void)) {
    sndMasterVolume(0, 1, TRUE, TRUE);
    return 0;
}
