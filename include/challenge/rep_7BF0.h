#ifndef __CHALLENGE_rep_7BF0_H_
#define __CHALLENGE_rep_7BF0_H_

#include "mssbTypes.h"
#include "challenge/rep_7978.h"
#include "UnknownHeaders.h"

typedef struct Rep7BF0Globals80366158 {
    /* 0x0 */ u8 _pad0[8];
    /* 0x8 */ s32 unk8;
} Rep7BF0Globals80366158;
extern Rep7BF0Globals80366158 lbl_80366158;
void fn_800AD038(s32 arg0);
void fn_800A97D0(s32 arg0, s32 arg1);
void fn_1_AF4(s32 arg0, s32 arg1, f32 arg2);

typedef struct Rep7BF0Unk471BC {
    /* 0x00 */ u8 _pad0[0x1C];
} Rep7BF0Unk471BC;
extern Rep7BF0Unk471BC lbl_1_bss_471BC;
typedef struct Rep7BF0View471D8 {
    union {
        Rep7978Camera camera;
        u8 storage[0x154];
        struct {
            u8 _pad0[0x50];
            f32 frame;
            u8 _pad54[0x64];
            Mtx transform;
            Vec direction;
            Quaternion rotation;
            u8 _pad104[0x18];
            Vec localPosition;
            Vec worldPosition;
            u8 _pad134[12];
            Vec normal;
        };
    };
} Rep7BF0View471D8;
STATIC_ASSERT(sizeof(Rep7BF0View471D8) == 0x154);
extern Rep7BF0View471D8 lbl_1_bss_47068;
extern Rep7978Camera lbl_1_bss_471D8;
void fn_80048BEC(Rep7BF0Unk471BC* arg0, s32 arg1, s32 arg2);

void fn_1_2858C(Rep7978Camera* camera, u16 buttons, u16 held, u16 pressed, ChallengeAxes* axes);
void fn_1_289C0(Rep7978Camera* camera);
extern ChallengeScriptData* lbl_1_data_11424[];
s32 fn_1_289E0(ChallengeScript* script, u16 buttons);
s32 fn_1_28AE0(ChallengeScript* script, u16 buttons);
typedef struct ChallengeScriptGlobals {
    s32 bounds[4];
    s32 frame, height, rotation;
    s32 position[3];
    s32 normal[3];
    s32 mode;
    u8 selection;
    u8 pending;
} ChallengeScriptGlobals;
extern ChallengeScriptGlobals lbl_1_data_11300;
void fn_1_28C34(ChallengeScript* script, s32 mode, ChallengeScriptData* data);
void fn_1_28CE8(DrawingSceneStruct* scene);
void fn_1_2905C(void);
void fn_1_2935C(Rep7BF0View471D8* view);
void fn_80037768(Rep7BF0View471D8* view, s32 kind, s32 mode, f32 a, f32 b, f32 c, f32 d);
void fn_1_29414(DrawingSceneStruct* scene);
void fn_1_2948C(void);
void fn_1_295E8(void);
void fn_1_29A48(void);
void fn_1_29A9C(void);

#endif // !__CHALLENGE_rep_7BF0_H_
