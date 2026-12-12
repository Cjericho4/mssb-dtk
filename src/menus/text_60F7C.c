#include "menus/text_60F7C.h"
#include "text/text.h"
#include "menus/records_work.h"
#include "static/UnknownHomes_Static.h"
#include "Unknown/File_0x80034e20.h"

s16 fn_2_53BC8(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);

extern u8 lbl_2_bss_33FBF0[];
extern E(u8, CHAR_ID) lbl_800E869C[32];
u8 fn_8006C100(s16 value);

static inline TextGraphicsObject *nodeOf(TextScene *scene, TextHandleRec *rec) {
    return graphicsRelatedArray[scene->firstHandle + rec->handle].object;
}

static inline void nodeSetFlag2(TextGraphicsObject *node) {
    node->flags |= UI_FLAG_VISIBLE;
}

static inline void nodeClearFlag2(TextGraphicsObject *node) {
    node->flags &= ~UI_FLAG_VISIBLE;
}

static inline void nodeSetByte68(TextGraphicsObject *node, u8 value) {
    ((UIRecord *)node)->playMode = value;
}

static inline void nodeSetW5C(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

static inline u32 nodeW5C(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline s16 *recTimer(TextHandleRec *rec) {
    return (s16 *)rec->unk6;
}

// .text:0x00063570 size:0x134 mapped:0x806A2604
void fn_2_63570(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetFlag2(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 0x11:
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        if ((*recTimer(rec))-- <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline s32 selectedScore(TextHandleRec *rec) {
    return lbl_2_bss_1A824C->rankings.groups[lbl_2_bss_1A824C->selectedGroup][rec->unkA].value;
}

static inline void drawRankingDigit(TextScene *scene, TextHandleRec *rec) {
    // The ten rows each have four digit descriptors with unk10 from 0 to 3.
    s32 digit;

    if (*(s16 *)rec->unkC == 6) {
        switch (rec->unk10) {
        case 0:
            digit = (lbl_2_bss_1A824C->rankings.overall[rec->unkA].value / 1000) % 10;
            break;
        case 1:
            digit = (lbl_2_bss_1A824C->rankings.overall[rec->unkA].value / 100) % 10;
            break;
        case 2:
            digit = (lbl_2_bss_1A824C->rankings.overall[rec->unkA].value / 10) % 10;
            break;
        case 3:
            digit = lbl_2_bss_1A824C->rankings.overall[rec->unkA].value % 10;
            break;
        }
    } else {
        switch (rec->unk10) {
        case 0:
            digit = (selectedScore(rec) / 1000) % 10;
            break;
        case 1:
            digit = (selectedScore(rec) / 100) % 10;
            break;
        case 2:
            digit = (selectedScore(rec) / 10) % 10;
            break;
        case 3:
            digit = selectedScore(rec) % 10;
            break;
        }
    }
    load_Icon(scene, rec->handle, 1, 0x16, digit);
}

// .text:0x00062D18 size:0x858 mapped:0x806A1DAC
void fn_2_62D18(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetW5C(nodeOf(scene, rec), 0);
        nodeSetFlag2(nodeOf(scene, rec));
        drawRankingDigit(scene, rec);
        nodeSetByte68(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x11:
        nodeSetFlag2(nodeOf(scene, rec));
        drawRankingDigit(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline s32 selectedScoreDetail(TextHandleRec *rec) {
    return lbl_2_bss_1A824C->rankings.groups[lbl_2_bss_1A824C->selectedGroup][rec->unkA]._4;
}

// .text:0x00062A38 size:0x2E0 mapped:0x806A1ACC
void fn_2_62A38(TextScene *scene, TextHandleRec *rec) {
    s32 value;
    s32 hundreds;
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (lbl_2_bss_1A824C->selectedGroup == 0) {
            nodeSetW5C(nodeOf(scene, rec), 0);
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_FORWARD);
            hundreds = (selectedScoreDetail(rec) / 100) % 10;
            value = selectedScoreDetail(rec);
            load_Icon(scene, rec->handle, 3, 6, value % 10);
            load_Icon(scene, rec->handle, 4, 6, (value / 10) % 10);
            load_Icon(scene, rec->handle, 5, 6, hundreds);
        } else {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline void updateGroupSixIndicator(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (lbl_2_bss_1A824C->selectedGroup == 6 && settings->_12 <= 1) {
            nodeClearFlag2(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            if (lbl_2_bss_1A824C->selectedGroup == 6) {
                nodeSetW5C(nodeOf(scene, rec), 0);
                nodeSetFlag2(nodeOf(scene, rec));
                nodeSetByte68(nodeOf(scene, rec), UI_PLAY_FORWARD);
            } else {
                nodeClearFlag2(nodeOf(scene, rec));
            }
            rec->state = 0x25;
        }
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x000627F4 size:0x244 mapped:0x806A1888
void fn_2_627F4(TextScene *scene, TextHandleRec *rec) {
    updateGroupSixIndicator(scene, rec);
}

// .text:0x000625B0 size:0x244 mapped:0x806A1644
void fn_2_625B0(TextScene *scene, TextHandleRec *rec) {
    updateGroupSixIndicator(scene, rec);
}

// .text:0x000623AC size:0x204 mapped:0x806A1440
void fn_2_623AC(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (lbl_2_bss_1A824C->selectedGroup == 6 && settings->_12 <= 1) {
            nodeClearFlag2(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            if (lbl_2_bss_1A824C->selectedGroup == 6) {
                nodeSetW5C(nodeOf(scene, rec), fn_8006C100(selectedScore(rec)) << 16);
                nodeSetFlag2(nodeOf(scene, rec));
            } else {
                nodeClearFlag2(nodeOf(scene, rec));
            }
            rec->state = 0x25;
        }
        break;
    case 5:
        *recTimer(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        if ((*recTimer(rec))-- <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00062110 size:0x29C mapped:0x806A11A4
void fn_2_62110(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (lbl_2_bss_1A824C->selectedGroup == 5 && settings->_12 == 0) {
            nodeSetW5C(nodeOf(scene, rec), 0);
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else if (lbl_2_bss_1A824C->selectedGroup == 6 && settings->_12 <= 1) {
            nodeSetW5C(nodeOf(scene, rec), 0);
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        nodeSetW5C(nodeOf(scene, rec), 10 << 16);
        nodeSetByte68(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00061F5C size:0x1B4 mapped:0x806A0FF0
void fn_2_61F5C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeSetFlag2(nodeOf(scene, rec));
        nodeSetByte68(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061D90 size:0x1CC mapped:0x806A0E24
void fn_2_61D90(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x5F, rec->unkA);
        nodeSetFlag2(nodeOf(scene, rec));
        nodeSetByte68(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061B6C size:0x224 mapped:0x806A0C00
void fn_2_61B6C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if (lbl_2_bss_33FBF0[rec->unkA] == 1) {
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), 1);
            rec->state = 0x25;
        } else {
            nodeClearFlag2(nodeOf(scene, rec));
            rec->state = 0x25;
        }
        break;
    case 5:
        if (lbl_2_bss_33FBF0[rec->unkA] == 1) {
            nodeSetByte68(nodeOf(scene, rec), 4);
            rec->state = 6;
        } else {
            rec->state = 7;
        }
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061948 size:0x224 mapped:0x806A09DC
void fn_2_61948(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if (lbl_2_bss_33FBF0[rec->unkA] == 1) {
            nodeClearFlag2(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), 1);
            rec->state = 0x25;
        }
        break;
    case 5:
        if (lbl_2_bss_33FBF0[rec->unkA] == 1) {
            rec->state = 7;
        } else {
            nodeSetByte68(nodeOf(scene, rec), 4);
            rec->state = 6;
        }
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061794 size:0x1B4 mapped:0x806A0828
void fn_2_61794(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeSetFlag2(nodeOf(scene, rec));
        nodeSetByte68(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetByte68(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeW5C(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetByte68(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeClearFlag2(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061644 size:0x150 mapped:0x806A06D8
void fn_2_61644(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeSetFlag2(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = *recTimer(rec);
        *recTimer(rec) = timer - 1;
        if (timer <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00061468 size:0x1DC mapped:0x806A04FC
void fn_2_61468(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)lbl_2_bss_1A8244->starUnlocked[lbl_800E869C[rec->unk10]] == 1) {
            nodeSetW5C(nodeOf(scene, rec), 0);
        } else {
            nodeSetW5C(nodeOf(scene, rec), 0x10000);
        }
        nodeSetFlag2(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = *recTimer(rec);
        *recTimer(rec) = timer - 1;
        if (timer <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x000612A8 size:0x1C0 mapped:0x806A033C
void fn_2_612A8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if ((s32)lbl_2_bss_1A8244->starUnlocked[lbl_800E869C[rec->unk10]] == 1) {
            nodeSetFlag2(nodeOf(scene, rec));
            nodeSetByte68(nodeOf(scene, rec), 1);
        } else {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = *recTimer(rec);
        *recTimer(rec) = timer - 1;
        if (timer <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00061104 size:0x1A4 mapped:0x806A0198
void fn_2_61104(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if ((s32)lbl_2_bss_1A8244->starUnlocked[lbl_800E869C[rec->unk10]] == 1) {
            nodeClearFlag2(nodeOf(scene, rec));
        } else {
            nodeSetFlag2(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = *recTimer(rec);
        *recTimer(rec) = timer - 1;
        if (timer <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00060F7C size:0x188 mapped:0x806A0010
void fn_2_60F7C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeClearFlag2(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeSetW5C(nodeOf(scene, rec), 0);
        nodeSetFlag2(nodeOf(scene, rec));
        nodeSetByte68(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        *recTimer(rec) = 0xA;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = *recTimer(rec);
        *recTimer(rec) = timer - 1;
        if (timer <= 0) {
            nodeClearFlag2(nodeOf(scene, rec));
        }
        break;
    }
    }
}
