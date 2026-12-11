#include "mssbTypes.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x8004ca6c.h"
#include "Unknown/File_0x8004cc18.h"
#include "menus/text_00110.h"
#include "musyx/musyx.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"

// 0x8004A328-0x8004ABD8: the memory-card message box, with its .data table
// (docs/splits.md, 2026-12-04 round 3).

/* The object a message box is opened for (cardCheck, or a menu's own copy);
 * only the fields this unit touches are named. */
typedef struct MessageBoxOwner {
    /* 0x00 */ u8 _00[3];
    /* 0x03 */ u8 port;         // controller port that answers the box
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 _05[0x3E - 0x05];
    /* 0x3E */ u8 unk3E;        // 1 while a box is open; fn_8004A328 sets 2 when it is 0
    /* 0x3F */ u8 msgId;        // index into lbl_800FB5C0
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 _42[2];
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 result;
    /* 0x46 */ u8 unk46;
    /* 0x47 */ u8 unk47;
    /* 0x48 */ u8 unk48;
    /* 0x49 */ u8 unk49;        // a style-10 message is on screen
    /* 0x4A */ u16 unk4A;       // its text id
    /* 0x4C */ u8 style;        // copy of the open entry for the box task
    /* 0x4D */ u8 unk4D;
    /* 0x4E */ u8 unk4E;
    /* 0x4F */ u8 unk4F;
    /* 0x50 */ u16 textId;
    /* 0x52 */ u8 _52[0x5C - 0x52];
} MessageBoxOwner; // size 0x5C

/* One message: its text, the kind of box (selects the task) and how it is drawn. */
typedef struct MessageBoxEntry {
    /* 0x00 */ u16 textId;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 style;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
} MessageBoxEntry; // size 0x6

/* The box tasks are drawing-script nodes; the header matches DrawingSceneStruct. */
typedef struct MessageBoxTask {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ DrawingSceneStruct* prev;
    /* 0x08 */ DrawingSceneStruct* next;
    /* 0x0C */ DrawingSceneStruct* parent;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ MessageBoxOwner* owner;
    /* 0x18 */ u8 step;
    /* 0x19 */ u8 timer;
    /* 0x1A */ u8 result;
    /* 0x1B */ u8 unk1B;
} MessageBoxTask;

extern MessageBoxOwner cardCheck;
extern Unk803C5F74 lbl_803C5F74;
extern u8 lbl_800EFBA4[0x10];
extern Text00110Ctl* menuControlVariables;

void fn_8004CA14(s32 bankIndex, s32 stringIndex);
void fn_8004D0F0(void);
void fn_8004A5B8(void);
void fn_8004A7D0(void);
void fn_8004A9E0(void);

MessageBoxEntry lbl_800FB5C0[78] = {
    { 168, 3, 10, 0, 0 },
    { 169, 1, 5, 0, 1 },
    { 170, 1, 4, 1, 0 },
    { 171, 2, 7, 0, 0 },
    { 172, 2, 7, 0, 0 },
    { 173, 1, 5, 0, 0 },
    { 174, 1, 5, 0, 0 },
    { 175, 2, 7, 0, 0 },
    { 176, 3, 10, 0, 0 },
    { 177, 1, 4, 0, 1 },
    { 178, 1, 4, 0, 1 },
    { 179, 1, 4, 0, 0 },
    { 180, 3, 10, 0, 0 },
    { 181, 2, 7, 0, 0 },
    { 182, 1, 6, 0, 0 },
    { 183, 1, 6, 0, 0 },
    { 184, 3, 10, 0, 0 },
    { 185, 1, 4, 0, 1 },
    { 186, 1, 4, 0, 0 },
    { 187, 1, 5, 0, 1 },
    { 188, 1, 5, 0, 1 },
    { 189, 1, 5, 0, 1 },
    { 190, 3, 10, 0, 0 },
    { 191, 1, 4, 0, 1 },
    { 192, 2, 7, 0, 0 },
    { 193, 1, 2, 0, 0 },
    { 194, 1, 2, 0, 0 },
    { 195, 1, 4, 0, 0 },
    { 196, 1, 4, 0, 0 },
    { 197, 1, 4, 0, 0 },
    { 198, 1, 4, 0, 0 },
    { 199, 1, 0, 0, 0 },
    { 200, 2, 7, 0, 0 },
    { 201, 2, 7, 0, 0 },
    { 202, 3, 10, 0, 0 },
    { 203, 1, 4, 0, 0 },
    { 204, 1, 4, 0, 0 },
    { 205, 2, 7, 0, 0 },
    { 206, 1, 4, 0, 0 },
    { 207, 1, 4, 0, 0 },
    { 208, 3, 10, 0, 0 },
    { 209, 1, 4, 1, 0 },
    { 210, 1, 4, 0, 1 },
    { 211, 1, 4, 0, 1 },
    { 212, 3, 10, 0, 0 },
    { 213, 2, 7, 0, 0 },
    { 214, 1, 4, 1, 0 },
    { 215, 1, 4, 1, 0 },
    { 216, 1, 4, 0, 1 },
    { 217, 1, 4, 0, 1 },
    { 218, 3, 10, 0, 0 },
    { 219, 2, 7, 0, 0 },
    { 220, 1, 4, 0, 0 },
    { 221, 1, 4, 0, 0 },
    { 222, 2, 7, 0, 0 },
    { 223, 2, 7, 0, 0 },
    { 224, 2, 7, 0, 0 },
    { 225, 1, 4, 0, 0 },
    { 226, 3, 10, 0, 0 },
    { 227, 2, 7, 0, 0 },
    { 228, 2, 7, 0, 0 },
    { 229, 2, 7, 0, 0 },
    { 230, 2, 7, 0, 0 },
    { 231, 1, 6, 0, 1 },
    { 232, 1, 6, 0, 1 },
    { 233, 1, 5, 0, 1 },
    { 234, 1, 5, 0, 1 },
    { 235, 1, 5, 0, 1 },
    { 236, 1, 5, 0, 1 },
    { 237, 1, 5, 0, 1 },
    { 238, 1, 5, 0, 1 },
    { 239, 1, 5, 0, 1 },
    { 240, 1, 5, 0, 1 },
    { 0, 1, 4, 0, 0 },
    { 446, 1, 2, 0, 0 },
    { 447, 2, 7, 0, 0 },
    { 448, 2, 7, 0, 0 },
    { 168, 3, 10, 0, 0 },
};

