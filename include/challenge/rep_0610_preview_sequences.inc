/* Editable effect settings, animation presets and blend-preview parameters. */
#pragma force_active on

typedef struct ChallengeEffectSettings {
    s32 selection;
    s32 mode;
    s32 _unk8[3];
    s32 forwardVelocity;
    s32 forwardAcceleration;
    s32 _unk1C;
} ChallengeEffectSettings;
/* The menu indexes both the effect parameters and its adjacent motion settings. */
typedef union ChallengeEffectEditor {
    s32 fields[26];
    struct {
        ChallengeCopyValues values;
        s32 parameters[14];
        ChallengeEffectSettings motion;
    };
} ChallengeEffectEditor;
typedef struct ChallengeChoiceCell {
    s8 active;
    s8 flags;
    s16 table;
    s16 entry;
    s16 value;
} ChallengeChoiceCell;
typedef struct ChallengeChoicePage {
    char label[16];
    ChallengeChoiceCell choices[8];
} ChallengeChoicePage;
typedef struct ChallengeChoicePages {
    s16 count;
    s16 selected;
    ChallengeChoicePage* pages;
} ChallengeChoicePages;

typedef struct ChallengeEffectPreset {
    ChallengeCopyValues values;
    s32 parameters[16];
} ChallengeEffectPreset;
typedef struct ChallengeEffectControls {
    u8 fields[16];
    const char* labels[3];
} ChallengeEffectControls;
typedef struct ChallengePreviewBlend {
    f32 scale;
    u32 background;
    f32 farPlane;
    f32 depth;
    u32 gradient[2];
} ChallengePreviewBlend;

extern ChallengeEffectSettings lbl_800F787C;
extern const char lbl_1_rodata_7328[], lbl_1_rodata_7330[], lbl_1_rodata_733C[];
extern const char lbl_1_rodata_7350[], lbl_1_rodata_7354[], lbl_1_rodata_7358[];

u8 lbl_1_data_F0A8[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 20, 21, 22, 23, 24 };
ChallengeEffectPreset lbl_1_data_F0BC = {
    { { { 0, 4, 20 } }, 80000 },
    { 30000, 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 0, 0, 0, -256, 0, 75000, 0 },
};
ChallengeEffectEditor lbl_1_data_F10C = { {
    0, 4, 2, 80000, 30000, 78000, 50, 5, 109000, 101000, 0, 40, 12800000,
    8000000, 0, 0, -256, 0, 0, 0, 0, 40000, 128, 64, 50000, -1000,
} };
ChallengeEffectSettings* lbl_1_data_F174[2] = { &lbl_1_data_F10C.motion, &lbl_800F787C };
u16 lbl_1_data_F17C[6] = { 7, 8, 4, 5, 6, 0xFFFF };

ChallengeEffectPreset lbl_1_data_F188 = {
    { { { 0, 7, 3 } }, 100000 },
    { 30000, 10000, 12, 8, 110000, 50000, 0, 60, 4500000, 20000000, 0, 2000000, -256, 0, 75000, 0 },
};
ChallengeEffectPreset lbl_1_data_F1D8 = {
    { { { 0, 7, 10 } }, 18000 },
    { 20000, 60000, 12, 6, 109000, 101000, 0, 60, 4500000, 9400000, -1000000, 4500000, -256, 0, 75000, 0 },
};
ChallengeEffectPreset lbl_1_data_F228 = {
    { { { 0, 4, 1 } }, 60000 },
    { 10000, 50000, 30, 8, 104000, 105999, 0, 90, 12800000, 10000000, 1000000, 6000000, 1010580480, 0, 75000, 0 },
};
ChallengeCopyValues* lbl_1_data_F278[3] = {
    &lbl_1_data_F188.values, &lbl_1_data_F1D8.values, &lbl_1_data_F228.values,
};
ChallengeEffectControls lbl_1_data_F284 = {
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 },
    { lbl_1_rodata_7328, lbl_1_rodata_7330, lbl_1_rodata_733C },
};
s32 lbl_1_data_F2A0[21] = {
    0, 25, 100, 40, 60, 18000, 20000, -2000000, 2000000, 80000, 100000,
    200, -1, 0, 0, 1, 0, 0, 0, 0, 0,
};

ChallengeChoicePage lbl_1_data_F2F4[6] = {
    { "TEST", {
        { 1, 55, 0, 27, -2 },
        { 1, 30, 0, 0, -2 },
        { 1, 30, 0, 0, -2 },
        { 1, 30, 0, 0, -2 },
        { 1, 30, 0, 0, -2 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    } },
    { "TEST", {
        { 1, 30, 0, 0, -2 },
        { 1, 8, 0, 2, -2 },
        { 1, 9, 0, 5, -2 },
        { 1, 21, 0, 3, -2 },
        { 1, 30, 0, 0, -2 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    } },
    { "TEST", {
        { 1, 30, 0, 0, -2 },
        { 1, 30, 0, 1, -2 },
        { 1, 40, 0, 10, -2 },
        { 1, 9, 0, 8, -2 },
        { 1, 17, 0, 9, -2 },
        { 1, 10, 0, 4, -2 },
        { 1, 30, 0, 0, -2 },
        { 0, 0, 0, 0, 0 },
    } },
    { "TEST", {
        { 1, 30, 0, 0, -2 },
        { 1, 5, 0, 11, -2 },
        { 1, 40, 0, 12, -2 },
        { 1, 15, 0, 13, -2 },
        { 1, 30, 0, 0, -2 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    } },
    { "TEST", {
        { 1, 30, 0, 0, -2 },
        { 1, 26, 0, 7, -2 },
        { 1, 30, 0, 0, -2 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    } },
    { "", {
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    } },
};
ChallengeChoicePages lbl_1_data_F4D4 = { 0, 0, lbl_1_data_F2F4 };
const char* lbl_1_data_F4DC[3] = { lbl_1_rodata_7350, lbl_1_rodata_7354, lbl_1_rodata_7358 };
u16 lbl_1_data_F4E8[4][2] = { { 20, 26 }, { 60, 61 }, { 60, 61 }, { 74, 75 } };
ChallengeView lbl_1_data_F4F8[2] = { { 0, fn_1_C9E0 }, { 0, fn_1_C9E0 } };

f32 lbl_1_data_F568 = 0.5f;
u16 lbl_1_data_F56C = 20;
u16 lbl_1_data_F56E = 26;
ChallengePreviewBlend lbl_1_data_F570 = { 1.0f, 0x00000080, 16777216.0f, 16777215.0f, { 0xFFFF00C0, 0xFFFF0000 } };

#pragma force_active reset
