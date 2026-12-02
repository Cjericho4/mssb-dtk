#ifndef __MENUS_gap_71EC4_H_
#define __MENUS_gap_71EC4_H_

#include "mssbTypes.h"
#include "menus/rep_0B08.h"

typedef struct MenusInputFlags {
    u8 unk0;
    union {
        struct {
            u8 _pad1[6];
            u8 state;
            u8 _pad8[5];
            u8 flags[4];
            u8 _pad11[0x1A];
            u8 optionState; /* 0x2B option prompt animation and input state */
            u8 _pad2C[5];
            u8 unk31;
            u8 _pad32[0x1D];
            u8 state4F;
            u8 _pad50[5];
        };
        u8 resetData[0x54];
    };
    union {
        struct {
            u8 unk55;
            u8 unk56;
            u8 _pad57[2];
        };
        u8 disabled[4];
    };
    u8 padSide[2]; /* 0x59 per pad slot (P1/P2): the roster side it drives; [0] becomes 1 once P1 is ready in one-pad mode (fn_2_7DDC, fn_2_3624) */
    u8 _pad5B[2];
    u8 flags5D[4]; /* 0x5D per side: roster UI state set by fn_800625A4 (0 = idle, 0xB = busy) */
} MenusInputFlags;
extern MenusInputFlags lbl_803C66B0;

/* 0x803CBBC4: per-scene "pending transition" bytes (DOL .sbss, 8 bytes) */
typedef struct MenusTransitionFlags {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 _pad5[3];
} MenusTransitionFlags;
extern MenusTransitionFlags lbl_803CBBC4;

/* 0x803CBCD8: menu scene state bytes (DOL .sbss, 8 bytes) */
typedef struct MenusSubsceneState {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 _pad6[2];
} MenusSubsceneState;
extern MenusSubsceneState lbl_803CBCD8;

#include "menus/menu_ui.h"
struct DrawingSceneStruct;
void fn_80034E20(struct DrawingSceneStruct* scene, MenusSceneScript* script);
typedef struct MenusSceneFlags {
    u8 _pad0[5];
    u8 unk5;
    u8 _pad6[2];
    u8 flags8[2];
    u8 unkA[2];   /* 0xA per side: set by fn_2_DFAC when a pick lands in a roster slot (slot in unkC) */
    u8 unkC[2];   /* 0xC per side: roster slot of the last confirmed pick */
    u8 unkE;      /* 0xE set when pad 0 moves on to side 1 in one-pad mode (fn_2_3624) */
    u8 _padF[2];
    u8 rosterSceneQueued; /* 0x11 challenge roster helpers have been queued */
    s16 teamsMirror[2][9]; /* 0x12 lbl_803C6724.teams widened to s16 (fn_2_8940) */
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 _pad39;
} MenusSceneFlags;
extern MenusSceneFlags lbl_803C5EA4;

typedef struct MenusQueueState {
    u8 active;
    u8 _pad1[0x44];
    u8 state45; /* 0x45 prompt result (Gap80048BECPromptSettings) */
    u8 _pad46;
    u8 pending;
    u8 _pad48[0xA];
    u8 rosterAction; /* 0x52 */
} MenusQueueState;
extern MenusQueueState lbl_803C50E8;

typedef struct MenusSceneTransition {
    u8 state;
    u8 _pad1[2];
    u8 unk3;
    u8 _pad4[4];
    u8 current;
    u8 previous;
    u8 _padA[0x1C];
    u8 unk26;
    u8 _pad27;
} MenusSceneTransition;

typedef struct MenusTransitionEntry {
    u8 _pad0[8];
    u16 next;
    u8 _padA[6];
} MenusTransitionEntry;

typedef struct MenusTransitionConfig {
    union {
        struct {
            u8 _pad0[0x58];
            u16 next;
            u8 _pad5A[0x6E];
            u16 nextC8;
            u8 _padCA[0x4EE];
            u16 next5B8;
        };
        MenusTransitionEntry entries[92];
    };
} MenusTransitionConfig;
extern MenusSceneTransition lbl_8034E978;
extern MenusTransitionConfig lbl_800FEF70;

