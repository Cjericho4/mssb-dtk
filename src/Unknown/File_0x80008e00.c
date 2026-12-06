#include "Unknown/File_0x80008fd0.h"
#include "Unknown/File_0x80009180.h"
#include "Unknown/graphic.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80035168.h"

/* START | X | B (PAD_BUTTON_*; Dolphin/pad.h clashes with the local OS prototypes here): holding
 * all three for 30 frames requests a reset. */
#define RESET_COMBO 0x1600

// 0x80008E00-0x800096DC: one translation unit by its .sbss (docs/splits.md,
// 2026-11-21): main, the former File_0x80008fd0.c (PostRetraceCallback) and
// the unowned fn_80008E00 ... fn_80009144, which have no C yet.

extern void fn_800BEC30(s32 a);
extern void somethingSetTexturePointer(void);
extern void fn_800A7AD8(void);
extern void initializeDVDSystem(void);
extern void fn_800A6870(s32 a, s32 b);
extern void StartThreadForReadingFromDisk(void);
extern void f_initSound(void);
extern void initInputDevices(void);
extern void resetAllDrawingStructs_tonop(void);
extern void fn_80021AA0(void);
extern void fn_80036A3C(void);
extern void fn_800356B8(void);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
extern u32 OSGetResetCode(void);
extern void minigamesSetSomePointers2(void);
extern void fn_8003A2EC(void);
extern void fn_8004B270(void);
extern void fn_80052188(void);
extern void fn_80064534(void);
extern s32 OSWaitSemaphore(void *sem);
extern void *GXSetCurrentGXThread(void);
extern void GXFlush(void);
extern void GXSetDrawSync(u16 token);
extern u16 GXReadDrawSync(void);
extern void fn_800A7BAC(s32 a);
extern void fn_8001F16C(void);
extern void fn_8001AF98(void);
extern void fn_8001E784(void);
extern void fn_800A9520(void);
extern s32 fn_80021188(void (*fn)(void));
extern s32 fn_800211BC(void (*fn)(void));
extern u32 fn_800AD490(void *p);
extern void fn_800AD914(void *p);
extern void fn_800AD95C(void *p, u8 b);
extern void fn_8000F3E8(s32 a);
extern void RunDrawScripts_with_stack_variables(void);
extern void fn_800B251C(void);
extern void fn_8003A090(void);
extern u8 GetDrawShadows(void);
extern void DrawShadows(u8 enable);
extern void fn_800A7DB0(void);
extern s32 fn_80023D3C(void);
extern void DVDDumpWaitingQueue(void);
extern s32 rand(void);
extern void AIRegisterStreamCallback(s32 cb);
extern void AIResetStreamSampleCount(void);
extern void AISetStreamPlayState(u32 state);
extern void soundQuit(void);
extern void fn_800A94C4(void);
extern void PADControlMotor(s32 chan, u32 command);
extern void OSResetSystem(s32 reset, u32 code, s32 doForceMenu);
extern s32 DVDCheckDisk(void);

extern u8 AtBat_ButtonInput1[0x80];
extern u8 lbl_803C7420[0x398];
extern s8 lbl_803C6CF8[0x708];
extern u8 lbl_80366158[0x30];
extern s32 OSGetResetButtonState(void);

/* The two per-frame draw-callback lists (0x40 each), indexed by drawStadiumRelated. */
u8 lbl_801181A0[0x80];

/* .sbss, declared in reverse address order (MWCC emits .sbss last-declared first). */
void* menuControlVariables;
u8 lbl_803CBBC4[8];
u8 lbl_803CBBC2;
u8 lbl_803CBBC1;
u8 drawStadiumRelated;
void* lbl_803CBBBC;
void (*lbl_803CBBB8)(void);
u8 lbl_803CBBB4;
s32 lbl_803CBBB0;
s32 lbl_803CBBAC;
s32 lbl_803CBBA8;
u8 lbl_803CBBA4;
s32 lbl_803CBBA0;

