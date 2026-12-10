#include "menus/dictionary.h"
#include "header_rep_data.h"
#include "Unknown/File_0x800b0a14.h"
#include "static/UnknownHomes_Static.h"
#include "text/text.h"
#include "menus/yd_step.h"
#include "game/challenge/challenge_state.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include "musyx/musyx.h"
#include "Dolphin/gx.h"
#include <string.h>
#include "HugeAnimStruct.h"
#include "menus/text_35EC0.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x80021410.h"
#include "Unknown/File_0x800acf14.h"
#include "Unknown/File_0x8001f228.h"

extern u8 *lbl_2_bss_1A8230;
extern u8 *lbl_2_bss_1A8234;
extern u8 *lbl_2_bss_1A823C;
extern u8 *lbl_2_bss_1A8244;
extern ChallengeState *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
extern u8 lbl_2_bss_1A8250[0x1978FC];
extern u8 lbl_2_data_1F8F0[];
extern u8 superstarUnlocked[0x130];
extern u8 menuNumber[0x28];
extern menuControlStruct *menuControlVariables;
extern u8 lbl_800EFBA4[0x10];
extern u8 lbl_800FEF70[0x5D0];
extern u8 lbl_8037169C[0x1C];

/* HugeAnimStruct isn't typed in a shared header; only the one byte we need
 * is accessed here. */

extern void fn_8000F4B8(int arg0, int arg1, int arg2, int arg3);
extern void fn_2_54474(void);
extern void fn_2_94854(void);
extern void menuCamera_setFollowSlot(void);
extern void menuCamera_setEyeFollowsSlot(void);
extern void menuCamera_snapToPreset(void);
extern void fn_2_549B4(void);
extern void fn_8006295C(void);
extern void fn_2_6ACF4(void);
extern void fn_2_71F60(void);
extern void fn_2_6AB3C(int arg0, Vec *arg1);
extern void fn_2_72054(s32 arg0, s32 arg1);
extern void fn_80053FE8(void);
extern void fn_2_5389C(void);
extern void fn_2_46D94(s16 *arg0, s16 *arg1, s16 arg2, int arg3, int arg4);
extern void fn_2_535B0(void);
extern void fn_80062948(void);
extern void changeScene(u8 scene, u16 arg1);
extern void fn_2_68E68(void);
extern void fn_2_47FF8(void);
extern void fn_2_47CFC(void);
extern void fn_2_4E7EC(void);
extern void resetGameStadiumStateOnExit(void);
extern void fn_800ACFB0(void *arg0);
extern void fn_80035B50(int arg0);
extern void changeScreenVariables(u16 screen);

typedef struct {
    /* 0x0 */ void (*func)(void);
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 unkC;
    /* 0xE */ s16 unkE;
} MenuRowDef;

#define WA(off)  (lbl_2_bss_1A8234[(off)])
#define WAH(off) (*(s16 *)&lbl_2_bss_1A8234[(off)])
#define WB(off)  (lbl_2_bss_1A824C[(off)])
#define WBH(off) (*(s16 *)&lbl_2_bss_1A824C[(off)])
#define WD(off)  (w[(off)])
#define WDH(off) (*(s16 *)&w[(off)])
#define TBL16(off) (*(s16 *)&tbl[(off)])
#define PADB(i, off) (*(u8  *)((u8 *)&g_PadInput + (i) * 0x20 + (off)))
#define PADH(i, off) (*(u16 *)((u8 *)&g_PadInput + (i) * 0x20 + (off)))

// Row-widget callbacks (formerly text_5597C.c): fn_2_54BB0 installs them in
// its row tables. Defined highest address first (-inline deferred).

// Local prototypes and externs for symbols owned by other units.
s16 fn_2_53BC8(void *arg);
void fn_80036134(void *scene, s32 a, s32 b, s32 c);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
s32 fn_80036214(void *scene, s32 a, s32 b, s32 c);

extern s16 lbl_2_data_1FD84[];
extern s16 lbl_2_data_1FBB4[];

// Work area behind lbl_2_bss_1A824C (the 0x190000 window).
#define WORK_BASE() (lbl_2_bss_1A824C + 0x190000)
#define WORK_U8(off) (*(u8 *)(WORK_BASE() + (off)))
#define REC_S16(rec, off) (*(s16 *)((u8 *)(rec) + (off)))

