/* Selection tables and labels for the Challenge character preview. */
#pragma force_active on
extern const char lbl_1_rodata_660[], lbl_1_rodata_66C[], lbl_1_rodata_678[];
extern const char lbl_1_rodata_684[], lbl_1_rodata_690[], lbl_1_rodata_69C[];
extern const char lbl_1_rodata_6A8[], lbl_1_rodata_6B4[], lbl_1_rodata_6C0[];
extern const char lbl_1_rodata_6CC[], lbl_1_rodata_6D8[], lbl_1_rodata_6E4[];
extern const char lbl_1_rodata_6F0[], lbl_1_rodata_6FC[], lbl_1_rodata_708[];
extern const char lbl_1_rodata_714[], lbl_1_rodata_720[], lbl_1_rodata_72C[];
extern const char lbl_1_rodata_738[], lbl_1_rodata_744[], lbl_1_rodata_750[];
extern const char lbl_1_rodata_75C[], lbl_1_rodata_768[], lbl_1_rodata_774[];
extern const char lbl_1_rodata_780[], lbl_1_rodata_78C[], lbl_1_rodata_798[];
extern const char lbl_1_rodata_7A4[], lbl_1_rodata_7B0[], lbl_1_rodata_7BC[];
extern const char lbl_1_rodata_7C8[], lbl_1_rodata_7D4[], lbl_1_rodata_7E0[];
extern const char lbl_1_rodata_7EC[], lbl_1_rodata_7F8[], lbl_1_rodata_804[];
extern const char lbl_1_rodata_810[], lbl_1_rodata_81C[], lbl_1_rodata_828[];
extern const char lbl_1_rodata_834[], lbl_1_rodata_840[], lbl_1_rodata_84C[];
extern const char lbl_1_rodata_858[], lbl_1_rodata_864[], lbl_1_rodata_870[];
extern const char lbl_1_rodata_87C[], lbl_1_rodata_888[], lbl_1_rodata_894[];
extern const char lbl_1_rodata_8A0[], lbl_1_rodata_8AC[], lbl_1_rodata_8B8[];
extern const char lbl_1_rodata_8C4[], lbl_1_rodata_8D0[], lbl_1_rodata_8DC[];
extern const char lbl_1_rodata_8E8[], lbl_1_rodata_8F0[], lbl_1_rodata_8F8[];
extern const char lbl_1_rodata_900[], lbl_1_rodata_908[], lbl_1_rodata_910[];
extern const char lbl_1_rodata_914[];

s16 lbl_1_data_1DC0[22][2] = {
    { 22, 16 },
    { 23, 17 },
    { 24, 18 },
    { 25, 19 },
    { 26, 20 },
    { 27, 21 },
    { 32, 28 },
    { 33, 29 },
    { 34, 30 },
    { 35, 31 },
    { 38, 37 },
    { 40, 39 },
    { 61, 60 },
    { -1, 0 },
    { 74, 75 },
    { -1, 0 },
    { 47, 52 },
    { 48, 53 },
    { 49, 54 },
    { 50, 55 },
    { 51, 56 },
    { -1, 0 },
};

typedef struct ChallengePreviewSelection {
    s16 pairs[9][2];
    s16 characterOrder[62];
    u8 settings[98];
    u8 showBounds; /* lbl_1_data_1F1A, toggled by fn_1_15CE0 */
    u8 _pad103;
} ChallengePreviewSelection;
STATIC_ASSERT(sizeof(ChallengePreviewSelection) == 0x104);

ChallengePreviewSelection lbl_1_data_1E18 = {
    {
        { 65, 71 },
        { 66, 72 },
        { 67, 73 },
        { 68, 74 },
        { 69, 75 },
        { 70, 76 },
        { -1, 0 },
        { 47, 52 },
        { -1, 0 },
    },
    {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 14, 15,
        13, 12, 11, 10, 22, 23, 24, 25, 26, 27, 16, 17,
        18, 19, 20, 21, 32, 33, 34, 35, 28, 29, 30, 31,
        36, 38, 37, 40, 39, 41, 42, 43, 44, 45, 46, 47,
        48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
        61, 60,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 14,
        15, 16, 17, 18, 19, 20, 21, 22, 23, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
        1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 1,
    },
    1, 0,
};

static const char* previewCharacterNames[54] = {
    lbl_1_rodata_660, lbl_1_rodata_66C, lbl_1_rodata_678,
    lbl_1_rodata_684, lbl_1_rodata_690, lbl_1_rodata_69C,
    lbl_1_rodata_6A8, lbl_1_rodata_6B4, lbl_1_rodata_6C0,
    lbl_1_rodata_6CC, lbl_1_rodata_6D8, lbl_1_rodata_6E4,
    lbl_1_rodata_6F0, lbl_1_rodata_6FC, lbl_1_rodata_708,
    lbl_1_rodata_714, lbl_1_rodata_720, lbl_1_rodata_72C,
    lbl_1_rodata_738, lbl_1_rodata_744, lbl_1_rodata_750,
    lbl_1_rodata_75C, lbl_1_rodata_768, lbl_1_rodata_774,
    lbl_1_rodata_780, lbl_1_rodata_78C, lbl_1_rodata_798,
    lbl_1_rodata_7A4, lbl_1_rodata_7B0, lbl_1_rodata_7BC,
    lbl_1_rodata_7C8, lbl_1_rodata_7D4, lbl_1_rodata_7E0,
    lbl_1_rodata_7EC, lbl_1_rodata_7F8, lbl_1_rodata_804,
    lbl_1_rodata_810, lbl_1_rodata_81C, lbl_1_rodata_828,
    lbl_1_rodata_834, lbl_1_rodata_840, lbl_1_rodata_84C,
    lbl_1_rodata_858, lbl_1_rodata_864, lbl_1_rodata_870,
    lbl_1_rodata_87C, lbl_1_rodata_888, lbl_1_rodata_894,
    lbl_1_rodata_8A0, lbl_1_rodata_8AC, lbl_1_rodata_8B8,
    lbl_1_rodata_8C4, lbl_1_rodata_8D0, lbl_1_rodata_8DC,
};

static char previewPositionNames[14][64] = {
    "PITCHER",
    "CATCHER",
    "1B     ",
    "2B     ",
    "3B     ",
    "SS     ",
    "LEFT   ",
    "CENTER ",
    "RIGHT  ",
    "BATTER ",
    "RUNNER1",
    "RUNNER2",
    "RUNNER3",
    "",
};

static const char* previewMotionCategories[7] = {
    lbl_1_rodata_8E8, lbl_1_rodata_8F0, lbl_1_rodata_8F8, lbl_1_rodata_900,
    lbl_1_rodata_908, lbl_1_rodata_910, lbl_1_rodata_914,
};

struct {
    u8 enabled[1][7];
    u8 _pad7;
} lbl_1_data_2390 = { { { 1, 1, 1, 1, 1, 1, 1 } }, 0 };
#pragma force_active reset
