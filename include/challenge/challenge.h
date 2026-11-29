#ifndef __CHALLENGE_challenge_H_
#define __CHALLENGE_challenge_H_

#include "mssbTypes.h"
#include "UnknownHeaders.h"

typedef struct Gap9EA0State {
    /* 0x00 */ u8 selection;
    /* 0x01 */ u8 pending;
    /* 0x02 */ u8 _pad2[0xA];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 _pad10[0x14];
    /* 0x24 */ s32 slots[11];
} Gap9EA0State;
extern Gap9EA0State lbl_1_common_bss_49A78;

typedef struct ChallengeScriptData ChallengeScriptData;
struct ChallengeScript;
typedef struct ChallengeScriptEntry {
    u32 unk0;
    ChallengeScriptData* data;
    s32 minimum, maximum;
    s32 step, fineStep, coarseStep;
    s32* value;
    u32 buttons;
    s32 target;
    s32 (*select)(struct ChallengeScript* script, u16 buttons);
} ChallengeScriptEntry;
typedef struct ChallengeScript {
    ChallengeScriptData* data;
    s32 count;
    s32 kind;
    s32 state;
    s32 timer;
    s32 enabled;
    ChallengeScriptEntry* entries;
} ChallengeScript;

typedef struct ChallengeAxes {
    u8 bytes[6];
} ChallengeAxes;

typedef struct ChallengeController {
    u16 buttons, held, pressed;
    u8 _pad6[0xA];
    s8 stickX, stickY, substickX, substickY;
    u8 triggerLeft, triggerRight;
    u8 _pad16[0xA];
} ChallengeController;
STATIC_ASSERT(sizeof(ChallengeController) == 0x20);

/* Most challenge screens read the first controller. The rope editor also reads port four. */
typedef union ChallengeInput {
    struct {
        u16 buttons, held, pressed;
        u8 _pad6[0xA];
        ChallengeAxes axes;
    };
    ChallengeController controllers[4];
} ChallengeInput;
STATIC_ASSERT(sizeof(ChallengeInput) == 0x80);
extern ChallengeInput lbl_803C77B8;

/* Challenge scenes' view of a DrawingSceneStruct/QueueEntry: these scenes
   use the bytes after 0x14 as their own word/byte fields. */
typedef struct ChallengeScene {
    /* 0x00 */ void (*callback)(void);
    /* 0x04 */ u8 _pad4[8];
    /* 0x0C */ struct ChallengeScene* parent;
    /* 0x10 */ s16 loadingState;
    /* 0x12 */ u16 priority;
    union {
        struct {
        /* 0x14 */ union {
            s32 arg14;
            s32 (*resourceCallback)(u8* state);
            struct {
                s16 state14;
                s16 state16;
            };
        };
        /* 0x18 */ u8 byte18;
        /* 0x19 */ u8 byte19;
        /* 0x1A */ u8 _pad1A[0xE];
        /* 0x28 */ s32 mode28;
        };
        f32 parameters[6]; /* 0x14..0x28 */
        u32 words[6];
        u16 halfwords[12];
        u8 bytes[24];
    };
    /* 0x2C */ union {
        u32 flags2C;
        f32 value2C;
    };
    /* 0x30 */ f32 value30;
    /* 0x34 */ u16 flags34;
    /* 0x36 */ u8 choice;
    /* 0x37 */ u8 cursor;
} ChallengeScene;

#endif // !__CHALLENGE_challenge_H_
