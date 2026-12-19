#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "main/frontend/menu_header.h"

// 0x800531D0-0x800542C4: fn_800531D0, fn_80053810 and initMenuHeaderScene, with the
// .data table that only initMenuHeaderScene reads (docs/splits.md, round 4).
// initMenuHeaderScene builds the menu header scene (title banner, screen icon and a
// ticker of up to ten text strings); fn_80053810 is its per-frame task and
// fn_800531D0 steps the ticker.

#define TICKER_SLOT_FREE 0xFF

// Record handles in lbl_800FEB30.
#define REC_TICKER_FRAME 9   // the ticker window, hidden when the screen has no strings
#define REC_TICKER_SCROLL 10 // 10 + i scrolls ticker string i
#define REC_TICKER_OPEN 21   // the ticker's open animation; parent of string 0's text
#define REC_TICKER_TEXT 22   // 22 + i is the text record of ticker string i
// Record 5 (layout element 0xF0) is the title: a texture, which load_Icon takes from
// frame titleFrame of element 0xEF. The ticker strings are the only font text here.

// The menu header's state; byte 0 is the current menu screen.
typedef struct MenuNumber {
    /* 0x00 */ u8 screen;            // MenuHeaderScreen, index into menuHeaderScreens
    /* 0x01 */ u8 prevScreen;        // screen as of the header's last frame
    /* 0x02 */ u8 prevUnk3;          // unk3 as of the header's last frame
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;              // set once record 0's open animation has been restarted
    /* 0x05 */ u8 closeRequest;      // set by other screens: play the header's close animation
    /* 0x06 */ u8 unk6;              // header animation: 0 idle, 1 and 2 play record 0 back/forward
    /* 0x07 */ u8 unk7;              // set once the unk6 animation has started
    /* 0x08 */ u8 label;
    /* 0x09 */ u8 prevLabel;
    /* 0x0A */ s8 textBlocks[TICKER_MAX];    // ScreenText block per ticker string, -1 = none
    /* 0x14 */ u8 tickerCount;
    /* 0x15 */ u8 tickerCurrent;
    /* 0x16 */ u8 tickerSlots[TICKER_MAX];   // ticker strings still scrolling out, TICKER_SLOT_FREE = none
    /* 0x20 */ u8 tickerState;       // 0 opening, 1 waiting, 2 scrolling
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22;
    /* 0x23 */ u8 tickerOpening;     // the ticker's open animation is playing
    /* 0x24 */ u8 closing;           // the close animation is playing
    /* 0x25 */ u8 closed;            // the close animation has finished: remove the header
    /* 0x26 */ u8 removeNow;         // set by other screens to remove the header at once
    /* 0x27 */ u8 unk27;             // set at creation: the first screen change shows label in both label records
} MenuNumber; // size 0x28

extern MenuNumber menuNumber;
extern MenuScreenInfo menuHeaderScreens[];

#define REC(node, h) ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + (h)].object)
#define REC_AT(node, base, i) ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + (base) + (i)].object)

