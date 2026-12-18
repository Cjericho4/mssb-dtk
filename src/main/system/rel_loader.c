#include "game/match_setup/match_loading.h"
#include "main/system/rel_loader.h"
#include "menus/menu_screen.h"

#include "Dolphin/OS/OSCache.h"
#include "Dolphin/OS/OSModule.h"
#include "Dolphin/os.h"
#include "Dolphin/pad.h"
#include "Dolphin/vi.h"
#include "musyx/musyx.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/text/text_init.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80021308.h"
#include "main/sound/File_0x80021410.h"
#include "main/ui/File_0x80035838.h"
#include "main/graphics/shadow_map.h"
#include "main/file/dvdsys.h"

typedef struct {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 flags;
    /* 0x10 */ u8 _10[0x1C - 0x10];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ E(u8, MENU_ENTRY) unk1D;
    /* 0x1E */ u8 _1E[0x25 - 0x1E];
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 _27[0x29 - 0x27];
    /* 0x29 */ u8 unk29;
} LoaderScratch;

extern LoaderScratch lbl_80366158;
extern s32 s32DataId;
extern s32 s32ProgId;

// The loader node's view of the DrawingSceneStruct it runs on.
typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 loaderFinished;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ OSModuleHeader* module;
    /* 0x18 */ u16 loaderState;
    /* 0x1A */ u8 _1A[0x1C - 0x1A];
    /* 0x1C */ u32 moduleSize;
} LoaderNode;

void registerBaseSceneTasks(void);
void initFontTextureBanks(void);
void relocateTextBank(void* arg0);
void initSceneTransition(void);
void pushCommonSoundGroup(void);
void startAudioFileLoaderTask(s32 arg0, void (*arg1)(void));
void resetFileLoadQueue(void);
void initAramCharacterFileCache(void);
void setProgressiveMode(u32 arg0);
void setProgressiveModeFlag(s32 arg0);
s32 fn_800A8518(s32 arg0);
void jukeboxGetCurrent(void);
void fn_800A8B78(void);

static MatchFileDescriptor relFileTable[3] = {
    { 0x0000040B, 0x401027E4, 0x00000800, 0x0005A818 },
    { 0x0000040B, 0x402220F8, 0x0005B800, 0x000F4450 },
    { 0x0000040B, 0x4005912C, 0x00150000, 0x000271C0 },
};

static MatchFileDescriptor textFileTable[3] = {
    { 0x0000050E, 0x4003E1A0, 0x08E77000, 0x000143EC },
    { 0x00000000, 0x0000B5D6, 0x08E8B800, 0x0000B5D8 },
    { 0x00000000, 0x00000FE0, 0x08E97000, 0x00000FE0 },
};

