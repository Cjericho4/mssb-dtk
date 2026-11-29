#ifndef __CHALLENGE_rep_0250_H_
#define __CHALLENGE_rep_0250_H_

#include "mssbTypes.h"
#include "challenge/challenge.h"
#include "game/rep_3448.h"

#include "UnknownHeaders.h"
#include "challenge/challenge.h"

extern u8 lbl_1_bss_2FAA;
extern u8 lbl_1_bss_2FB9;

typedef struct ChallengeLayoutPosition {
    u8 _pad0[0x14];
    s16 x;
    s16 y;
} ChallengeLayoutPosition;
typedef struct ChallengeLayoutConfig {
    u16 type, sequence;
    f32 x, y;
    u32 textureOverride;
    u8 drawMode, field11;
    s16 parent;
    u8 id;
    u8 _pad15[3];
    f32 scale;
    u8 playMode, field1D;
    s16 field1E;
} ChallengeLayoutConfig;
STATIC_ASSERT(sizeof(ChallengeLayoutConfig) == 0x20);
extern ChallengeLayoutConfig lbl_1_data_B88[];
extern u16 lbl_1_bss_2FAC;
extern DrawingSceneStruct* lbl_1_bss_2FCC;
extern ChallengeLayoutConfig lbl_1_data_CC8[];
ChallengeLayoutPosition* fn_80035F20(s32 id, s32 mode, s32 index, s16 next);
void fn_80035ED0(s32 mode);
void fn_80035EEC(s32 id, s32 index);
void fn_1_8CD4(void);
void fn_1_8DBC(void);
void fn_80034E20(DrawingSceneStruct* scene, ChallengeLayoutConfig* config);
void fn_1_8F34(void);
void fn_1_90B8(void);
void fn_1_90E4(s32 value);
typedef struct ChallengeLayoutState {
    u8 _pad0[2];
    u8 selected;
    u8 _pad3;
    u16 index;
    u8 loaded;
    u8 mode;
    u8 field8;
    u8 field9;
    u8 _padA[6];
    u8 field10;
    u8 previous;
    u8 _pad12[6];
    u16 previewIndex;
    u8 _pad1A[2];
    s32 loadIndex;
    u8** archiveEntries;
    DrawingSceneStruct* item;
    u8 field28;
} ChallengeLayoutState;
extern ChallengeLayoutState lbl_1_bss_2FA8;
typedef struct ChallengeLayoutInput { u8 _pad0[0x69]; u8 mode; } ChallengeLayoutInput;
extern ChallengeLayoutInput lbl_8039C3E0;
void fn_1_9290(void);
void fn_1_9380(void);
void fn_1_96A4(void);
void fn_1_96D0(void);
void fn_1_96D4(void);
void fn_1_973C(void);
void fn_1_97B8(void);
void fn_1_97E4(void);
void fn_1_9AB0(void);

#endif // !__CHALLENGE_rep_0250_H_
