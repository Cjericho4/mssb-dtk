#ifndef __UNKNOWN_gap_80042D38_H_
#define __UNKNOWN_gap_80042D38_H_

#include "mssbTypes.h"
typedef struct Gap80042D38Task {
    u8 _pad0[0x14];
    u16 baseIndex;
} Gap80042D38Task;
typedef struct Gap80042D38Entry {
    u8 _pad0[0x5C];
    u32 time;
    u8 _pad60[8];
    u8 active;
} Gap80042D38Entry;
typedef struct Gap80042D38Slot {
    Gap80042D38Entry* entry;
    u32 unk4;
} Gap80042D38Slot;
extern Gap80042D38Slot lbl_80371C30[];
typedef struct StarMenuInput {
    u16 held, pressed, directions;
} StarMenuInput;
typedef struct StarMenuGameInput {
    u8 _pad0[0x46F8];
    s8 port;
    u8 _pad46F9[0x472C - 0x46F9];
    StarMenuInput input;
} StarMenuGameInput;
extern StarMenuGameInput lbl_8034E9A0;
typedef struct StarMenuMission {
    u8 _pad0[5];
    s8 layout;
    u8 _pad6[0x34 - 6];
} StarMenuMission;
extern StarMenuMission starMissionCompletionTracker[];
extern s16 lbl_8010B42C[12];
extern u8 lbl_800EFBA4[];
void* memset(void* dst, int value, unsigned long count);
u32 sndFXStartEx(u16 effect, u8 volume, u8 pan, u32 studio);
typedef struct Gap80042D38Pause {
    StarMenuInput input[4];
    u8 _pad18[0xCF38 - 0x18];
    /* 0xCF38 */ s16 selection;
    /* 0xCF3A */ s8 team;
    /* 0xCF3B */ u8 player;
    u8 _padCF3C[6];
    /* 0xCF42 */ u8 unkCF42;
    u8 _padCF43[0xCF74 - 0xCF43];
    u8 starEvent;
    s8 starCell, oldStarCell;
    u8 _padCF77[0xCF92 - 0xCF77];
    u8 challengeEvent, _padCF93[2];
    s8 oldSlot, slot, oldCell, cell;
    u8 pickingStar, cellCount, _padCF9B;
    s16 mission;
} Gap80042D38Pause;
extern Gap80042D38Pause lbl_803297E0;
typedef struct Gap80042D38Settings { u8 _pad0[6]; /* 0x6 */ u8 mode; u8 _pad7[0x51]; } Gap80042D38Settings;
extern Gap80042D38Settings g_d_GameSettings;
void fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
typedef struct Gap80042D38State {
    u16 unk0;
    u16 current;
    u16 timer;
    u16 previous;
    u16 previousTimer;
} Gap80042D38State;
extern Gap80042D38State* lbl_803CBBCC;

void fn_80042D38(u16 state);
BOOL fn_80042D68(Gap80042D38Task* task, s32 index, s32 time);
BOOL fn_80042DA8(Gap80042D38Task* task, s32 index, s32 time);
void challengeStarMenu(void);
void starMenuCursor(void);
void fn_80043880(void);
void fn_80044C98(void);
void fn_8004617C(void);
void fn_800471F4(void);
void fn_80047CE0(void);
void pauseMenuSelection(void);
void fn_800486E0(s32 priority, s8 team, u8 player);
typedef struct Gap80042D38Busy {
    u8 _pad0[0x55];
    /* 0x55 */ u8 flags[2]; /* per-player busy flags of lbl_803C66B0 (Gap80062578Status) */
} Gap80042D38Busy;
extern Gap80042D38Busy lbl_803C66B0;
void fn_80048764(void);
#include "Unknown/debug_menu.h"

#endif // !__UNKNOWN_gap_80042D38_H_
