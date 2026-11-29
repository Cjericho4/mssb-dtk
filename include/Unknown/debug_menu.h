#ifndef UNKNOWN_DEBUG_MENU_H
#define UNKNOWN_DEBUG_MENU_H

#include "mssbTypes.h"

typedef struct ChallengeScriptData ChallengeScriptData;
struct ChallengeScript;
typedef struct ChallengeScriptEntry {
    u32 unk0;
    ChallengeScriptData* data;
    s32 minimum, maximum;
    s32 steps[3]; /* normal, fine and coarse change */
    s32* value;
    u32 buttons;
    s32 target;
    s32 (*select)(struct ChallengeScript* script, u16 buttons);
} ChallengeScriptEntry;
typedef struct ChallengeScript {
    union { ChallengeScriptData* data; const char* name; };
    s32 count;
    s32 kind; /* maximum visible entries */
    s32 state; /* first visible entry */
    s32 timer; /* selected entry */
    s32 enabled; /* wrap selections at either end */
    ChallengeScriptEntry* entries;
} ChallengeScript;

s32 fn_80048820(ChallengeScript* menu, u16 buttons, u16 held, u16 pressed, u8 axis);

#endif
