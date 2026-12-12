#define SQRT2_LINKAGE static
#include "menus/text_636A4.h"
#include "text/text.h"
#include "menus/records_work.h"
#include "Unknown/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"

#define REC_TIMER(rec) (*(s16 *)(rec)->unk6)
#define REC_OBJECT(scene, rec) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (rec)->handle].object)

typedef struct TextFadeRecord {
    TextHandleRec base;
    s16 fade;
    s16 channel;
} TextFadeRecord;

// Local prototypes for symbols owned by other units.
s16 fn_2_53BC8(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);

typedef struct CharacterStatus {
    u8 _0000[0xCF18];
    u8 characterFlags[NUM_CHOOSABLE_CHARACTERS];
} CharacterStatus;

extern E(u8, CHAR_ID) lbl_800E869C[32];
extern CharacterStatus lbl_80354768;
extern s16 lbl_2_data_20C38[];
extern s16 lbl_2_data_20C58[];

static inline void hideRec(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags &= ~UI_FLAG_VISIBLE;
}

static inline void showRec(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags |= UI_FLAG_VISIBLE;
}

static inline void setRecFrame(TextScene *scene, TextHandleRec *rec, u32 value) {
    REC_OBJECT(scene, rec)->frame = value;
}

static inline void setRecPlayMode(TextScene *scene, TextHandleRec *rec, u8 value) {
    REC_OBJECT(scene, rec)->playMode = value;
}

static inline void tickRecTimer(TextScene *scene, TextHandleRec *rec) {
    if (REC_TIMER(rec)-- <= 0) {
        hideRec(scene, rec);
    }
}

static inline void setRecRank(TextScene *scene, TextHandleRec *rec) {
    s32 index;

    if (*(s16 *)rec->unkC == 6) {
        index = lbl_2_bss_1A824C->rankings.overall[rec->unkA].index;
    } else {
        index = lbl_2_bss_1A824C->rankings.groups[lbl_2_bss_1A824C->selectedGroup][rec->unkA].index;
    }
    setRecFrame(scene, rec, (u32)index << 16);
}

static inline void stepRecSettingsLevel(TextScene *scene, TextHandleRec *rec, GameInitVariables *settings) {
    if (*(s16 *)rec->unkC == 6) {
        setRecFrame(scene, rec, 6 << 16);
    } else {
        if (lbl_2_bss_1A824C->selectedGroup == 5 && settings->_12 == 0) {
            hideRec(scene, rec);
            rec->state = 0x25;
            return;
        }
        if (lbl_2_bss_1A824C->selectedGroup == 6 && settings->_12 <= 1) {
            hideRec(scene, rec);
            rec->state = 0x25;
            return;
        }
        setRecFrame(scene, rec, (u32)lbl_2_data_20C38[lbl_2_bss_1A824C->selectedGroup] << 16);
    }
    showRec(scene, rec);
    rec->state = 0x25;
}

// Reset playback after making the record visible.
static inline void stepRecLevelObjStateFlagFirst(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        showRec(scene, rec);
        setRecFrame(scene, rec, 0);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// Start playback from the record's existing frame.
static inline void stepRecObjState(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// Flag-only record: case 5 clears the object's +0x68 byte, case 6 clears flag 2 and moves to 7.
static inline void stepRecFlagOnlyState(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        hideRec(scene, rec);
        rec->state = 7;
        break;
    case 0x25:
        break;
    }
}

static inline void syncRecFlag2(TextScene *scene, TextHandleRec *rec) {
    if (lbl_2_bss_1A824C->selectedCharacter == rec->unk10) {
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
    } else {
        hideRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_STOP);
    }
}