static inline s16 workS16(s32 off) {
    return *(s16 *)(WORK_BASE() + off);
}

// Table row for the current work-area pair (+0x76FA, +0x76FE).
static inline s16 lookupFD84(void) {
    return lbl_2_data_1FD84[workS16(0x76FA) + workS16(0x76FE)];
}

static inline TextGraphicsObject *nodeOf(TextScene *scene, TextHandleRec *rec) {
    return graphicsRelatedArray[scene->firstHandle + rec->handle].object;
}

static inline void nodeShow(TextGraphicsObject *node) {
    node->flags |= UI_FLAG_VISIBLE;
}

static inline void nodeHide(TextGraphicsObject *node) {
    node->flags &= ~UI_FLAG_VISIBLE;
}

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

static inline u32 nodeRGBA(TextGraphicsObject *node) {
    return ((UIRecord *)node)->rgba;
}

static inline void nodeSetRGBA(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->rgba = value;
}

static inline void nodeSetPlayMode(TextGraphicsObject *node, u8 value) {
    ((UIRecord *)node)->playMode = value;
}

static inline void nodeSetRGB(TextGraphicsObject *node, u32 color) {
    nodeSetRGBA(node, (color & ~0xFF) | (nodeRGBA(node) & 0xFF));
}

// .text:0x0005786C size:0x148 mapped:0x80696900
void fn_2_5786C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    case 8:
    case 0x24:
    case 0x25:
        break;
    }
}

// .text:0x00057724 size:0x148 mapped:0x806967B8
void fn_2_57724(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    case 8:
    case 0x24:
    case 0x25:
        break;
    }
}

// .text:0x0005754C size:0x1D8 mapped:0x806965E0
void fn_2_5754C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        fn_80036134(scene, 0x1D, workS16(0x76FA), 0x0E);
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x1D, workS16(0x76FA), 0x0E);
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 4:
        break;
    }
}

// .text:0x00057294 size:0x2B8 mapped:0x80696328
void fn_2_57294(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        fn_80036134(scene, 0x1B, rec->unkA, rec->unkA + 0xF);
        nodeSetFrame(nodeOf(scene, rec), 0);
        load_Icon(scene, rec->handle, 1, 0x15, rec->unkA);
        REC_S16(rec, 6) = rec->unkA;
        rec->state = 0x26;
        break;
    case 2:
        if (REC_S16(rec, 6)-- <= 0) {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            rec->state = 3;
        }
        break;
    case 3:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 5) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 0x25;
        }
        break;
    case 0x25: {
        s32 selected = workS16(0x76F4);
        if (selected == rec->unkA) {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0xF) {
                nodeSetFrame(nodeOf(scene, rec), 0xF << 16);
            } else {
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            }
        } else {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) <= 5) {
                nodeSetFrame(nodeOf(scene, rec), 5 << 16);
            } else {
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
            }
        }
        break;
    }
    case 5:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x000570E4 size:0x1B0 mapped:0x80696178
void fn_2_570E4(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        fn_80036134(scene, 0x1C, workS16(0x76F4), 0x1A);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x1C, workS16(0x76F4), 0x1A);
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    }
}

// .text:0x00056E8C size:0x258 mapped:0x80695F20
void fn_2_56E8C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, 2,
                                                       0x215, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, rec->unkA + 0x215);
        nodeShow(nodeOf(scene, rec));
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056C34 size:0x258 mapped:0x80695CC8
void fn_2_56C34(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, 2,
                                                       0x213, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, rec->unkA + 0x213);
        nodeShow(nodeOf(scene, rec));
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x0005699C size:0x298 mapped:0x80695A30
void fn_2_5699C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    s16 stringIndex;

    if (result != -1) {
        rec->state = result;
    }
    stringIndex = (s16)(workS16(0x76FE) + workS16(0x76FA));
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, 2,
                                                       0, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056688 size:0x314 mapped:0x8069571C
