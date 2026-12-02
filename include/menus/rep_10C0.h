#ifndef __MENUS_rep_10C0_H_
#define __MENUS_rep_10C0_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "UnknownHeaders.h"

typedef struct MenusCameraConfig {
    Vec position;
    Vec target;
} MenusCameraConfig;

typedef struct MenusMenuBuffer {
    u8 data[0x4000];
} MenusMenuBuffer;

typedef struct MenusPanelState {
    u8 _pad0[0x80];
    u16* commands[4]; /* 0x80 */
    u8 _pad90[0x1A60];
    MenusMenuBuffer* textBuffer;
    u8 _pad1AF4[0x10];
    s32 unk1B04;
    u8 _pad1B08[0x84];
    s32 unk1B8C;
    s32 unk_0x1B90;
    u8 _pad1B94[0xA];
    union {
        struct {
            s16 unk1B9E;
            s16 unk1BA0;
        };
        s16 bufferFlags[2];
    };
    u8 _pad1BA2[4];
    s16 unk1BA6;
    s16 unk1BA8;
    s16 unk1BAA;
    u8 _pad1BAC[8];
    s16 unk1BB4;
    u8 _pad1BB6[2];
    s16 unk1BB8;
    u8 _pad1BBA[2];
    s16 values[168]; /* 0x1BBC */
    u8 _pad1D0C[0x15C];
    s16 commandCounters[4]; /* 0x1E68 */
    s16 unk1E70;
    s16 unk1E72;
    s16 unk_0x1E74; /* animation entry made by fn_2_27660 */
    s16 unk_0x1E76; /* animation entry made by fn_2_2749C */
    u8 _pad1E78[6];
    s16 unk_0x1E7E; /* last argument of fn_800363D8 in fn_2_36750; 10 = none */
    s16 unk_0x1E80[2]; /* 3 = the fn_2_36204 slot unkA plays */
    s16 unk_0x1E84; /* list target for fn_80036134 (fn_2_36590, fn_2_363C8) */
    u8 _pad1E86[2];
    s16 unk_0x1E88; /* 0..8: picks the entry value in fn_2_32F08 */
    u8 _pad1E8A[2];
    u8 mode;
    u8 _pad1E8D[3];
} MenusPanelState;