UIRecordDescriptor lbl_800FEB30[34] = {
    { 0, 0xEC, { 0 }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xB8, { 0 }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xB8, { 0 }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE8, { 0 }, 0xFFFFFFFF, 0, 4, 0, 1, { 0 }, 1, 0 },
    { 0, 0xED, { 0 }, 0xFFFFFFFF, 0, 4, 0, 1, { 0 }, 1, 1 },
    { 0, 0xF0, { 0 }, 0xFFFFFFFF, 0, 4, 0, 1, { 0 }, 1, 2 },
    { 0, 0xEE, { 0 }, 0xFFFFFFFF, 0, 4, 0, 1, { 0 }, 1, 3 },
    { 0, 0xB7, { 0 }, 0xFFFFFFFF, 0, 4, 1, 1, { 0 }, 1, 0 },
    { 0, 0xB7, { 0 }, 0xFFFFFFFF, 0, 4, 2, 1, { 0 }, 1, 0 },
    { 0, 0xEA, { 0 }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE5, { 0 }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xE6, { 0 }, 0xFFFFFFFF, 0, 3, 10, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 21, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 11, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 12, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 13, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 14, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 15, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 16, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 17, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 18, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 19, 1, { 0 }, 1, 0 },
    { 1, 0xE4, { 0 }, 0xFFFFFFFF, 0, 3, 20, 1, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

void fn_800531D0(DrawingSceneStruct *node) {
    s32 i;
    s32 width;

    if (menuHeaderScreens[menuNumber.screen].firstString != NO_TICKER) {
        if (menuNumber.tickerState == 0) {
            for (i = 0; i < menuNumber.tickerCount; i++) {
                REC_AT(node, REC_TICKER_TEXT, i)->flags |= UI_FLAG_VISIBLE;
            }
            REC(node, REC_TICKER_FRAME)->flags |= UI_FLAG_VISIBLE;
            if ((REC(node, REC_TICKER_FRAME)->frame >> 16) == 15) {
                if (menuNumber.tickerOpening == 0) {
                    width = calculateTextBlockWidth(menuNumber.textBlocks[0]);
                    for (i = 0; i < TICKER_MAX; i++) {
                        menuNumber.tickerSlots[i] = TICKER_SLOT_FREE;
                    }
                    menuNumber.tickerCurrent = 0;
                    REC(node, REC_TICKER_SCROLL)->frame = width << 16;
                    REC(node, REC_TICKER_SCROLL)->playMode = UI_PLAY_STOP;
                    REC(node, REC_TICKER_OPEN)->frame = 0;
                    REC(node, REC_TICKER_OPEN)->flags |= UI_FLAG_VISIBLE;
                    if (menuHeaderScreens[menuNumber.screen].unkE != 0) {
                        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_FORWARD;
                        menuNumber.tickerOpening = 1;
                    } else {
                        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_STOP;
                    }
                }
                if ((REC(node, REC_TICKER_OPEN)->frame >> 16) > 15 && menuNumber.tickerOpening != 0) {
                    menuNumber.tickerState = 1;
                    menuNumber.tickerOpening = 0;
                }
            }
        } else if (menuNumber.tickerState == 1) {
            if ((REC(node, REC_TICKER_OPEN)->frame >> 16) == 0x73) {
                menuNumber.tickerState = 2;
                REC(node, REC_TICKER_SCROLL)->playMode = UI_PLAY_FORWARD;
            }
        } else if (menuNumber.tickerState == 2) {
            calculateTextBlockWidth(menuNumber.textBlocks[menuNumber.tickerCurrent]);
            width = calculateTextBlockWidth(menuNumber.textBlocks[menuNumber.tickerCurrent]);
            if ((REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->frame >> 16) > width) {
                menuNumber.tickerSlots[menuNumber.tickerCurrent] = menuNumber.tickerCurrent;
                if (++menuNumber.tickerCurrent == menuNumber.tickerCount) {
                    menuNumber.tickerCurrent = 0;
                }
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->flags |= UI_FLAG_VISIBLE;
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->frame = 0;
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->playMode = UI_PLAY_FORWARD;
            }
            for (i = 0; i < TICKER_MAX; i++) {
                if (menuNumber.tickerSlots[i] != TICKER_SLOT_FREE && (REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->frame >> 16) == 0x500) {
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->frame = 0;
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->playMode = UI_PLAY_STOP;
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->flags &= ~UI_FLAG_VISIBLE;
                }
            }
        }
    } else if (menuNumber.tickerState != 0) {
        for (i = 0; i < TICKER_MAX; i++) {
            REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
            REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
            REC_AT(node, REC_TICKER_SCROLL, i)->playMode = UI_PLAY_STOP;
        }
        REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
        REC(node, REC_TICKER_OPEN)->frame = 0;
        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_STOP;
        menuNumber.tickerState = 0;
    }
}

// Stops a forward-playing record once it reaches `frame`.
static inline u8 stopAtFrame(UIRecord *rec, s32 frame) {
    if ((s32)(rec->frame >> 16) >= frame) {
        rec->playMode = UI_PLAY_STOP;
        return TRUE;
    }
    return FALSE;
}

// Stops a backward-playing record once it is back at frame 0.
static inline u8 stopAtStart(UIRecord *rec) {
    if ((s32)(rec->frame >> 16) <= 0) {
        rec->playMode = UI_PLAY_STOP;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL flagSet(u8 flag) {
    return flag != 0 ? TRUE : FALSE;
}

void fn_80053810(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 i;
    s32 done;

    if (flagSet(menuNumber.removeNow)) {
        menuNumber.removeNow = 0;
    } else {
        switch (menuNumber.unk6) {
        case 0:
            if (menuNumber.unk4 == 0) {
                menuNumber.unk4 = 1;
                REC(node, 0)->frame = 0;
            }
            if (menuNumber.closeRequest != 0) {
                REC(node, 0)->playMode = UI_PLAY_FORWARD;
                REC(node, REC_TICKER_FRAME)->playMode = UI_PLAY_BACKWARD;
                menuNumber.closeRequest = 0;
                menuNumber.closing = 1;
            }
            if (menuNumber.closing == 0) {
                if ((s32)(REC(node, 0)->frame >> 16) >= 20) {
                    REC(node, 0)->playMode = UI_PLAY_STOP;
                }
            } else if (menuNumber.closing != 0) {
                done = 0;
                done += stopAtFrame(REC(node, 0), 40) != FALSE;
                done += stopAtStart(REC(node, REC_TICKER_FRAME)) != FALSE;
                if (done == 2) {
                    menuNumber.closing = 0;
                    menuNumber.unk4 = 0;
                    menuNumber.closed = 1;
                }
            }
            if (menuNumber.prevScreen != menuNumber.screen || menuNumber.prevUnk3 != menuNumber.unk3) {
                REC(node, 6)->frame = (menuNumber.unk3 + menuHeaderScreens[menuNumber.screen].category) << 16;
                load_Icon(node, 5, 1, 0xEF, menuHeaderScreens[menuNumber.screen].titleFrame);
                REC(node, 5)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
                REC(node, 6)->frame = menuHeaderScreens[menuNumber.screen].unk4 << 16;
                REC(node, 1)->frame = 0;
                REC(node, 2)->frame = 10 << 16;
                REC(node, 1)->playMode = UI_PLAY_FORWARD;
                REC(node, 2)->playMode = UI_PLAY_BACKWARD;
                REC(node, 7)->frame = menuNumber.label << 16;
                if (menuNumber.unk27 != 0) {
                    REC(node, 8)->frame = menuNumber.label << 16;
                    menuNumber.unk27 = 0;
                } else {
                    REC(node, 8)->frame = menuNumber.prevLabel << 16;
                }
                menuNumber.tickerCount = menuHeaderScreens[menuNumber.screen].endString - menuHeaderScreens[menuNumber.screen].firstString;
                if (menuNumber.tickerCount == 0) {
                    REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (i = 0; i < TICKER_MAX; i++) {
                    if (i < menuNumber.tickerCount) {
                        REC_AT(node, REC_TICKER_TEXT, i)->flags |= UI_FLAG_VISIBLE;
                        if (menuNumber.textBlocks[i] != -1) {
                            text_setPtrToWhereCharsAreStored(menuNumber.textBlocks[i], TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString);
                        } else {
                            menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString, 0);
                        }
                    } else {
                        REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    if (i == 0) {
                        REC_AT(node, REC_TICKER_SCROLL, i)->flags |= UI_FLAG_VISIBLE;
                    }
                    REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
                    REC_AT(node, REC_TICKER_SCROLL, i)->playMode = UI_PLAY_STOP;
                    if (i != 0) {
                        REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
                        REC_AT(node, REC_TICKER_SCROLL, i)->flags &= ~UI_FLAG_VISIBLE;
                        REC_AT(node, REC_TICKER_TEXT, i)->frame = 0;
                        REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                }
                menuNumber.tickerState = 0;
                menuNumber.tickerOpening = 0;
            }
            fn_800531D0(node);
            break;
        case 1:
            if (menuNumber.unk7 == 0) {
                REC(node, 0)->playMode = UI_PLAY_BACKWARD;
                REC(node, 3)->flags &= ~UI_FLAG_VISIBLE;
                menuNumber.unk7 = 1;
            } else {
                done = 0;
                done += stopAtStart(REC(node, 0)) != FALSE;
                if (done == 1) {
                    menuNumber.unk7 = 0;
                    menuNumber.unk6 = 0;
                }
            }
            break;
        case 2:
            if (menuNumber.unk7 == 0) {
                REC(node, 0)->playMode = UI_PLAY_FORWARD;
                REC(node, 3)->flags |= UI_FLAG_VISIBLE;
                menuNumber.unk7 = 1;
            } else {
                done = 0;
                done += stopAtFrame(REC(node, 0), 20) != FALSE;
                if (done == 1) {
                    menuNumber.unk7 = 0;
                    menuNumber.unk6 = 0;
                }
            }
            break;
        }
        menuNumber.prevScreen = menuNumber.screen;
        menuNumber.prevUnk3 = menuNumber.unk3;
        if (menuNumber.closed == 0) {
            return;
        }
    }
    menuNumber.prevScreen = 0;
    menuNumber.screen = 0;
    menuNumber.tickerState = 0;
    menuNumber.unk21 = 0;
    menuNumber.unk22 = 0;
    menuNumber.unk3 = 0;
    for (i = 0; i < TICKER_MAX; i++) {
        text_freeBlock(menuNumber.textBlocks[i]);
    }
    fn_8000F8F4(node);
    removeGraphicsElementFromScene(node);
    removeCurrentDrawingItem();
}

static inline void clearTextBlocks(void) {
    s32 j;

    for (j = 0; j < TICKER_MAX; j++) {
        menuNumber.textBlocks[j] = -1;
    }
}

void initMenuHeaderScene(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 i;

    menuNumber.closed = 0;
    menuNumber.closing = 0;
    menuNumber.closeRequest = 0;
    menuNumber.unk4 = 0;
    clearTextBlocks();
    addGraphicsElementToScene(node, lbl_800FEB30);
    REC(node, 6)->frame = (menuNumber.unk3 + menuHeaderScreens[menuNumber.screen].category) << 16;
    REC(node, 5)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
    load_Icon(node, 5, 1, 0xEF, menuHeaderScreens[menuNumber.screen].titleFrame);
    REC(node, 4)->frame = menuHeaderScreens[menuNumber.screen].unk4 << 16;
    REC(node, 3)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
    menuNumber.unk27 = 1;
    REC(node, 7)->frame = menuNumber.label << 16;
    REC(node, 8)->frame = menuNumber.prevLabel << 16;
    if (menuHeaderScreens[menuNumber.screen].firstString != NO_TICKER) {
        menuNumber.tickerCount = menuHeaderScreens[menuNumber.screen].endString - menuHeaderScreens[menuNumber.screen].firstString;
        for (i = 0; i < TICKER_MAX; i++) {
            if (i < menuNumber.tickerCount) {
                menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString, 0);
            } else {
                menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, menuHeaderScreens[menuNumber.screen].firstString, 0);
            }
        }
    } else {
        REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
    }
    menuNumber.removeNow = 0;
    currentDrawingItem->func = fn_80053810;
}