void fn_2_56688(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    s16 stringIndex;
    s32 ret;
    u8 *work;

    if (result != -1) {
        rec->state = result;
    }
    work = WORK_BASE();
    stringIndex = (s16)((*(s16 *)(work + 0x76FE) + rec->unkA) % *(s16 *)(work + 0x772E));
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, 2,
                                                       0, 1);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    if (rec->unkA == workS16(0x76FA)) {
        ret = fn_80036214(scene, 0x25, 0, 1);
    } else {
        ret = fn_80036214(scene, 0x26, 0, 0);
    }
    nodeSetRGB(nodeOf(scene, rec), ret);
    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 0;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x000563C0 size:0x2C8 mapped:0x80695454
void fn_2_563C0(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    s16 stringIndex;

    if (result != -1) {
        rec->state = result;
    }
    stringIndex = (s16)((s8)WORK_U8(0x7822) + lbl_2_data_1FBB4[workS16(0x76FE) + workS16(0x76FA)]);
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, 2,
                                               lbl_2_data_1FBB4[0], 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), 2, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;

    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 0;
    screenTextArray.blocks[REC_S16(rec, 0x14)].verticalAlign = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056160 size:0x260 mapped:0x806951F4
void fn_2_56160(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
        if (lookupFD84() > 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        }
        rec->state = 0x25;
        break;
    case 5:
        if (lookupFD84() > 1) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
            rec->state = 6;
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00055FD8 size:0x188 mapped:0x8069506C
void fn_2_55FD8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
        if (lookupFD84() > 1) {
            nodeShow(nodeOf(scene, rec));
        } else {
            nodeShow(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055DD8 size:0x200 mapped:0x80694E6C
void fn_2_55DD8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17:
        if (lookupFD84() > 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        }
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00055C5C size:0x17C mapped:0x80694CF0
void fn_2_55C5C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17: {
        s16 value = lookupFD84();

        if (value > 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetFrame(nodeOf(scene, rec), (u32)((s32)(value - 1) << 16));
        }
        rec->state = 0x25;
        break;
    }
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055AD4 size:0x188 mapped:0x80694B68
void fn_2_55AD4(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17:
        if (lookupFD84() > 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetFrame(nodeOf(scene, rec), (u32)((s32)(s8)WORK_U8(0x7822) << 16));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055A40 size:0x94 mapped:0x80694AD4
void fn_2_55A40(void) {
    *(u8 *)(WORK_BASE() + 0x72BC) = 1;
    fn_2_4E7EC();
    resetGameStadiumStateOnExit();
    maybeLoadsGameSoundFiles();
    fn_800ACFB0(audioFileDescriptors.files[4]);
    fn_80035B50(10);
    if (screenTextArray.textBanks[2] != NULL) {
        fn_800ACFB0(screenTextArray.textBanks[2]);
        screenTextArray.textBanks[2] = NULL;
    }
    *(u8 *)(lbl_2_bss_1A823C + 0x34) = 0;
}

// .text:0x0005597C size:0xC4 mapped:0x80694A10
s32 fn_2_5597C(void) {
    s32 category;
    s32 sum = workS16(0x76FE) + workS16(0x76FA);

    if (sum < 0x1A) {
        category = 0;
    } else if (sum < 0x34) {
        category = 1;
    } else if (sum < 0x6A) {
        category = 2;
    } else if (sum < 0x8C) {
        category = 3;
    } else if (sum < 0x91) {
        category = 4;
    } else if (sum < 0xC1) {
        category = 5;
    } else if (sum < 0xC3) {
        category = 6;
    } else if (sum < 0xC4) {
        category = 7;
    } else if (sum < 0xD2) {
        category = 8;
    } else if (sum < 0xD5) {
        category = 9;
    } else {
        category = 10;
    }
    return category;
}

void fn_2_54BB0(void) {
    u8 *w;
    const u8 *tbl;
    Static_MSSB_Data *st;
    DrawingSceneStruct *item;
    DrawingSceneStruct *d;
    const MenuRowDef *rows;
    u8 *dst;
    int i;
    s16 n;
    u16 buttons;
    Vec v;

    w = lbl_2_bss_1A8250;
    tbl = lbl_2_data_1F8F0;
    st = &Static_Stats_Tables;
    lbl_2_bss_1A8248 = &g_Challenge;
    lbl_2_bss_1A824C = w;
    lbl_2_bss_1A8244 = superstarUnlocked;
    lbl_2_bss_1A823C = (u8 *)&g_MenuControl;
    lbl_2_bss_1A8234 = w;
    lbl_2_bss_1A8230 = &w[0x162998];
    item = currentDrawingItem;

    if ((s32)PADB((s8)WB(0x197863), 0xC) == 0xC) {
        PADH((s8)WB(0x197863), 0x4) |= PADH((s8)WB(0x197863), 0x0);
    }

    switch (menuControlVariables->currentState) {
    case 0:
        memset(w, 0, 0x1978FC);
        fn_2_54474();
        WB(0x197848) = 1;
        fn_2_94854();
        menuCamera_setFollowSlot();
        menuCamera_setEyeFollowsSlot();
        menuCamera_snapToPreset();
        g_d_GameSettings.StadiumID = 0;
        WB(0x197863) = st->playerNumberByPort[0];
        d = insertSceneTask(fn_2_549B4, 2);
        *((u8 *)d + 0x28) = 0;
        item->state = 0;
        fn_8000F4B8(0, -1, -1, -1);
        menuControlVariables->currentState = 1;
        break;

    case 1:
        if (item->state == 1) {
            menuControlVariables->currentState = 2;
        }
        break;

    case 2:
        insertSceneTask(fn_8006295C, 2);
        changeScene(1, 6);
        fn_2_6ACF4();
        insertSceneTask(fn_2_71F60, 2);
        v.x = v.y = v.z = 0.0f;
        fn_2_6AB3C(0, &v);
        fn_2_72054(0, 0);
        WA(0x162992) = 0;
        menuNumber[0] = 0x5C;
        menuNumber[9] = menuNumber[8];
        menuNumber[8] = *(u16 *)&lbl_800FEF70[0x5C8];
        insertSceneTask(fn_80053FE8, 0);
        d = insertSceneTask(fn_2_5389C, 0);
        *(s16 *)((u8 *)d + 0x1C) = 0;
        *(s16 *)((u8 *)d + 0x1E) = 0;
        rows = (const MenuRowDef *)&tbl[0xCE4];
        for (i = 0; i < 0x2B; i++) {
            dst = lbl_2_bss_1A8234 + rows->unk8 * 0x5100 + rows->unk4 * 0x18;
            *(void **)(dst + 0x00) = (void *)rows->func;
            *(s16 *)(dst + 0x08) = rows->unk4;
            *(s16 *)(dst + 0x0A) = rows->unk6;
            *(s16 *)(dst + 0x0C) = rows->unk8;
            *(s16 *)(dst + 0x0E) = rows->unkA;
            *(s16 *)(dst + 0x10) = rows->unkC;
            rows++;
        }
        WA(0x162604) = 1;
        WA(0x162605) = 1;
        WA(0x162606) = 1;
        WA(0x162607) = 1;
        WA(0x16260A) = 1;
        WBH(0x1976F6) = 0;
        WBH(0x1976F4) = 0;
        menuControlVariables->currentState = 3;
        break;

    case 3:
        if (lbl_8037169C[0x12] != 0) {
            WA(0x16264A) = 1;
            WA(0x16264B) = 1;
            WA(0x16264C) = 1;
            WAH(0x162600) = 0x10;
            menuControlVariables->currentState = 4;
        }
        break;

    case 4:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264E) = 1;
            menuControlVariables->currentState = 5;
        }
        break;

    case 5:
        if (PADH((s8)WD(0x197863), 0x4) == 1) {
            WDH(0x1976F6) = WDH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 10) % 11;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (PADH((s8)WD(0x197863), 0x4) == 2) {
            WDH(0x1976F6) = WDH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 1) % 11;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        buttons = PADH((s8)WB(0x197863), 0x2);
        if (buttons & 0x100) {
            menuControlVariables->currentState = 6;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (buttons & 0x200) {
            menuControlVariables->currentState = 8;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 6:
        WA(0x162835) = 1;
        WA(0x162836) = 1;
        menuControlVariables->currentState = 7;
        WAH(0x162600) = 0x10;
        break;

    case 7:
        if (WAH(0x162600)-- == 0) {
            menuControlVariables->currentState = 9;
        }
        break;

    case 8:
        WAH(0x162600) = 0x14;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        menuNumber[5] = 1;
        menuControlVariables->currentState = 0x10;
        break;

    case 9:
        fn_2_72054(0, 0x11);
        WBH(0x19772E) = 0xE7;
        WBH(0x197700) = TBL16(0x664 + WBH(0x1976F4) * 2);
        WBH(0x1976FE) = WBH(0x197700);
        WBH(0x1976FC) = 0;
        WBH(0x1976FA) = 0;
        WB(0x197822) = 0;
        WA(0x16264B) = 1;
        WA(0x16264D) = 1;
        WA(0x162650) = 1;
        WAH(0x162600) = 0x10;
        menuControlVariables->currentState = 0xA;
        break;

    case 10:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264F) = 1;
            menuControlVariables->currentState = 0xC;
        }
        break;

    case 12:
        if (PADH((s8)WD(0x197863), 0x4) == 1) {
            WDH(0x1976F6) = WDH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 10) % 11;
            WBH(0x197700) = WBH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            WBH(0x1976FE) = TBL16(0x664 + WBH(0x1976F4) * 2);
            WBH(0x1976FA) = 0;
            WB(0x197822) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else if (PADH((s8)WD(0x197863), 0x4) == 2) {
            WDH(0x1976F6) = WDH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 1) % 11;
            WBH(0x197700) = WBH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            WBH(0x1976FE) = TBL16(0x664 + WBH(0x1976F4) * 2);
            WBH(0x1976FA) = 0;
            WB(0x197822) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else if (PADH((s8)WD(0x197863), 0x4) == 8 || PADH((s8)WD(0x197863), 0x4) == 4) {
            WDH(0x197700) = WDH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            fn_2_46D94(&WBH(0x1976FA), &WBH(0x1976FE), WBH(0x19772E), 5, 9);
            WBH(0x1976F4) = fn_2_5597C();
            WB(0x197822) = 0;
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else {
            buttons = PADH((s8)WD(0x197863), 0x2);
            if ((buttons & 0x100) && (n = TBL16(0x494 + (WDH(0x1976FA) + WDH(0x1976FE)) * 2)) >= 2) {
                WD(0x197822) = ((s8)WD(0x197822) + 1) % n;
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                WA(0x1627AE) = 1;
            } else if (buttons & 0x200) {
                menuControlVariables->currentState = 0xD;
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
        }
        break;

    case 13:
        WA(0x162835) = 1;
        WA(0x162837) = 1;
        WA(0x162839) = 1;
        WA(0x16283A) = 1;
        fn_2_72054(0, 0x12);
        WAH(0x162600) = 0x10;
        menuControlVariables->currentState = 0xE;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264B) = 1;
            WA(0x16264C) = 1;
            WAH(0x162600) = 0x10;
            menuControlVariables->currentState = 4;
        }
        break;

    case 15:
        menuControlVariables->currentState = 0xC;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            fn_80062948();
            changeScene(3, 6);
            menuControlVariables->currentState = 0x11;
        }
        break;

    case 17:
        if (lbl_8037169C[0x13] != 0) {
            hugeAnimStruct._307A = 0;
            WA(0x162992) = 1;
            lbl_2_bss_1A8230[0x32A86] = 1;
            menuControlVariables->currentState = 0x12;
        }
        break;

    case 18:
        WD(0x1972BC) = 1;
        fn_2_4E7EC();
        resetGameStadiumStateOnExit();
        maybeLoadsGameSoundFiles();
        fn_800ACFB0(audioFileDescriptors.files[4]);
        fn_80035B50(10);
        if (screenTextArray.textBanks[2] != NULL) {
            fn_800ACFB0(screenTextArray.textBanks[2]);
            screenTextArray.textBanks[2] = NULL;
        }
        lbl_2_bss_1A823C[0x34] = 0;
        changeScreenVariables(5);
        break;

    case 19:
        d = insertSceneTask(fn_2_535B0, 2);
        *((u8 *)d + 0x28) = 0;
        item->state = 0;
        menuControlVariables->currentState = 0x14;
        break;

    case 20:
        if (item->state == 1) {
            menuControlVariables->currentState = 0xC;
        }
        break;
    }

    if (hugeAnimStruct._307A == 2) {
        if (lbl_2_bss_1A8248->_44F2 != 4) {
            fn_2_68E68();
        }
        fn_2_47FF8();
        if (lbl_2_bss_1A8248->_44F2 != 4) {
            fn_2_47CFC();
        }
    }
    GXSetZCompLoc(0);
}
