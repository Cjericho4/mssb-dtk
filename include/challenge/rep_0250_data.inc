/* Writable tables for the Challenge texture and layout viewer. */
#include "Unknown/disk_file_desc.h"
#pragma pool_data on
#pragma force_active on

typedef struct ChallengeLayoutTitle {
    u16 count;
    char _pad2[30];
    char names[5][32];
} ChallengeLayoutTitle;
ChallengeLayoutTitle lbl_1_data_AB0 = {
    3, { 0 }, { " 2D   VIEWER", "MOVIE VIEWER", "TEST MOVIE 0", "TEST MOVIE 1", "TEST MOVIE 2" }
};
DiskFileDesc lbl_1_data_B70 = { 0x40B, 0x4037CF5C, 0x18B3A800, 0x208AF0 };
u32 lbl_1_data_B80 = 0x10000;
static s32 countdown = 3000;

ChallengeLayoutConfig lbl_1_data_B88[] = {
    { 0, 0, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 3 },
};

ChallengeLayoutConfig lbl_1_data_BC8[] = {
    { 0, 0, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 0, 0, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 0, 0, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 0, 2, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 3 },
};

static ChallengeLayoutConfig animatedLayout[] = {
    { 0, 5, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 0, 4, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 0, { 0 }, 0, 0, 1, 0 },
    { 3 },
};

ChallengeLayoutConfig lbl_1_data_CC8[] = {
    { 0, 8, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 10, { 0 }, 0, 0, 1, 0 },
    { 0, 9, 0, 0, 0xFFFFFFFF, 1, 5, 0xFF, 10, { 0 }, 0, 0, 1, 0 },
    { 3 },
};

static char textureNames[12][32] = {
    "TEX_TEST1", "TEX_TEST2", "TEX_TEST3", "TEX_TEST4", "TEX_TEST5", "TEX_TEST6",
    "TEX_TEST7", "TEX_TEST8", "TEX_TEST9", "TEX_TEST10", "TEX_TEST11", "GAME_TD",
};

typedef struct ChallengeLayoutArchive {
    u16 count;
    u16 flags;
    union {
        u32 offsets[3];
        u8* entries[3];
    } messages;
    u16 text[42];
} ChallengeLayoutArchive;
STATIC_ASSERT(sizeof(ChallengeLayoutArchive) == 0x64);
static ChallengeLayoutArchive layoutArchive = {
    3, 0x0D0E, { { 0x10, 0x2E, 0x4C } },
    {
        0x83A4, 0x8946, 0x4002, 0x8326, 0x8598, 0x4002, 0x007C,
        0x004D, 0x008A, 0x003E, 0x0090, 0x4002, 0x8259, 0x8CC5,
        0x4000, 0x0027, 0x0036, 0x0024, 0x0027, 0x0024, 0x0036,
        0x0027, 0x0036, 0x0024, 0x0029, 0x0024, 0x0027, 0x0036,
        0x0029, 0x4000, 0x002A, 0x0027, 0x0036, 0x002A, 0x0029,
        0x0036, 0x002B, 0x0029, 0x0036, 0x0036, 0x002B, 0x4000,
    },
};

static DiskFileDesc layoutResources[11] = {
    { 0x40B, 0x4005BDE4, 0xEAB5000, 0x161A0 },
    { 0x40B, 0x40002BDC, 0xEACB800, 0x1430 },
    { 0x40B, 0x40004E98, 0xEACD000, 0x1E18 },
    { 0x40B, 0x40011910, 0xEACF000, 0x6C30 },
    { 0x40B, 0x40006038, 0xEAD6000, 0x338C },
    { 0x40B, 0x40006044, 0xEAD9800, 0x3390 },
    { 0x40B, 0x40004380, 0xEADD000, 0x18DC },
    { 0x40B, 0x4000124C, 0xEADF000, 0x488 },
    { 0x40B, 0x40000478, 0xEADF800, 0x208 },
    { 0x40B, 0x40002E6C, 0xEAE0000, 0x1510 },
    { 0x40B, 0x4000785C, 0xEAE1800, 0x23A8 },
};
u8 lbl_1_data_FBC = 1;
#pragma explicit_zero_data on
u8 lbl_1_data_FBD = 0;
#pragma explicit_zero_data reset
static u16 previewGlyph = 3;

#pragma force_active reset
#pragma pool_data off
