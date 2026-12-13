#ifndef __UNKNOWN_FILE_0X800097A0_H_
#define __UNKNOWN_FILE_0X800097A0_H_

#include "mssbTypes.h"

// Path records handed to ConvertPathToEntryNum, which reads the leading path.
typedef struct {
    /* 0x0 */ char* path;
    /* 0x4 */ u32 unk4[3];
} FileEntry;

extern FileEntry lbl_800E8EE8;
extern FileEntry lbl_800E8EF8;
extern const char lbl_800E6550[];
extern const char lbl_800E655C[];

void handleLoadingProcess(void);

#endif // !__UNKNOWN_FILE_0X800097A0_H_