typedef struct Rep10C0State {
    u8 _pad0[0x195424];
    u32 timeHigh;
    u32 timeLow;
    MenusPanelState panel;
    u8 flag1972BC;
    u8 _pad1972BD[3];
    u8 flag1972C0;
    u8 _pad1972C1[0x155];
    u8 unk_0x197416; /* last argument of fn_800363D8 in fn_2_5F2A8 */
    u8 unk_0x197417; /* two-digit number drawn by fn_2_5F08C */
    u8 unk_0x197418;
    u8 _pad197419[0x17];
    s16 unk_0x197430[8]; /* numbers drawn by fn_2_5FDC4; fn_2_607DC passes them to fn_8006C268 */
    u8 _pad197440[0x1E0];
    f32 values197620[12];
    u8 _pad197650[0x18];
    MenusCameraConfig camera; /* 0x197668 */
    u8 _pad197680[4];
    MenusMenuBuffer* buffer; /* 0x197684 */
    u8 _pad197688[4];
    u32 unk19768C;
    u32 unk197690;
    u32 unk197694;
    u8 _pad197698[4];
    s32 animationIndex; /* 0x19769C */
    s32 unk_0x1976A0;
    s32 unk_0x1976A4;
    u32 unk_0x1976A8; /* handle from fn_80062890(13) in fn_2_26C70 */
    u8 _pad1976AC[0x2A];
    s16 unk1976D6;
    s16 unk_0x1976D8; /* slot unkA that plays forward in fn_2_35A14 */
    s16 unk_0x1976DA; /* direction of the fn_2_353FC slot, as unk_0x1976DE */
    u8 _pad1976DC[2];
    s16 unk_0x1976DE; /* direction of the fn_2_331C8 slot: 0 plays forward to frame 5 */
    u8 _pad1976E0[4];
    s16 unk1976E4;
    u8 _pad1976E6[0xE];
    s16 unk_0x1976F4; /* list target for fn_80036134 in fn_2_570E4 */
    u8 _pad1976F6[4];
    s16 unk1976FA;
    u8 _pad1976FC[2];
    s16 unk1976FE;
    u8 _pad197700[6];
    s16 unk197706;
    u8 _pad197708[8];
    s16 unk_0x197710;
    s16 unk_0x197712;
    s16 unk_0x197714;
    u8 _pad197716[0x10];
    s16 unk_0x197726;
    s16 unk_0x197728;
    s16 unk_0x19772A;
    u8 _pad19772C[2];
    s16 unk_0x19772E; /* entry count the fn_2_56688 slots wrap around */
    s16 unk_0x197730; /* last argument of fn_800363D8 in fn_2_2D0D4 */
    u8 _pad197732[2];
    s16 unk_0x197734; /* 0x197734..0x19773C: copies of the scene counter shown by fn_2_2EFCC */
    s16 unk_0x197736;
    u8 _pad197738[4];
    s16 unk_0x19773C;
    u8 _pad19773E[8];
    s16 objectCount; /* 0x197746 */
    u8 _pad197748[2];
    s16 unk19774A;
    s16 unk_0x19774C;
    s16 unk_0x19774E; /* cleared when fn_2_24EC4 shows its object */
    u8 _pad197750[2];
    s16 unk197752;
    s16 unk197754;
    s16 animations[4]; /* 0x197756; extent unknown */
    u8 _pad19775E[8];
    s16 displayedResult[4]; /* 0x197766 */
    s16 resultComponents[5]; /* 0x19776E */
    s16 unk197778;
    s16 unk19777A;
    s16 resultBaseCoins; /* 0x19777C */
    s16 resultBonusCoins;
    s16 resultWinCoins;
    s16 resultOtherCoins;
    u8 _pad197784[0xE];
    s16 resultMinigameCoins; /* 0x197792 */
    s16 resultMinigameOtherCoins;
    s16 unk197796;
    s16 unk197798;
    u8 _pad19779A[8];
    s16 labels1977A2[54];
    s16 labels19780E[5];
    union {
        s16 labels197818[9];
        struct {
            u8 _pad197818[0xA];
            s8 unk_0x197822; /* read as a signed byte: the slot's frame in fn_2_55AD4 */
        };
    };
    u8 unk19782A;
    u8 unk19782B;
    u8 unk19782C;
    u8 _pad19782D[5];
    u8 unk197832;
    u8 _pad197833[0xB];
    u8 unk19783E;
    u8 unk19783F;
    u8 _pad197840[3];
    s8 unk197843;
    u8 _pad197844;
    u8 unk197845;
    u8 _pad197846[3];
    u8 unk197849;
    u8 _pad19784A[0xA];
    s8 selectedChoice; /* 0x197854 */
    u8 cameraEnabled; /* 0x197855 */
    u8 unk197856;
    s8 unk_0x197857; /* slot unkA that plays in fn_2_25524 */
    u8 _pad197858;
    u8 unk_0x197859; /* set when that slot's animation reaches its end frame */
    u8 _pad19785A;
    u8 unk_0x19785B; /* column of lbl_2_data_C924 in fn_2_33E70 */
    u8 _pad19785C[7];
    s8 inputIndex; /* 0x197863 */
    u8 unk197864;
    u8 _pad197865;
    s8 newStarCharacterCount; /* 0x197866 */
    s8 unk_0x197867;       /* index into unk_0x197868 (fn_2_31538) */
    s8 unk_0x197868[0x37]; /* last argument of fn_800363D8 in fn_2_31538; extent unknown */
    s8 flags19789F[0x28];
    u8 copiedFlags[20]; /* 0x1978C7 */
    s8 unk_0x1978DB[0x15]; /* indexed by unk_0x1978F0 (fn_2_27824); extent unknown */
    s8 unk_0x1978F0;
    u8 facingReaction; /* 0x1978F1 set from actor variant, state, and relative heading */
    u8 _pad1978F2;
    u8 unk1978F3;
    u8 unk1978F4;
    u8 _pad1978F5;
    u8 unk_0x1978F6;
    u8 _pad1978F7[4];
    u8 displayMode; /* 0x1978FB */
} Rep10C0State;

extern Rep10C0State* lbl_2_bss_1A824C;

void fn_2_927C8(void);
void fn_2_92A34(void);
void fn_2_92CB0(void);
void fn_2_92F2C(DrawingSceneStruct* scene);
void fn_2_932DC(DrawingSceneStruct* scene);
void fn_2_93BF8(DrawingSceneStruct* scene);
void fn_2_93C64(void);
void fn_2_94604(u8 value);
void fn_2_9461C(s16 value);
void fn_2_94634(s32 index);
void fn_2_946DC(s32 index);

#endif // !__MENUS_rep_10C0_H_
