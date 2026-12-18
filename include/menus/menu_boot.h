#ifndef __MENUS_MENU_BOOT_H_
#define __MENUS_MENU_BOOT_H_

#include "mssbTypes.h"

// View of the menuControlVariables block (larger than menuControlStruct in yd_step.h).
typedef struct Text00110Ctl {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 currentScreen;
    /* 0x04 */ u16 currentState;
    /* 0x06 */ u16 previousScreen;
    /* 0x08 */ u16 previousState;
    /* 0x0A */ u8 _pad0A[0x0C - 0x0A];
    /* 0x0C */ u16 slots[2];
    /* 0x10 */ u8 flags10;
} Text00110Ctl;

void menuInput_clearLatchedTriggers(void);
void menuInput_latchTriggers(void);
s32 menuInput_getDirection(u8 index, u8 mode, u16 mask);
void fn_2_2D8(void);
void stadiumLoadQueue_pushUnload(void);
void stadiumLoadQueue_pushLoad(void);
void stadiumLoadQueue_update(void);
s32 stadiumLoadQueue_push(u8 *obj, u8 value);
u8 stadiumLoadQueue_pop(u8 *obj);
void menuRel_bootStep(void);
void menuInput_updatePortInputs(void);
void menuRel_init(void);
void menuRel_mainStep(void);
void menuRel_waitForExit(void);
void menuRel_startScreenDispatch(void);
void menuRel_startInputTasks(void);

#endif // !__MENUS_MENU_BOOT_H_
