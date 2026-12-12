#define SQRT2_LINKAGE static
#include "menus/text_65E50.h"
#include "text/text.h"
#include "menus/records_work.h"
#include "musyx/musyx.h"
#include "HugeAnimStruct.h"

#define REC_TIMER(rec) (*(s16 *)(rec)->unk6)

typedef struct CharacterStatus {
    u8 _0000[0xCF18];
    u8 characterFlags[NUM_CHOOSABLE_CHARACTERS];
} CharacterStatus;

// Local prototypes for symbols owned by other units.
s16 fn_2_53BC8(void *arg0);
SND_VOICEID fn_80062890(int index);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);

extern u8 *lbl_2_bss_1A8248;
extern E(u8, CHAR_ID) lbl_800E869C[32];
extern CharacterStatus lbl_80354768;
extern s16 lbl_2_data_2E80[][3];

static inline void clearRecFlag2(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags &= ~UI_FLAG_VISIBLE;
}

static inline void setRecFlag2(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags |= UI_FLAG_VISIBLE;
}

static inline void stepRecObjectState(TextScene *scene, TextHandleRec *rec) {
    TextGraphicsObject *obj;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        ((UIRecord *)obj)->playMode = UI_PLAY_FORWARD;
        rec->state = 0x25;
        break;
    case 5:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        ((UIRecord *)obj)->playMode = UI_PLAY_BACKWARD;
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            ((UIRecord *)obj)->playMode = UI_PLAY_STOP;
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

static inline void setRecFrame(TextScene *scene, TextHandleRec *rec, u32 value) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    ((UIRecord *)entry->object)->frame = value;
}

static inline void setRecPlayMode(TextScene *scene, TextHandleRec *rec, u8 value) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    ((UIRecord *)entry->object)->playMode = value;
}

static inline void syncRecFlag2ByWork(TextScene *scene, TextHandleRec *rec, BOOL invert) {
    s16 work = lbl_2_bss_1A824C->_197730;

    if (work == 2 || work == 5) {
        if (invert) {
            clearRecFlag2(scene, rec);
        } else {
            setRecFlag2(scene, rec);
        }
    } else {
        if (invert) {
            setRecFlag2(scene, rec);
        } else {
            clearRecFlag2(scene, rec);
        }
    }
}

static inline void stepRecWorkState(TextScene *scene, TextHandleRec *rec, BOOL invert) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        syncRecFlag2ByWork(scene, rec, invert);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 8:
    case 0x1E:
    case 0x21:
        REC_TIMER(rec) = 1;
        rec->state++;
        break;
    case 9:
    case 0x1F:
    case 0x22:
        if (REC_TIMER(rec)-- <= 0) {
            syncRecFlag2ByWork(scene, rec, invert);
            rec->state = 0x25;
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline void loadIconFromWork(TextScene *scene, TextHandleRec *rec) {
    s16 work = lbl_2_bss_1A824C->_197730;

    load_Icon(scene, rec->handle, 1, 0x41, work);
}

// Upper halfword of the object's +0x5C word (the level).
static inline u32 recObjectLevel(TextScene *scene, TextHandleRec *rec) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    return ((UIRecord *)entry->object)->frame >> 16;
}

// Shared state machine body for the record handlers that toggle flag 2.
static inline void stepRecFlag2State(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 0x25:
        break;
    }
}

// .text:0x00068308 size:0x24 mapped:0x806A739C
void fn_2_68308(void) {
    CssSlot *slot = (CssSlot *)(lbl_2_bss_1A8248 + sizeof(CssSlot) + 0x1610);

    slot->state = 0;
    slot->mode = 0;
    lbl_2_bss_1A8248[0x442F] = 0;
}

// .text:0x00068260 size:0xA8 mapped:0x806A72F4
void fn_2_68260(CssSlot *slot) {
    u8 kind = lbl_2_bss_1A8248[0x441C];
    s32 base = lbl_2_data_2E80[kind][0] * 2;
    s32 first = base - lbl_2_data_2E80[kind][2] * 2;
    s32 second = base - lbl_2_data_2E80[kind][1] * 2;
    u8 *player;

    if (slot->index == 0 && (player = hugeAnimStruct.pool[0]) != NULL) {
        if (*(s16 *)(player + 0x68) == first || *(s16 *)(player + 0x68) == second) {
            if (kind == 5) {
                fn_80062890(1);
            } else {
                fn_80062890(0);
            }
        }
    }
}

// .text:0x00068234 size:0x2C mapped:0x806A72C8
void fn_2_68234(TextScene *scene, TextHandleRec *rec) {
    clearRecFlag2(scene, rec);
}

// .text:0x000681A0 size:0x94 mapped:0x806A7234
void fn_2_681A0(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        rec->state = 0x26;
        break;
    case 2:
        rec->state = 0x25;
        break;
    case 1:
    case 5:
    case 0x25:
        break;
    }
}

