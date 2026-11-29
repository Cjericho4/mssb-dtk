/* Initial state for the Challenge animation viewer and its double-buffered draw commands. */
#include "game/compressed_disk_read.h"
#include "Unknown/disk_file_desc.h"

typedef struct ChallengePreviewResources {
    CompressedDiskRead extraTexture;
    union { DiskFileDesc discFile; CompressedDiskRead transfer; } model;
    u8 options[2];
    u8 _pad22[14];
    const char* labels[2];
} ChallengePreviewResources;
STATIC_ASSERT(sizeof(ChallengePreviewResources) == 0x38);

typedef struct ChallengePreviewSetup {
    s8 selection;
    u8 value1;
    u8 _pad2[2];
    const char* labels[2];
    ChallengeView passes[2];
} ChallengePreviewSetup;
STATIC_ASSERT(sizeof(ChallengePreviewSetup) == 0x7C);

extern const char lbl_1_rodata_72BC[], lbl_1_rodata_72C4[];
extern const char lbl_1_rodata_72CC[], lbl_1_rodata_72D8[];
extern const char lbl_1_rodata_72E4[], lbl_1_rodata_72E8[];

u8 lbl_1_data_A938[8] = { 75, 45, 0, 63, 61, 105, 0, 0 };

ChallengePreviewResources lbl_1_data_A940 = {
    { 0, 0x200, 0x18AAF800, 0x15450 },
    { { 0x40B, 0x400204C0, 0x191C1800, 0x13FCC } },
    { 3, 3 },
    { 0 },
    { lbl_1_rodata_72BC, lbl_1_rodata_72C4 }, /* HAND, GLOVE */
};

s16 lbl_1_data_A978[54] = {
     0,  1,  2,  3,  4,  5,  6,  7,  8,
     9, 10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26,
    27, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44,
    45, 46, 47, 48, 49, 50, 51, 52, 53,
};

ChallengeView previewBounds[2] = { { 0, fn_1_11714 }, { 0, fn_1_11714 } };
ChallengeView lbl_1_data_AA54[2] = { { 2, fn_1_1125C }, { 2, fn_1_1125C } };
ChallengeView lbl_1_data_AAC4[2] = { { 2, fn_1_10CEC }, { 2, fn_1_10CEC } };
ChallengeView lbl_1_data_AB34[2] = { { 2, fn_1_C5AC }, { 2, fn_1_C5AC } };

f32 lbl_1_data_ABA4 = 0.5f;

ChallengeAnimationMenu lbl_1_data_ABA8 = {
    1,
    { 0 },
    { lbl_1_rodata_72CC, lbl_1_rodata_72D8 }, /* MARIO CRAY, MARIO GRASS */
};

void (*previewMenuCallbacks[18])(void) = {
    fn_1_15170, fn_1_14FB8, fn_1_165E0, fn_1_15CE0, fn_1_15760, fn_1_1540C,
    fn_1_151F8, fn_1_E098,  fn_1_EA20,  fn_1_106C4, fn_1_10458, fn_1_10044,
    fn_1_FB98,  fn_1_F6E4,  fn_1_F37C,  fn_1_F2F8,  fn_1_F0D0,  fn_1_F040,
};
char previewCameraLabel[64] = "CAMERA";
char previewModelLabel[64] = "MODEL";
ChallengePreviewCommand previewProjection[2] = { { 2, fn_1_17954 }, { 2, fn_1_17954 } };
f32 previewCameraOffset = -2.0f;

ChallengePreviewSetup lbl_1_data_AC90 = {
    -1, 10, { 0 },
    { lbl_1_rodata_72E4, lbl_1_rodata_72E8 },
    { { 2, fn_1_12F18 }, { 2, fn_1_12F18 } },
};
