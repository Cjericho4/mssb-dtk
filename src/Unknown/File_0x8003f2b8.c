#include "Unknown/File_0x8003f2b8.h"
#include "Unknown/File_0x8003c00c.h"
#include "Unknown/File_0x800b0a14.h"
#include "string.h"
#include "text/text.h"

/* Scene node used by the memory-card drawing script (currentDrawingItem). */
typedef struct SceneNode {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct SceneNode* prev;
    /* 0x08 */ struct SceneNode* next;
    /* 0x0C */ struct SceneNode* parent;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ u8 step;
    /* 0x15 */ u8 slot;
    /* 0x16 */ u8 arg16;
    /* 0x17 */ u8 chan;
    /* 0x18 */ u8 flag18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 mode1A;
    /* 0x1B */ u8 mode1B;
    /* 0x1C */ u8 result1C;
    /* 0x1D */ u8 flag1D;
    /* 0x1E */ u8 flag1E;
    /* 0x1F */ u8 _1F;
    /* 0x20 */ u8 idx20;
    /* 0x21 */ u8 _21;
} SceneNode;

typedef struct SceneMcardChannel {
    /* 0x00 */ u64 serialNo;
    /* 0x08 */ s32 probeResult;
    /* 0x0C */ s32 memSize;
    /* 0x10 */ s32 sectorSize;
    /* 0x14 */ s32 freeBlocks;
    /* 0x18 */ s32 freeBytes;
    /* 0x1C */ s32 freeFiles;
    /* 0x20 */ s32 userBlocks;
    /* 0x24 */ u8 _24[4];
} SceneMcardChannel;

typedef struct SceneMcardState {
    /* 0x00 */ SceneMcardChannel chan[2];
    /* 0x50 */ s32 result;
    /* 0x54 */ u8 status;
    /* 0x55 */ u8 operation;
    /* 0x56 */ u8 hasBanner;
    /* 0x57 */ u8 iconCount;
    /* 0x58 */ s32 bytesTransferred;
    /* 0x5C */ u8 progress;
    /* 0x5D */ u8 _5D[3];
} SceneMcardState;

extern SceneMcardState mcardState;
extern u8 cardCheck[0x5C];
extern u8 lbl_802D4B00[0x10000];
extern u8 lbl_80366158[0x30];
extern u8 lbl_803616CC[0x454];
extern u8 superstarUnlocked[0x130];
extern u8 audioFileDescriptors[0x39C];
extern u8 g_d_GameSettings[0x58];
extern u64 lbl_802D4AE0[4];
extern u32 lbl_803CBC48;
extern const char lbl_800E6910[];

void fn_8004A34C(void* base, u32 slot, u32 msg, u32 a, u32 b);
void fn_8004A328(void* base);
void fn_800415A0(u32 arg);
u32 fn_8004157C(void);
void fn_80041150(u32 a, u32 b);
void fn_8003B5B0(void);
void fn_80040C14(void);
void fn_8004053C(void);
void mcardStartProbe(void);
void mcardStopProbe(void);
void mcardCheckSpace(u8 chan, u8 async, s16 blocksNeeded, const char* fileName, u64 serialNo);
void mcardDelete(u8 chan, u8 async, u64 serialNo);

static inline u8 isSaveImageValid(u8* base) {
    u8* p = base + 0x5F8;
    u8* flags = base;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++, p += 0x450C, flags++) {
        u8 f = flags[0x8E];
        BOOL ok = FALSE;
        if (f == 0 || f == 1) {
            ok = TRUE;
        }
        if (!ok) {
            return 0;
        }
        if (((s8)p[0x160A] != 0 && p[0x441F] == 0) || p[0x441F] != 0) {
            s16 v;
            for (j = 0; j < 9; j++) {
                for (k = 0; k < 9; k++) {
                    if (*(s16*)(p + 0x40BC + j * 6) == *(s16*)(p + 0x40BC + k * 6) && j != k) {
                        return 0;
                    }
                }
            }
            if (p[0x4419] >= 4) {
                return 0;
            }
            v = *(s16*)(p + 0x43C0);
            if (v < 0 || v > 1000) {
                return 0;
            }
        }
    }
    return 1;
}