// Level-word body shared by fn_2_636A4, fn_2_63BEC, fn_2_63F58, fn_2_64128 and fn_2_64C50.
static inline void stepRecObjLevelState(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00065C84 size:0x1CC mapped:0x806A4D18
void fn_2_65C84(TextScene *scene, TextHandleRec *rec) {
    CharacterStatus *status = &lbl_80354768;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if ((s32)status->characterFlags[lbl_800E869C[rec->unk10]] == 1) {
            showRec(scene, rec);
            setRecFrame(scene, rec, 3 << 16);
        } else {
            hideRec(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00065A00 size:0x284 mapped:0x806A4A94
void fn_2_65A00(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    s16 *timer;
    s16 prev;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        syncRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 0x25:
        syncRecFlag2(scene, rec);
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        timer = (s16 *)((u8 *)rec + 0x6);
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            hideRec(scene, rec);
        }
        break;
    }
}

// .text:0x00065850 size:0x1B0 mapped:0x806A48E4
void fn_2_65850(TextScene *scene, TextHandleRec *rec) {
    CharacterStatus *status = &lbl_80354768;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if ((s32)status->characterFlags[lbl_800E869C[rec->unk10]] != 0) {
            hideRec(scene, rec);
        } else {
            showRec(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00065648 size:0x208 mapped:0x806A46DC
void fn_2_65648(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) >= 0x78) {
            ((UIRecord *)obj)->frame = 0xD0000;
        }
        break;
    case 5:
        setRecFrame(scene, rec, 0xC0000);
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    }
}

// .text:0x000653D4 size:0x274 mapped:0x806A4468
void fn_2_653D4(TextScene *scene, TextHandleRec *rec) {
    TextFadeRecord *fadeRecord = (TextFadeRecord *)rec;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        fadeRecord->fade = 0;
        fadeRecord->channel = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, rec->unk10, 2, 0x217, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(fadeRecord->channel, 2, lbl_2_bss_1A824C->selectedCharacter + 0x217);
        REC_TIMER(rec) = 8;
        rec->state = 3;
        break;
    case 3:
        if (REC_TIMER(rec)-- <= 0) {
            showRec(scene, rec);
            rec->state = 4;
        }
        break;
    case 4:
        fadeRecord->fade += (0xFF - fadeRecord->fade) / 4;
        fadeRecord->fade++;
        if (fadeRecord->fade > 0xFF) {
            fadeRecord->fade = 0xFF;
        }
        if (fadeRecord->fade >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        hideRec(scene, rec);
        rec->state = 6;
        break;
    case 6:
        fadeRecord->fade += -fadeRecord->fade / 4;
        fadeRecord->fade--;
        if (fadeRecord->fade < 0) {
            fadeRecord->fade = 0;
        }
        break;
    case 1:
        break;
    }
    REC_OBJECT(scene, rec)->rgba = fadeRecord->fade | (REC_OBJECT(scene, rec)->rgba & 0xFFFFFF00);
}

// .text:0x00065258 size:0x17C mapped:0x806A42EC
void fn_2_65258(TextScene *scene, TextHandleRec *rec) {
    stepRecFlagOnlyState(scene, rec);
}

// .text:0x000650A4 size:0x1B4 mapped:0x806A4138
void fn_2_650A4(TextScene *scene, TextHandleRec *rec) {
    stepRecObjState(scene, rec);
}

// .text:0x00064E20 size:0x284 mapped:0x806A3EB4
void fn_2_64E20(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 frame;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        frame = lbl_2_data_20C58[rec->unkA];
        if (rec->unkA == 5 && settings->_12 == 0) {
            frame = 7;
        } else if (rec->unkA == 6 && settings->_12 <= 1) {
            frame = 7;
        }
        load_Icon(scene, rec->handle, 1, 0x1D, frame);
        showRec(scene, rec);
        if (lbl_2_bss_1A824C->selectedGroup == rec->unkA) {
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        }
        rec->state = 0x25;
        break;
    case 0x11:
        if (lbl_2_bss_1A824C->selectedGroup == rec->unkA) {
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        }
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((REC_OBJECT(scene, rec)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00064C50 size:0x1D0 mapped:0x806A3CE4
void fn_2_64C50(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x000648CC size:0x384 mapped:0x806A3960
void fn_2_648CC(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        stepRecSettingsLevel(scene, rec, settings);
        break;
    case 0x11:
        stepRecSettingsLevel(scene, rec, settings);
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x000646FC size:0x1D0 mapped:0x806A3790
void fn_2_646FC(TextScene *scene, TextHandleRec *rec) {
    stepRecLevelObjStateFlagFirst(scene, rec);
}

// .text:0x0006452C size:0x1D0 mapped:0x806A35C0
void fn_2_6452C(TextScene *scene, TextHandleRec *rec) {
    stepRecLevelObjStateFlagFirst(scene, rec);
}

// .text:0x000642F8 size:0x234 mapped:0x806A338C
void fn_2_642F8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        showRec(scene, rec);
        setRecRank(scene, rec);
        rec->state = 0x25;
        break;
    case 0x11:
        setRecRank(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00064128 size:0x1D0 mapped:0x806A31BC
void fn_2_64128(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063F58 size:0x1D0 mapped:0x806A2FEC
void fn_2_63F58(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063DBC size:0x19C mapped:0x806A2E50
void fn_2_63DBC(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    s16 *timer;
    s16 prev;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x11:
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        timer = (s16 *)((u8 *)rec + 0x6);
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00063BEC size:0x1D0 mapped:0x806A2C80
void fn_2_63BEC(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063A64 size:0x188 mapped:0x806A2AF8
void fn_2_63A64(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x19;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00063874 size:0x1F0 mapped:0x806A2908
void fn_2_63874(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRec(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        load_Icon(scene, rec->handle, 1, 0x12, rec->unkA);
        showRec(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        hideRec(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x000636A4 size:0x1D0 mapped:0x806A2738
void fn_2_636A4(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}
