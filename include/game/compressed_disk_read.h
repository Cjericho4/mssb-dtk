#ifndef GAME_COMPRESSED_DISK_READ_H
#define GAME_COMPRESSED_DISK_READ_H

#include "mssbTypes.h"

typedef struct _CompressedDiskRead {
    u32 OriginalSize_CompressedFlagInTopBits_;
    u32 diskLocation;
    u32 compressedSize;
    u32 padding;
} CompressedDiskRead;
STATIC_ASSERT(sizeof(CompressedDiskRead) == 0x10);

#endif