// .text:0x00067FEC size:0x1B4 mapped:0x806A7080
void fn_2_67FEC(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00067D48 size:0x2A4 mapped:0x806A6DDC
void fn_2_67D48(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 0);
        rec->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->_1976FE == rec->unkA) {
            if (recObjectLevel(scene, rec) >= 5) {
                setRecFrame(scene, rec, 5 << 16);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            }
        } else {
            if (recObjectLevel(scene, rec) == 0) {
                setRecFrame(scene, rec, 0);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            }
        }
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if (recObjectLevel(scene, rec) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 1:
        break;
    }    load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
}

// .text:0x00067B94 size:0x1B4 mapped:0x806A6C28
void fn_2_67B94(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00067780 size:0x414 mapped:0x806A6814
void fn_2_67780(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 5 << 16);
        loadIconFromWork(scene, rec);
        rec->state = 0x25;
        break;
    case 30:
        setRecFrame(scene, rec, 5 << 16);
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 0x1F;
        break;
    case 31:
        if (recObjectLevel(scene, rec) == 0) {
            loadIconFromWork(scene, rec);
            setRecFrame(scene, rec, 10 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            rec->state = 0x20;
        }
        break;
    case 32:
        if (recObjectLevel(scene, rec) <= 5) {
            setRecFrame(scene, rec, 5 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 0x26;
        }
        break;
    case 33:
        setRecFrame(scene, rec, 5 << 16);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x22;
        break;
    case 34:
        if (recObjectLevel(scene, rec) >= 0xA) {
            loadIconFromWork(scene, rec);
            setRecFrame(scene, rec, 0);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            rec->state = 0x23;
        }
        break;
    case 35:
        if (recObjectLevel(scene, rec) >= 5) {
            setRecFrame(scene, rec, 5 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 0x26;
        }
        break;
    case 8:
        loadIconFromWork(scene, rec);
        setRecFrame(scene, rec, 5 << 16);
        rec->state = 0x26;
        break;
    case 5:
        setRecFrame(scene, rec, 5 << 16);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00067588 size:0x1F8 mapped:0x806A661C
void fn_2_67588(TextScene *scene, TextHandleRec *rec) {
    stepRecWorkState(scene, rec, TRUE);
}

// .text:0x00067390 size:0x1F8 mapped:0x806A6424
void fn_2_67390(TextScene *scene, TextHandleRec *rec) {
    stepRecWorkState(scene, rec, FALSE);
}

// .text:0x000671DC size:0x1B4 mapped:0x806A6270
void fn_2_671DC(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066FC8 size:0x214 mapped:0x806A605C
void fn_2_66FC8(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 0);
        rec->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->_1976FE == rec->unkA) {
            if (recObjectLevel(scene, rec) >= 5) {
                setRecFrame(scene, rec, 5 << 16);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            }
        } else {
            if (recObjectLevel(scene, rec) == 0) {
                setRecFrame(scene, rec, 0);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            }
        }
        load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
        break;
    case 1:
    case 5:
        break;
    }
}

// .text:0x00066E14 size:0x1B4 mapped:0x806A5EA8
void fn_2_66E14(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066CC4 size:0x150 mapped:0x806A5D58
void fn_2_66CC4(TextScene *scene, TextHandleRec *rec) {
    stepRecFlag2State(scene, rec);
}

// .text:0x00066AEC size:0x1D8 mapped:0x806A5B80
void fn_2_66AEC(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)lbl_2_bss_1A8240->characters[rec->unk10]._13 > 0) {
            setRecFrame(scene, rec, 0);
        } else {
            setRecFrame(scene, rec, 1 << 16);
        }
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00066884 size:0x268 mapped:0x806A5918
void fn_2_66884(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        switch (lbl_2_bss_1A8240->_400[rec->unk10]) {
        case 3:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 0);
            break;
        case 2:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 1 << 16);
            break;
        case 1:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 2 << 16);
            break;
        case 0:
            clearRecFlag2(scene, rec);
            break;
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x0006675C size:0x128 mapped:0x806A57F0
void fn_2_6675C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 0x25:
        break;
    }
}

// .text:0x000665C0 size:0x19C mapped:0x806A5654
void fn_2_665C0(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if (lbl_2_bss_1A8240->_400[rec->unk10] == 3) {
            clearRecFlag2(scene, rec);
        } else {
            setRecFlag2(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x0006633C size:0x284 mapped:0x806A53D0
void fn_2_6633C(TextScene *scene, TextHandleRec *rec) {
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if (lbl_2_bss_1A824C->selectedCharacter == rec->unk10) {
            setRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            clearRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
        }
        rec->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->selectedCharacter == rec->unk10) {
            setRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            clearRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
        }
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
        break;
    }
}

// .text:0x00066188 size:0x1B4 mapped:0x806A521C
void fn_2_66188(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066038 size:0x150 mapped:0x806A50CC
void fn_2_66038(TextScene *scene, TextHandleRec *rec) {
    stepRecFlag2State(scene, rec);
}

// .text:0x00065E50 size:0x1E8 mapped:0x806A4EE4
void fn_2_65E50(TextScene *scene, TextHandleRec *rec) {
    CharacterStatus *status = &lbl_80354768;
    s16 state = fn_2_53BC8(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)status->characterFlags[lbl_800E869C[rec->unk10]] == 1) {
            setRecFrame(scene, rec, 0);
        } else {
            setRecFrame(scene, rec, 1 << 16);
        }
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}