BOOL fn_8004A328(MessageBoxOwner* owner) {
    if (owner->unk3E != 0) {
        return FALSE;
    }
    owner->unk3E = 2;
    return TRUE;
}

BOOL fn_8004A34C(MessageBoxOwner* owner, u8 arg1, u8 msgId, u8 arg3, u8 arg4) {
    MessageBoxTask* task = NULL;

    owner->msgId = msgId;
    owner->unk40 = arg1;
    owner->unk41 = arg3;
    owner->unk3E = 1;
    if (lbl_800FB5C0[msgId].style == 10) {
        if (cardCheck.unk49 != 0) {
            if (cardCheck.unk48 != 0) {
                fn_8004CC18();
                cardCheck.unk48 = 0;
                cardCheck.unk49 = 0;
            } else if (cardCheck.unk4A != lbl_800FB5C0[msgId].textId) {
                cardCheck.unk4A = lbl_800FB5C0[msgId].textId;
                fn_8004CA14(0, lbl_800FB5C0[msgId].textId);
            }
        } else {
            fn_8004CC4C(lbl_800FB5C0[msgId].style, 1, lbl_800FB5C0[msgId].unk4, arg4, lbl_800FB5C0[msgId].textId);
            if (lbl_800FB5C0[msgId].unk5 != 0) {
                lbl_803C5F74.unk1E = 1;
            }
            insertSceneTask(fn_8004D0F0, 0x3000);
            cardCheck.unk48 = 0;
            cardCheck.unk49 = 1;
            cardCheck.unk4A = lbl_800FB5C0[msgId].textId;
        }
    } else {
        if (cardCheck.unk49 != 0) {
            fn_8004CC18();
            cardCheck.unk49 = 0;
            cardCheck.unk48 = 0;
        }
        cardCheck.style = lbl_800FB5C0[msgId].style;
        cardCheck.textId = lbl_800FB5C0[msgId].textId;
        cardCheck.unk4E = lbl_800FB5C0[msgId].unk4;
        cardCheck.unk4F = lbl_800FB5C0[msgId].unk5;
        cardCheck.unk4D = arg4;
        cardCheck.result = 0;
        switch (lbl_800FB5C0[msgId].type) {
        case 0:
            task = (MessageBoxTask*)insertSceneTask(fn_8004A9E0, 0x8000);
            task->unk1B = 1;
            break;
        case 1:
            task = (MessageBoxTask*)insertSceneTask(fn_8004A7D0, 0x8000);
            task->unk1B = 1;
            break;
        case 2:
            task = (MessageBoxTask*)insertSceneTask(fn_8004A5B8, 0x8000);
            task->unk1B = 1;
            break;
        case 3:
            task = (MessageBoxTask*)insertSceneTask(fn_8004A7D0, 1);
            task->unk1B = 0;
            break;
        }
    }
    if (task != NULL) {
        task->owner = owner;
        task->step = 0;
        task->owner->unk04 = 0;
    }
    return TRUE;
}

