#ifndef __CHALLENGE_gap_4DD8_H_
#define __CHALLENGE_gap_4DD8_H_

#include "mssbTypes.h"

typedef struct ChallengeMaterial ChallengeMaterial;
typedef union ChallengeMaterialRef {
    u32 offset;
    ChallengeMaterial* material;
} ChallengeMaterialRef;
typedef struct ChallengeMaterialBlock {
    u16 lastIndex;
    u16 reserved;
    ChallengeMaterialRef entries[1];
} ChallengeMaterialBlock;
void fn_1_4DD8(ChallengeMaterialBlock* block);

#endif // !__CHALLENGE_gap_4DD8_H_
