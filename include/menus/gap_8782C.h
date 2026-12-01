#ifndef __MENUS_gap_8782C_H_
#define __MENUS_gap_8782C_H_

#include "mssbTypes.h"
#include "UnknownHeaders.h"

typedef struct MenusRosterTransition {
    u8 _pad0[2];
    u16 state;
    u8 _pad4;
    u8 mode;
    u8 loadedTeam; /* 0x06 */
    u8 flags[6]; /* 0x07 */
    u8 nextSaveSlot; /* 0x0D */
    u8 pending;
    s8 unkF;
    u8 _pad10[2];
    u16 dialogState; /* 0x12 */
    u8 dialogPage; /* 0x14 */
    u8 requestedAction; /* 0x15 */
    u8 _pad16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 _pad1A[2];
    s32 previousDialogChoice;
    u8 _pad20;
    u8 inputLocked;
    u8 command;
} MenusRosterTransition;
extern MenusRosterTransition lbl_2_bss_33FBCC;

typedef struct MenusRosterScripts {
    u8 _pad0[0xBAC];
    u8 mode3[0x120];
    u8 mode12[0x100];
    u8 mode0[1];
} MenusRosterScripts;
extern MenusRosterScripts lbl_2_data_2E9F8;

typedef struct MenusRosterState {
    u8 characterFlags[54]; /* 0x00 roster transition scans for any set character flag */
    u8 _pad36[0xAE];
    u8 options[4];
    u8 _padE8[0xC];
    u8 challengeCaptainPage; /* 0xF4 six captain entries per page */
    u8 unkF5;
    u8 mode;
} MenusRosterState;

typedef struct MenusGameChoiceState {
    union {
        struct {
            union {
                u32 unk0;
                s32 mainMode; /* 0x00 seven entries */
            };
            s32 previousMainMode; /* 0x04 */
            u8 _pad8[8];
            s32 selections[2];
            u8 _pad18[8];
        };
        s32 selectionWords[8]; /* captain cursor at word 4 + controller port */
    };
    s32 gridPick[2]; /* 0x20 per side: charID the select-grid cursor starts on (fn_2_7DDC) */
    u8 _pad28[8];
    s32 rosterPosition[2]; /* 0x30 on-team grid position by side */
    u8 _pad38[0xC];
    s32 option; /* 0x44 */
    u8 _pad48[4];
    s32 confirmationCursor; /* 0x4C */
    u32 selection;
    s32 rosterMode; /* 0x54 */
} MenusGameChoiceState;
extern MenusRosterState lbl_80361B20;
extern MenusGameChoiceState lbl_2_bss_F410;

typedef struct MenusVisibilityState {
    u8 _pad0[0xC];
    u32 assets[9];
    u32 values[8];
    u8 visible[1]; /* extent unknown */
} MenusVisibilityState;
extern hugeAnimStruct* lbl_2_bss_340140;
extern MenusVisibilityState* lbl_2_bss_3401BC;

void fn_2_8782C(void);
void fn_2_87998(void);
void fn_2_87FB0(void);
void fn_2_88250(DrawingSceneStruct* scene);
void fn_2_883C8(void);
void fn_2_887F8(void);
void fn_2_88D90(void);
void fn_2_89038(void);
void fn_2_895F8(void);
void fn_2_8975C(void);
void fn_2_89F70(void);
void fn_2_8A008(DrawingSceneStruct* scene);
void fn_2_8A824(void);
void fn_2_8ABFC(void);
void fn_2_8AC84(s32 index, u8 visible);
void fn_2_8ACB0(s32 index, u8 visible);
void fn_2_8ACDC(void);

#endif // !__MENUS_gap_8782C_H_