void fn_2_71EC4(Rep0B08Obj* obj);
void fn_2_71EFC(Rep0B08Obj* obj);
void fn_2_71F20(Rep0B08Obj* obj);
void fn_2_71F60(void);
void fn_2_72038(s32 index, s16 value);
void fn_2_72054(s32 index, u8 variant);
void fn_2_7207C(void);
void fn_2_72594(void);
void fn_2_72630(void);
void fn_2_7265C(void);
void fn_2_72814(struct DrawingSceneStruct* scene);
void fn_2_728C0(struct DrawingSceneStruct* scene);
void fn_2_7293C(struct DrawingSceneStruct* scene);
void fn_2_729E0(struct DrawingSceneStruct* scene);
void fn_2_72A58(void);
void fn_2_72A88(void);
void fn_2_72CB4(struct DrawingSceneStruct* scene);
void fn_2_72D60(struct DrawingSceneStruct* scene);
void fn_2_72DDC(struct DrawingSceneStruct* scene);
void fn_2_72E54(void);
void fn_2_73028(void);
void fn_2_7302C(void);
void fn_2_7308C(void);
void fn_2_73758(void);
void fn_2_738C8(void);
void fn_2_73994(void);
s32 fn_2_73B54(s32 value);
s32 fn_2_73B94(s32 value);
s32 fn_2_73BF0(s32 value);
void fn_2_73CBC(struct DrawingSceneStruct* scene);
void fn_2_73EFC(void);
void fn_2_744C8(void);
void fn_2_74518(void);
void fn_2_74564(struct DrawingSceneStruct* scene);
void fn_2_7463C(struct DrawingSceneStruct* scene);
void fn_2_747FC(void);
void fn_2_74CD8(void);
void fn_2_74D8C(void);
s32 fn_2_74DB8(s32 value);
void fn_2_74E14(struct DrawingSceneStruct* scene, s32 side, s32 rating, u8 stat);
void fn_2_74F40(struct DrawingSceneStruct* scene, s32 index);
void fn_2_75B58(void);
void fn_2_75BE4(struct DrawingSceneStruct* scene, s32 side);
void fn_2_76098(void);
void fn_2_7609C(s32 unused, u8 mode, u8 flag);
void fn_2_760CC(struct DrawingSceneStruct* scene);
void fn_2_7630C(struct DrawingSceneStruct* scene, u8 pad);
void fn_2_7664C(void);
void fn_2_76650(void);
void fn_2_76874(struct DrawingSceneStruct* scene, s32 side);
void fn_2_76DF0(struct DrawingSceneStruct* scene, s32 side);
void fn_2_776A0(struct DrawingSceneStruct* scene, s32 side);
void fn_2_78034(s32 unused, s32 index);
void fn_2_7805C(void);
void fn_2_7836C(void);
void fn_2_78AC0(struct DrawingSceneStruct* scene, s32 side);
void fn_2_78F78(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7912C(void);
void fn_2_79394(struct DrawingSceneStruct* scene, s32 side);
void fn_2_79634(s32 unused, s32 index);
void fn_2_79688(struct DrawingSceneStruct* scene, s32 side);
void fn_2_79764(void);
void fn_2_79930(struct DrawingSceneStruct* scene, s32 side);
void fn_2_79B24(void);
void fn_2_79CF8(void);
void fn_2_79FAC(void);
void fn_2_7A194(void);
void fn_2_7A460(struct DrawingSceneStruct* scene, s32 index);
void fn_2_7A5B8(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7A748(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7A9D8(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7AC64(void);
void fn_2_7AE3C(void);
void fn_2_7BFF8(void);
void fn_2_7D85C(void);
void fn_2_7DAB8(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7E194(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7E380(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7E860(struct DrawingSceneStruct* scene, s32 index);
void fn_2_7E974(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7EE7C(struct DrawingSceneStruct* scene, s32 index);
void fn_2_7EF68(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7F030(void);
void fn_2_7F2BC(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7F714(void);
void fn_2_7F8BC(struct DrawingSceneStruct* scene, s32 side);
void fn_2_7FAFC(struct DrawingSceneStruct* scene, s32 side);
void fn_2_800B0(struct DrawingSceneStruct* scene, s32 side);
void fn_2_802EC(struct DrawingSceneStruct* scene);
void fn_2_80500(struct DrawingSceneStruct* scene, s32 index);
void fn_2_805DC(struct DrawingSceneStruct* scene, s32 side);
void fn_2_8082C(struct DrawingSceneStruct* scene, s32 index);
void fn_2_808D8(void);
void fn_2_80B5C(struct DrawingSceneStruct* scene, s32 index);
void fn_2_80C2C(struct DrawingSceneStruct* scene, s32 side);
void fn_2_80E0C(struct DrawingSceneStruct* scene, s32 side);
void fn_2_80F5C(struct DrawingSceneStruct* scene, s32 side);
void fn_2_81628(void);
void fn_2_8279C(void);
void fn_2_82CF0(void);
void fn_2_82DE8(void);
void fn_2_82E58(void);
void fn_2_82EC0(void);
void fn_2_834F0(void);
void fn_2_836A4(void);
void fn_2_83744(struct DrawingSceneStruct* scene);
void fn_2_837D8(struct DrawingSceneStruct* scene);
void fn_2_83974(struct DrawingSceneStruct* scene);
void fn_2_83B34(void);
void fn_2_84194(struct DrawingSceneStruct* scene);
void fn_2_84388(struct DrawingSceneStruct* scene);
void fn_2_845A8(void);
void fn_2_84FA8(void);
void fn_2_85108(void);
void fn_2_8515C(void);
void fn_2_85160(void);
void fn_2_851A8(void);
s32 fn_2_85310(u16 held, u16 pressed, u16 directions);
void fn_2_854B0(void);

#endif // !__MENUS_gap_71EC4_H_