void fn_8004A5B8(void) {
    MessageBoxTask* task = (MessageBoxTask*)currentDrawingItem;
    u16 input;

    input = g_PadInput[task->owner->port].trg & INPUT_BUTTON_A;
    menuControlVariables->flags10 |= 1 << task->owner->port;
    switch (task->step) {
    case 0:
        cardCheck.unk44 = 0;
        cardCheck.result = 0;
        cardCheck.unk46 = 0;
        task->step++;
        break;
    case 1:
        fn_8004CC4C(cardCheck.style, 1, cardCheck.unk4E, cardCheck.unk4D, cardCheck.textId);
        if (cardCheck.unk4F != 0) {
            lbl_803C5F74.unk1E = 1;
        }
        insertSceneTask(fn_8004D0F0, 0x3000);
        task->step = 3;
        break;
    case 2:
        task->step = 3;
        task->result = 0;
        break;
    case 3:
        if (cardCheck.unk46 != 0) {
            fn_8004CC18();
            cardCheck.unk46 = 0;
            task->result = 0;
            task->step = 5;
            break;
        }
        switch (exitMenu(input)) {
        case 0:
            task->result = 0;
            break;
        case 1:
            set803c5f77();
            break;
        case 3:
            task->result = 2;
            task->step = 5;
            break;
        case 2:
            set803c5f77();
            break;
        case 4:
            task->result = 2;
            task->step = 5;
            break;
        }
        break;
    case 4:
        task->timer = 15;
        task->step++;
        break;
    case 5:
        cardCheck.unk44 = 1;
        cardCheck.result = task->result;
        removeCurrentDrawingItem();
        task->unk1B = 0;
        task->step = 0;
        break;
    }
}

void fn_8004A7D0(void) {
    MessageBoxTask* task = (MessageBoxTask*)currentDrawingItem;
    u16 input;

    input = g_PadInput[task->owner->port].trg;
    menuControlVariables->flags10 |= 1 << task->owner->port;
    switch (task->step) {
    case 0:
        cardCheck.unk44 = 0;
        cardCheck.result = 0;
        cardCheck.unk46 = 0;
        task->step++;
        break;
    case 1:
        fn_8004CC4C(cardCheck.style, 1, cardCheck.unk4E, cardCheck.unk4D, cardCheck.textId);
        if (cardCheck.unk4F != 0) {
            lbl_803C5F74.unk1E = 1;
        }
        insertSceneTask(fn_8004D0F0, 0x3000);
        task->step++;
        break;
    case 2:
        if (cardCheck.unk46 != 0) {
            fn_8004CC18();
            cardCheck.unk46 = 0;
            task->result = 0;
            task->step = 3;
            break;
        }
        switch (exitMenu(input)) {
        case 0:
            task->result = 0;
            break;
        case 1:
            set803c5f77();
            break;
        case 3:
            task->result = 2;
            task->step = 5;
            break;
        case 2:
            set803c5f77();
            break;
        case 4:
            task->result = 4;
            task->step = 5;
            break;
        }
        break;
    case 3:
        task->step = 4;
        break;
    case 4:
        task->timer = 100;
        task->step++;
        break;
    case 5:
        cardCheck.unk44 = 1;
        cardCheck.result = task->result;
        removeCurrentDrawingItem();
        task->unk1B = 0;
        task->step = 0;
        break;
    }
}

void fn_8004A9E0(void) {
    MessageBoxTask* task = (MessageBoxTask*)currentDrawingItem;
    u16 input;

    input = g_PadInput[task->owner->port].trg;
    menuControlVariables->flags10 |= 1 << task->owner->port;
    switch (task->step) {
    case 0:
        task->timer = 15;
        task->step++;
        break;
    case 1:
        fn_8004CC4C(cardCheck.style, 1, cardCheck.unk4E, cardCheck.unk4D, cardCheck.textId);
        if (cardCheck.unk4F != 0) {
            lbl_803C5F74.unk1E = 1;
        }
        insertSceneTask(fn_8004D0F0, 0x3000);
        task->step++;
        break;
    case 2:
        if (task->timer != 0) {
            task->timer--;
        } else {
            task->result = 0;
            task->step = 3;
        }
        break;
    case 3:
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, SND_STUDIO_DEFAULT);
            task->step++;
            task->result = 1;
        } else if (input & INPUT_BUTTON_B) {
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, SND_STUDIO_DEFAULT);
            task->step++;
            task->result = 4;
        }
        break;
    case 4:
        task->timer = 15;
        task->step++;
        break;
    case 5:
        if (task->timer != 0) {
            task->timer--;
        } else {
            currentDrawingItem->currentDrawingItem->state = task->result;
            removeCurrentDrawingItem();
        }
        break;
    }
}