static MatchFileDescriptor loaderFileTable[62] = {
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

FileEntry aaaaDatFileDescriptor = {(char*)lbl_800E6550};
FileEntry zzzzDatFileDescriptor = {(char*)lbl_800E655C};

void handleLoadingProcess(void) {
    BOOL result;
    LoaderNode* node;
    OSModuleHeader* module;
    MatchFileDescriptor* entry;

    lbl_80366158.unk26 = 0;
    node = (LoaderNode*)currentDrawingItem;
    lbl_80366158.unk25 = 0;

    switch (node->loaderState) {
    case 0:
        g_d_GameSettings._06 = 0;
        setMemoryStackRange((int)lbl_80366158.unk00, (int)lbl_80366158.unk04);
        soundOrMusicRelated();
        lbl_803C6CF8.entryNum = s32DataId;
        screenTextArray.unk780 = ARAMTransfer(&textFileTable[0], 0, 0, 0);
        node->loaderState = 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            screenTextArray.unk794 = ARAMTransfer(&textFileTable[2], 0, 1, 0);
            node->loaderState = 2;
        }
        break;
    case 2:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            initFontTextureBanks();
            screenTextArray.textBanks[0] = ARAMTransfer(&textFileTable[1], 0, 1, 0);
            node->loaderState = 3;
        }
        break;
    case 3:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            relocateTextBank(screenTextArray.textBanks[0]);
            initTextRendering();
            node->loaderState = 4;
        }
        break;
    case 4:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            node->loaderState = 5;
        }
        break;
    case 5:
        result = diskReadRelated(&loaderFileTable[37], 0);
        if (result) {
            setDrawingListHeadFunctions(initSceneTransition);
            node->loaderState = 6;
        }
        break;
    case 6:
        result = diskReadRelated(&loaderFileTable[15], 1);
        if (result) {
            startAudioFileLoaderTask(0, pushCommonSoundGroup);
            node->loaderFinished = 0;
            node->loaderState = 7;
        }
        break;
    case 7:
        if (node->loaderFinished == 0) {
            break;
        }
        lbl_80366158.unk00 = (u32)memoryUsedOrStorage.lo;
        if ((lbl_80366158.flags & 1) != 0 && (lbl_80366158.flags & 0x80000000) != 0) {
            setProgressiveMode((lbl_80366158.flags >> 1) & 1);
            result = FALSE;
        } else if (VIGetDTVStatus() == 0) {
            setProgressiveModeFlag(0);
            result = FALSE;
        } else {
            result = FALSE;
            if (OSGetProgressiveMode() == 1 ||
                ((g_PadInput[0].hold | g_PadInput[1].hold | g_PadInput[2].hold | g_PadInput[3].hold) & PAD_BUTTON_B)) {
                result = TRUE;
            }
        }
        if (result) {
            lbl_80366158.unk1D = MENU_ENTRY_PROGRESSIVE_SCAN;
        } else {
            lbl_80366158.unk1D = MENU_ENTRY_BOOT;
        }
        if ((lbl_80366158.flags & 1) != 0 && (lbl_80366158.flags & 0x80000000) != 0) {
            lbl_80366158.unk29 = 1;
        } else {
            lbl_80366158.unk29 = 0;
        }
        setMemoryStackHi((void*)lbl_80366158.unk04);
        resetFileLoadQueue();
        initAramCharacterFileCache();
        registerBaseSceneTasks();
        /* fall through */
    case 8:
        g_d_GameSettings._06 = 1;
        setMemoryStackLo((void*)lbl_80366158.unk00);
        lbl_803C6CF8.entryNum = s32ProgId;
        node->module = (OSModuleHeader*)ARAMTransfer(&relFileTable[0], 0, 0, 0);
        node->moduleSize = relFileTable[0]._4 & 0x0FFFFFFF;
        OSReport("Load dll. (%d) at %x\n", 0, node->module);
        node->loaderState = 9;
        break;
    case 9:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            module = node->module;
            lbl_803C6CF8.entryNum = s32DataId;
            OSLink(&module->info, _OSAllocFromHeap(0x20, module->bssSize));
            ICInvalidateRange(node->module, node->moduleSize);
            lbl_80366158.unk08 = (u32)memoryUsedOrStorage.lo;
            ((void (*)(void))module->prolog)();
            node->loaderFinished = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = 10;
        }
        break;
    case 10:
        if (node->loaderFinished != 0) {
            maybeLoadsGameSoundFiles();
            resetAllDrawingStructs();
            registerBaseSceneTasks();
            module = node->module;
            ((void (*)(void))module->epilog)();
            OSUnlink(&module->info);
            switch (node->loaderFinished) {
            case 1:
                node->loaderState = 11;
                break;
            }
        }
        break;
    case 11:
        g_d_GameSettings._06 = 2;
        setMemoryStackLo((void*)lbl_80366158.unk00);
        lbl_803C6CF8.entryNum = s32ProgId;
        entry = &relFileTable[1];
        node->module = (OSModuleHeader*)ARAMTransfer(entry, 0, 0, 0);
        node->moduleSize = entry->_4 & 0x0FFFFFFF;
        OSReport("Load dll. (%d) at %x\n", 1, node->module);
        node->loaderState = 12;
        lbl_80366158.unk1C = 0;
        break;
    case 12:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            module = node->module;
            lbl_803C6CF8.entryNum = s32DataId;
            OSLink(&module->info, _OSAllocFromHeap(0x20, module->bssSize));
            ICInvalidateRange(node->module, node->moduleSize);
            lbl_80366158.unk08 = (u32)memoryUsedOrStorage.lo;
            ((void (*)(void))module->prolog)();
            node->loaderFinished = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = 13;
        }
        break;
    case 13:
        if (lbl_80366158.unk1C != 0) {
            DrawShadows(0);
            sndSilence();
        }
        node->loaderState = 14;
        /* fall through */
    case 14:
        if (lbl_80366158.unk1C != 0 && fn_800A8518(3)) {
            jukeboxGetCurrent();
            fn_800A8B78();
            maybeLoadsGameSoundFiles();
            resetAllDrawingStructs();
            registerBaseSceneTasks();
            module = node->module;
            ((void (*)(void))module->epilog)();
            OSUnlink(&module->info);
            node->loaderState = 8;
            g_d_GameSettings.miniGameStadiumIndicator = 0;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_DEMO;
                lbl_80366158.unk29 = 2;
            } else if (g_d_GameSettings.exhibitionMatchInd == 0) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings.bJMatchInd == 0) {
                    lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
                } else {
                    g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
                }
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            } else if (lbl_80366158.unk1C == 1) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            } else {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            }
        }
        break;
    }
}
