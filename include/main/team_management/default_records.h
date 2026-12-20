#ifndef __DEFAULT_RECORDS_H_
#define __DEFAULT_RECORDS_H_

#include "types.h"

/* Default record entry as stored in .data: every field a full word. */
typedef struct {
    s32 score;
    s32 count;
    s32 charID;
} DefaultResultEntry;

extern DefaultResultEntry lbl_800E88C4[6][5];
extern DefaultResultEntry lbl_800E8A2C[5];
extern DefaultResultEntry lbl_800E8A68[5];

#endif // !__DEFAULT_RECORDS_H_
