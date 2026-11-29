#ifndef UNKNOWN_DISK_FILE_DESC_H
#define UNKNOWN_DISK_FILE_DESC_H

#include "mssbTypes.h"
#include "game/compressed_disk_read.h"

/* disc file descriptor, 16 bytes */
typedef struct DiskFileDesc {
    /* 0x0 */ u32 flags;                     /* 0x40B */
    /* 0x4 */ u32 sizeFlags;                 /* 0x40000000 | uncompressed size */
    /* 0x8 */ u32 discOffset;
    /* 0xC */ u32 compressedSize;
} DiskFileDesc;

typedef union Gap8001E460Entry {
    DiskFileDesc desc;
    CompressedDiskRead transfer;
    u8 _pad0[0x10];
} Gap8001E460Entry;

#endif