void fn_8003F2B8(void) {
    SceneNode* node = (SceneNode*)currentDrawingItem;
    SceneNode* newNode;
    s32 status;
    u8* base;

    switch (mcardState.chan[node->chan].probeResult) {
    case 0:
        status = 0x11;
        break;
    case -1:
        status = 0xF;
        break;
    case -3:
        status = 0;
        break;
    case -2:
        status = 4;
        break;
    default:
        status = -1;
        break;
    }
    switch (status) {
    case 4:
    case 0x11:
        node->flag1E = 1;
        break;
    case 0:
        node->flag1D = 1;
        break;
    }

    switch (node->step) {
    case 0:
        if (cardCheck[0x47] != 0) {
            node->step = 0x22;
            node->result1C = 0xB;
        } else if (cardCheck[0] != 0) {
            node->step = 0x22;
            node->result1C = 1;
        } else {
            mcardStartProbe();
            lbl_80366158[0x20] = 1;
            node->step = 1;
        }
        break;

    case 1: {
        u8 a15;
        u8 a16;
        u8 a17;
        u8 a1A;
        u8 a1B;
        u8 a21;
        node->flag1D = 0;
        a21 = node->_21;
        a1B = node->mode1B;
        a1A = node->mode1A;
        a17 = node->chan;
        a16 = node->arg16;
        a15 = node->slot;
        newNode = (SceneNode*)insertGraphicDrawingFunction(fn_8004053C, 0x8000);
        newNode->step = 0;
        newNode->slot = a15;
        newNode->arg16 = a16;
        newNode->chan = a17;
        newNode->flag18 = 1;
        newNode->mode1A = a1A;
        newNode->mode1B = a1B;
        newNode->flag1D = 0;
        newNode->_21 = a21;
        currentDrawingItem->state = 0;
        node->step++;
        break;
    }

    case 2:
        if (currentDrawingItem->state != 0) {
            node->flag1D = 0;
            switch (currentDrawingItem->state) {
            case 1:
                lbl_802D4AE0[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0xB;
                break;
            case 6:
                lbl_802D4AE0[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0x10;
                break;
            case 10:
                node->step = 3;
                break;
            case 7:
                lbl_802D4AE0[node->chan] = 0;
                node->step = 1;
                break;
            case 13:
                lbl_802D4AE0[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0xB;
                break;
            case 8:
                lbl_802D4AE0[node->chan] = 0;
                node->step = 1;
                break;
            case 9:
                cardCheck[0x44] = 1;
                node->step = 5;
                break;
            }
        }
        break;

    case 3:
        lbl_802D4AE0[node->chan] = 0;
        node->result1C = 0xA;
        node->step++;
        fn_8004A34C(cardCheck, node->slot, 2, 0, 0);
        break;

    case 4:
        switch (cardCheck[0x45]) {
        case 1:
        case 2:
            cardCheck[0x47] = 1;
            node->step = 0x21;
            node->result1C = 0xB;
            break;
        case 3:
        case 4:
            node->step = 1;
            break;
        }
        break;

    case 5:
        if (cardCheck[0x44] != 0) {
            lbl_802D4AE0[node->chan] = 0;
            fn_8004A34C(cardCheck, node->slot, 1, 0, 0);
            node->flag1D = 0;
            node->flag1E = 0;
            node->step++;
        }
        break;

    case 6:
        switch (cardCheck[0x45]) {
        case 1:
        case 2:
            node->step = 1;
            lbl_802D4AE0[node->chan] = 0;
            break;
        case 3:
        case 4:
            node->step = 3;
            break;
        }
        break;

    case 7:
        if ((fn_8004157C() & 0xFFFF) == 0) {
            mcardCheckSpace(node->chan, node->flag18, (s16)lbl_803CBC48, lbl_800E6910,
                            lbl_802D4AE0[node->chan]);
            node->step++;
        }
        break;

    case 8:
        if (currentDrawingItem->state != 0) {
            switch (mcardState.status) {
            case 0:
            case 8:
            case 16:
                node->step = 5;
                break;
            case 5:
                fn_8004A34C(cardCheck, node->slot, 0xF, 0, 0);
                node->step = 9;
                break;
            case 6:
                fn_8004A34C(cardCheck, node->slot, 0xE, 0, 0);
                node->step = 9;
                break;
            case 17:
                node->step = 0xD;
                break;
            default:
                node->step = 1;
                lbl_802D4AE0[node->chan] = 0;
                break;
            }
        }
        break;

    case 9:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                lbl_80366158[0x21] = 1;
                node->step = 0xA;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 10:
        break;

    case 11:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            node->step++;
            fn_8004A34C(cardCheck, node->slot, 0xB, 0, 0);
        }
        break;

    case 12:
        if (node->flag1D != 0) {
            cardCheck[9] = 1;
            if (currentDrawingItem->state != 0) {
                cardCheck[0x46] = 1;
                cardCheck[9] = 0;
                node->step = 5;
            }
        } else if (node->flag1E != 0) {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                fn_8004A34C(cardCheck, node->slot, 0, 0, 0);
                node->step = 7;
                fn_800415A0(0x32);
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        } else {
            cardCheck[0x46] = 1;
            node->step = 5;
        }
        break;

    case 13:
        if ((fn_8004157C() & 0xFFFF) == 0) {
            s32 i;
            lbl_80366158[0x20] = 0;
            base = lbl_802D4B00;
            memset(base, 0, 0xD51C);
            memset(lbl_802D4B00 + 0xD51C, 0xEE, 0x2AE4);
            base[0x94] = audioFileDescriptors[0x397];
            base[0x95] = audioFileDescriptors[0x398];
            base[0x96] = lbl_80366158[0x1F];
            memcpy(base + 0x97, superstarUnlocked, 0xF7);
            memcpy(base + 0x190, lbl_803616CC, 0x454);
            base[0x5E4] = g_d_GameSettings[0x12];
            memcpy(base + 0x5E5, g_d_GameSettings + 0x14, 6);
            memcpy(base + 0x5EB, g_d_GameSettings + 0x1A, 6);
            *(u16*)(base + 0x46) = 0x5B4;
            *(u32*)(base + 0x5F4) = *(u32*)g_d_GameSettings;
            for (i = 0; i < 3; i++) {
                *(u16*)(base + 0x5FA + i * 0x450C) = 0x450C;
            }
            {
                u8 a15;
                u8 a16;
                u8 a17;
                u8 a1A;
                u8 a1B;
                a1B = node->mode1B;
                a1A = node->mode1A;
                a17 = node->chan;
                a16 = node->arg16;
                a15 = node->slot;
                newNode = (SceneNode*)insertGraphicDrawingFunction(fn_8003B5B0, 0x8000);
                newNode->step = 0;
                newNode->slot = a15;
                newNode->arg16 = a16;
                newNode->chan = a17;
                newNode->flag18 = 1;
                newNode->mode1A = a1A;
                newNode->mode1B = a1B;
                newNode->flag1D = 0;
            }
            currentDrawingItem->state = 0;
            node->step++;
        }
        break;

    case 14:
        if (currentDrawingItem->state != 0) {
            node->flag1D = 0;
            switch (currentDrawingItem->state) {
            case 1:
                node->step = 0x21;
                node->result1C = 1;
                break;
            case 8:
                node->step = 3;
                break;
            case 5:
                fn_8004A34C(cardCheck, node->slot, 0x45, 0, 0);
                node->step = 0xF;
                break;
            case 2:
            case 3:
                fn_8004A34C(cardCheck, node->slot, 0x44, 0, 0);
                node->step = 0xF;
                break;
            case 9:
                node->step = 5;
                break;
            }
            lbl_80366158[0x20] = 1;
        }
        break;

    case 15:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->step = 1;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 16:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            fn_8004A34C(cardCheck, node->slot, (u8)((node->mode1A == 0) ? 0x10 : 0x22), 0, 0);
            fn_800415A0(0xB4);
            node->step++;
        }
        break;

    case 17:
        if ((fn_8004157C() & 0xFFFF) == 0) {
            newNode = (SceneNode*)insertGraphicDrawingFunction(fn_80040C14, 0x8000);
            newNode->step = 0;
            newNode->slot = node->slot;
            newNode->arg16 = node->arg16;
            newNode->chan = node->chan;
            newNode->flag18 = node->flag18;
            newNode->mode1A = node->mode1A;
            newNode->flag1D = 0;
            newNode->idx20 = node->idx20;
            newNode->mode1B = node->mode1B;
            currentDrawingItem->state = 0;
            node->step++;
        }
        break;

    case 18:
        switch (currentDrawingItem->state) {
        case 1:
            if (!isSaveImageValid(lbl_802D4B00)) {
                node->step = 0x14;
            } else {
                fn_80041150(node->mode1B, 3);
                node->step = 0x21;
                node->result1C = 1;
            }
            break;
        case 2:
        case 4:
            node->step = 0x14;
            break;
        case 5:
            fn_8004A34C(cardCheck, node->slot, 0x11, 0, 0);
            node->step = 0x20;
            break;
        case 9:
            lbl_802D4AE0[node->chan] = 0;
        case 8:
            fn_8004A34C(cardCheck, node->slot, 0x11, 0, 0);
            node->step = 0x20;
            break;
        }
        node->flag1E = 0;
        break;

    case 19:
        if (node->flag1D != 0) {
            if (currentDrawingItem->state != 0) {
                node->step = 1;
                lbl_802D4AE0[node->chan] = 0;
            }
        } else {
            if (currentDrawingItem->state != 0) {
                node->step = 1;
                lbl_802D4AE0[node->chan] = 0;
            }
        }
        break;

    case 20:
        fn_8004A34C(cardCheck, node->slot, 0x27, 0, 0);
        node->step = 0x15;
    case 21:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->step = 0x16;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 22:
        if (cardCheck[0x44] != 0) {
            if (node->flag1D != 0) {
                node->step = 5;
            } else {
                fn_8004A34C(cardCheck, node->slot, 0x28, 0, 0);
                node->step = 0x17;
            }
        }
        break;

    case 23:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->step = 0x18;
                fn_800415A0(0x32);
                break;
            }
        }
        break;

    case 24:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            mcardDelete(node->chan, node->flag18, lbl_802D4AE0[node->chan]);
            node->step = 0x19;
        }
        break;

    case 25:
        if (currentDrawingItem->state != 0 && cardCheck[0x44] != 0) {
            node->step = 0xD;
        }
        break;

    case 26:
        fn_8004A34C(cardCheck, node->slot, 0x39, 0, 0);
        node->step = 0x1B;
        break;

    case 27:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                fn_8004A34C(cardCheck, node->slot, 0x3A, 0, 0);
                fn_800415A0(0x64);
                node->step = 0x1C;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 28:
        if ((fn_8004157C() & 0xFFFF) == 0) {
            newNode = (SceneNode*)insertGraphicDrawingFunction(sceneDrawingLogic, 0x8000);
            newNode->step = 0;
            newNode->slot = 0;
            newNode->arg16 = 0;
            newNode->chan = 0;
            newNode->flag18 = 0;
            newNode->_19 = 1;
            newNode->mode1A = 1;
            newNode->mode1B = 7;
            newNode->flag1D = 0;
            newNode->idx20 = 3;
            newNode->_21 = 5;
            lbl_802D4AE0[0] = 0;
            newNode->_1F = 2;
            currentDrawingItem->state = 0;
            node->step = 0x1D;
        }
        break;

    case 29:
        if (currentDrawingItem->state != 0) {
            if (currentDrawingItem->state == 1) {
                fn_8004A34C(cardCheck, node->slot, 0x3B, 0, 0);
                node->step = 0x1E;
            } else {
                fn_8004A34C(cardCheck, node->slot, 0x3C, 0, 0);
                node->step = 0x1F;
            }
        }
        break;

    case 30:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->result1C = 1;
                node->step = 0x22;
                break;
            }
        }
        break;

    case 31:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->step = 3;
                break;
            }
        }
        break;

    case 32:
        if (node->flag1D != 0) {
            cardCheck[0x46] = 1;
            node->step = 5;
        } else {
            switch (cardCheck[0x45]) {
            case 1:
            case 2:
                node->step = 1;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 33:
        fn_8004A328(cardCheck);
        mcardStopProbe();
        node->step++;
        break;

    case 34:
        if (cardCheck[0x49] != 0) {
            cardCheck[0x48] = 1;
            fn_8004A34C(cardCheck, node->slot, 0x4D, 0, 0);
        }
        currentDrawingItem->currentDrawingItem->state = node->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}