/* All-zero clear colour (black) used when shadows are drawn. */
__declspec(section ".sdata2") const u32 lbl_803CD300;

extern void fn_8001D2D4(void);

void fn_80008E00(void (*callback)(void)) {
    lbl_803CBBB8 = callback;
}

// Latches the selected-scene mode (lbl_803CBBA0/lbl_803CBBA4) from the scene id.
static inline void updateSceneMode(void) {
    switch (lbl_803C6CF8[0x722]) {
    case 0:
        lbl_803CBBA4 = 0;
        break;
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        lbl_803CBBA0 = lbl_803C6CF8[0x722];
        lbl_803CBBA4 = 1;
        break;
    }
}

// Mode update plus the reset-combo counters; returns nonzero when main should leave its loop.
static inline s32 resetRequested(u8 cur) {
    u16 held;

    held = *(u16*)AtBat_ButtonInput1;
    if (lbl_803CBBAC != 0) {
        if ((held & RESET_COMBO) != RESET_COMBO) {
            if (lbl_80366158[0x20] == 0 || lbl_80366158[0x23] == 0) {
                if (lbl_803CBBB4 >= 5) {
                    lbl_80366158[0x23] = 1;
                }
            }
            lbl_803CBBB0 = 0;
            lbl_803CBBB4 = lbl_803CBBB4 + 1;
        } else {
            if (lbl_80366158[0x20] != 0 && lbl_80366158[0x23] != 0) {
                lbl_803CBBB4 = 0;
                lbl_803CBBB0 = lbl_803CBBB0 + 1;
            }
        }
        if ((u32)lbl_803CBBB0 >= 0x1E) {
            lbl_803CBBC1 = 1;
        }
    }

    if (lbl_80366158[0x21] != 0) {
        return 1;
    }
    if (lbl_803CBBC2 != 0 || lbl_803CBBC1 != 0) {
        if (OSGetResetButtonState() == 0 && !(cur != 0 && lbl_803C6CF8[0x722] == -1)) {
            if (lbl_80366158[0x20] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_80008E08(void) {
    updateSceneMode();
    return resetRequested(lbl_803CBBA4);
}


void PostRetraceCallback(u32 retraceCount) {
    if (OSGetResetButtonState() && lbl_803CBBAC != 0) {
        lbl_803CBBC2 = 1;
    }
}

void fn_8000900C(void) {
    lbl_803CBBAC = TRUE;
}

void* fn_80009018(void* p) {
    void* old = lbl_803CBBBC;

    lbl_803CBBBC = p;
    return old;
}

u8 fn_80009028(void) {
    updateSceneMode();
    return lbl_803CBBA4;
}

void fn_80009094(void) {
    maybeProcessUIUpdates();
}

void fn_800090B4(void) {
    updateSceneMode();
    if (lbl_803CBBA4 != 1) {
        fn_8001D2D4();
    }
}

void fn_80009144(void) {
    insertGraphicDrawingFunction(fn_800090B4, 0x6000);
    insertGraphicDrawingFunction(fn_80009094, 0x7000);
}

void main(void) {
    void* sem;
    u32 mode = 0;
    s32 ret;
    u32 status;
    u16 token;
    u8 cur;

    initRenderMode(NULL, 0x40000, 0x10);
    fn_800BEC30(1);
    somethingSetTexturePointer();
    fn_800A7AD8();
    initializeDVDSystem();
    fn_800A6870(1, 0x438);
    StartThreadForReadingFromDisk();
    f_initSound();
    initInputDevices();
    resetAllDrawingStructs_tonop();
    fn_800A7D7C((DrawCallbackNode *)(lbl_801181A0 + (drawStadiumRelated << 6)), 0x10);
    fn_80021AA0();
    DrawShadows(0);
    fn_80036A3C();
    fn_800356B8();
    lbl_803CBBC2 = 0;
    lbl_803CBBC1 = 0;
    VISetPostRetraceCallback(PostRetraceCallback);
    lbl_80366158[0x20] = 0;
    lbl_80366158[0x23] = 0;
    lbl_80366158[0x21] = 0;
    *(u32 *)(lbl_80366158 + 0xC) = OSGetResetCode();
    minigamesSetSomePointers2();
    fn_8003A2EC();
    fn_8004B270();
    lbl_80366158[0x28] = 0;
    fn_80052188();
    fn_80064534();

    sem = lbl_803C7420 + 0x388;
    do {
        if (mode == 0) {
            fn_8001F16C();
            fn_8001AF98();
        }
        fn_800A7BAC(1);
        OSWaitSemaphore(sem);
        GXSetCurrentGXThread();
        if (mode == 0) {
            fn_8001E784();
        }
        fn_800A7BAC(0);
        drawStadiumRelated ^= 1;
        fn_800A9520();
        fn_800A7D7C((DrawCallbackNode *)(lbl_801181A0 + (drawStadiumRelated << 6)), 0x10);

        updateSceneMode();

        cur = lbl_803CBBA4;
        if (mode != cur) {
            if (cur == 0) {
                ret = fn_80021188((void (*)(void))fn_80008E08);
                lbl_803CBBA8 = 0;
            } else {
                ret = fn_800211BC((void (*)(void))fn_80008E08);
                lbl_803CBBA8 = 1;
            }
            if (ret != 0) {
                break;
            }
        }
        mode = cur;

        if (lbl_803CBBBC != NULL) {
            status = fn_800AD490(lbl_803CBBBC);
            if ((s32)cur != 0 && (status == 1 || (status & 0x80000000) != 0)) {
                fn_800AD914(lbl_803CBBBC);
            } else if ((s32)cur == 0 && fn_800AD490(lbl_803CBBBC) == 2) {
                fn_800AD95C(lbl_803CBBBC, ((u8 *)lbl_803CBBBC)[0x1B9]);
            }
        }

        if (cur != 0) {
            fn_8000F3E8(lbl_803CBBA0);
        } else {
            RunDrawScripts_with_stack_variables();
            fn_800B251C();
        }

        OSWaitSemaphore(sem);
        GXSetCurrentGXThread();
        fn_8003A090();
        while (*(volatile u8 *)(lbl_803C7420 + 0x396) != 0) {
        }
        GXSetCurrentGXThread();
        GXFlush();
        if (GetDrawShadows() != 0) {
            GXColor clear = *(GXColor *)&lbl_803CD300;
            GXSetCopyClear(clear, 0x00FFFFFF);
        }

        fn_800A7DB0();
        if (lbl_803CBBB8 != NULL) {
            VISetBlack(1);
            VIFlush();
            VIWaitForRetrace();
            fn_80023D3C();
            lbl_803CBBB8();
            VISetBlack(0);
            VIFlush();
            VIWaitForRetrace();
        }

        lbl_803CBBB8 = NULL;
    } while (!resetRequested(cur));

    DVDDumpWaitingQueue();
    GXSetCurrentGXThread();
    token = (u16)rand();
    GXSetDrawSync(token);
    GXFlush();
    while (GXReadDrawSync() != token) {
    }
    AIRegisterStreamCallback(0);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
    soundQuit();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    fn_800A94C4();

    if (lbl_80366158[0x21] != 0) {
        PADControlMotor(0, 2);
        PADControlMotor(1, 2);
        PADControlMotor(2, 2);
        PADControlMotor(3, 2);
        OSResetSystem(1, 0, 1);
    } else {
        mode = 0;
        if (DVDCheckDisk() != 0 && lbl_803CBBA8 == 0) {
            mode = 1;
        }
        mode = (mode == 0);
        PADControlMotor(0, 2);
        PADControlMotor(1, 2);
        PADControlMotor(2, 2);
        PADControlMotor(3, 2);
        OSResetSystem(mode, (fn_80023D3C() ? 2 : 0) | 1, 0);
    }
}
