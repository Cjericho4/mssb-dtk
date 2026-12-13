#include "Unknown/File_0x80034e20.h"
#include "menus/text_53408.h"
#include "static/menu_control.h"
#include "text/text.h"
#include "menus/text_35EC0.h"
#include "Dolphin/GX/GXPixel.h"
#include "Unknown/File_0x80035838.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/dvdsys.h"
#include "menus/menu_work.h"
#include "HugeAnimStruct.h"
#include "menus/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "menus/dictionary.h"
#include "menus/text_579B4.h"

// Local prototypes and externs for symbols owned by other units.
extern u8 *menuControlVariables;
extern u8 *lbl_2_bss_1A8230;
extern u8 *lbl_2_bss_1A8234;
extern u8 *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
extern u8 lbl_2_bss_33FBCC[];
extern u8 lbl_2_bss_9E08[];
extern u8 challengeMapTexturesFileDescriptor[];
extern u8 skyPanoramaFileDescriptorChallengeMap[];
extern u8 g_d_GameSettings[];
extern u8 Static_Stats_Tables[];
extern u8 cardCheck[];
extern int menuCursors[];
extern u8 menuNumber[];
extern u8 lbl_800FEF70[];
extern u8 lbl_803C6CF8[];
extern u8 g_PadInput[];
extern u8 lbl_2_bss_9E10[];

void fn_2_52690(void);
void fn_80035B50(int arg0);
void fn_80042D38(u16 screen);
void changeScene(u8 scene, u16 arg1);
void fn_2_68E68(void);
void fn_2_47FF8(void);
void fn_2_47CFC(void);
void fn_2_54474(void);
void fn_80053FE8(void);
void fn_2_8E8A4(void);
void fn_800111B4(void *bank);
void fn_800216F8(s32 id, void (*callback)(void));
void pushDictionaryAudioGroup(void);
void fn_2_5389C(void);
void fn_2_1FFC4(s32 arg);
void fn_2_1FF10(s32 arg);
void fn_2_1FF14(s32 arg);
void fn_2_1FF0C(s32 arg);
void menuCamera_snapToPreset(void);
void fn_2_489DC(void);
void fn_2_4E878(void *item, void *data);
void fn_2_4E858(void *item);
void fn_8000F8F4(void *item);

// One 0x18-byte entry of the per-table array at lbl_2_bss_1A8230 / 1A8234.
typedef struct Fn53Entry {
    /* 0x00 */ void *ptr;
    /* 0x04 */ u8 _04[0x0E - 0x04];
    /* 0x0E */ s16 index;
    /* 0x10 */ u8 _10[0x18 - 0x10];
} Fn53Entry;

// One 0x10-byte record of a source table that fills the 0x18-byte entries
// of lbl_2_bss_1A8230 / lbl_2_bss_1A8234.
typedef struct Fn54Rec {
    /* 0x00 */ void *ptr;
    /* 0x04 */ s16 j;
    /* 0x06 */ s16 f06;
    /* 0x08 */ s16 i;
    /* 0x0A */ s16 f0A;
    /* 0x0C */ s16 f0C;
    /* 0x0E */ u8 _0E[2];
} Fn54Rec;

DebugMenuText lbl_2_data_1F8F0 = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

s16 lbl_2_data_1FBB4[232] = {
    232, 234, 235, 236, 237, 239, 240, 241, 242, 243, 244, 245,
    248, 249, 255, 257, 259, 260, 261, 262, 263, 265, 266, 267,
    268, 269, 270, 273, 274, 275, 277, 278, 279, 281, 282, 283,
    284, 285, 286, 287, 288, 289, 290, 291, 292, 293, 294, 296,
    297, 298, 299, 300, 301, 302, 303, 304, 305, 307, 308, 309,
    310, 311, 312, 313, 315, 316, 317, 318, 319, 320, 322, 323,
    324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 336,
    345, 346, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357,
    358, 359, 360, 361, 362, 363, 365, 366, 367, 368, 369, 370,
    371, 372, 373, 374, 376, 377, 379, 380, 381, 382, 383, 384,
    387, 389, 391, 392, 393, 394, 395, 396, 397, 399, 400, 401,
    402, 404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414,
    417, 420, 422, 423, 424, 425, 426, 428, 429, 430, 431, 432,
    433, 434, 435, 436, 437, 438, 440, 441, 442, 444, 446, 447,
    448, 450, 451, 452, 453, 455, 457, 461, 462, 463, 464, 466,
    467, 468, 469, 471, 474, 475, 476, 477, 478, 479, 480, 481,
    483, 485, 486, 488, 489, 490, 491, 493, 495, 496, 498, 503,
    504, 505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515,
    516, 517, 518, 519, 520, 521, 522, 523, 524, 525, 526, 527,
    528, 529, 530, 0,
};

s16 lbl_2_data_1FD84[256] = {
    2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 1, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
    1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 2, 9, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1,
    2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
    2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 1, 1, 2, 2, 1, 1, 2, 1, 1, 1, 2, 2, 1, 1,
    1, 1, 2, 1, 1, 1, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 5, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 26, 52, 106, 140, 145, 193, 195,
    196, 210, 213, 0, 16640, 19200, 21248, 21504, 19968, 18432, 19712, 22784, 20992, 22272, 17408, 0,
};

MatchFileDescriptor recordsBookTexturesFileDescriptor[1] = {
    { 0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758 },
};

MatchFileDescriptor RecordsBookFiles[2] = {
    { 0x00000000, 0x00006526, 0x08EAE000, 0x00006528 },
    { 0x0000040B, 0x40036CD8, 0x1945F800, 0x00023828 },
};

UIRecordDescriptor lbl_2_data_1FFB4[49] = {
    {0, 19, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 24, {0}, 0xFFFFFFFF, 0, 17, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 13, {0}, 0xFFFFFFFF, 0, 19, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 17, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 26, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 26, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 26, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 26, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 26, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 18, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 16, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 27, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 27, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 29, {0x42, 0xC8, 0x00, 0x00, 0x42, 0x48, 0x00, 0x00}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 23, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 19, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 22, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 28, {0}, 0xFFFFFF00, 0, 6, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 25, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 21, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 15, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 15, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 15, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {1, 14, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 7, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0A, {0}, 1, 0},
    {0, 6, {0}, 0xFFFFFFFF, 0, 7, 43, 0x0A, {0}, 1, 0},
    {0, 8, {0}, 0xFFFFFFFF, 0, 7, 43, 0x0A, {0}, 1, 0},
    {0, 9, {0}, 0xFFFFFFFF, 0, 7, 45, 0x0A, {0}, 1, 0},
    {0, 9, {0}, 0xFFFFFFFF, 0, 7, 45, 0x0A, {0}, 1, 1},
    {UI_DESC_END},
};

Fn54Rec lbl_2_data_205D4[43] = {
    { (void *)fn_2_58510, 0, 0, 0, 27, 0, { 0, 0 } },
    { (void *)fn_2_58470, 1, 0, 0, 1, 0, { 0, 0 } },
    { (void *)fn_2_58328, 2, 0, 0, 2, 0, { 0, 0 } },
    { (void *)fn_2_581E0, 3, 0, 0, 3, 0, { 0, 0 } },
    { (void *)fn_2_58098, 4, 0, 3, 4, 0, { 0, 0 } },
    { (void *)fn_2_57BF8, 5, 0, 3, 5, 0, { 0, 0 } },
    { (void *)fn_2_57BF8, 6, 1, 3, 6, 0, { 0, 0 } },
    { (void *)fn_2_57BF8, 7, 2, 3, 7, 0, { 0, 0 } },
    { (void *)fn_2_57BF8, 8, 3, 3, 8, 0, { 0, 0 } },
    { (void *)fn_2_57BF8, 9, 4, 3, 9, 0, { 0, 0 } },
    { (void *)fn_2_57F50, 10, 0, 2, 10, 0, { 0, 0 } },
    { (void *)fn_2_579B4, 11, 0, 3, 11, 0, { 0, 0 } },
    { (void *)fn_2_5786C, 12, 0, 3, 12, 0, { 0, 0 } },
    { (void *)fn_2_57724, 13, 1, 3, 13, 0, { 0, 0 } },
    { (void *)fn_2_5754C, 14, 0, 5, 14, 0, { 0, 0 } },
    { (void *)fn_2_57294, 15, 0, 0, 15, 0, { 0, 0 } },
    { (void *)fn_2_57294, 16, 1, 0, 16, 0, { 0, 0 } },
    { (void *)fn_2_57294, 17, 2, 0, 17, 0, { 0, 0 } },
    { (void *)fn_2_57294, 18, 3, 0, 18, 0, { 0, 0 } },
    { (void *)fn_2_57294, 19, 4, 0, 19, 0, { 0, 0 } },
    { (void *)fn_2_57294, 20, 5, 0, 20, 0, { 0, 0 } },
    { (void *)fn_2_57294, 21, 6, 0, 21, 0, { 0, 0 } },
    { (void *)fn_2_57294, 22, 7, 0, 22, 0, { 0, 0 } },
    { (void *)fn_2_57294, 23, 8, 0, 23, 0, { 0, 0 } },
    { (void *)fn_2_57294, 24, 9, 0, 24, 0, { 0, 0 } },
    { (void *)fn_2_57294, 25, 10, 0, 25, 0, { 0, 0 } },
    { (void *)fn_2_570E4, 26, 0, 4, 26, 0, { 0, 0 } },
    { (void *)fn_2_56E8C, 27, 0, 2, 32, 6, { 0, 0 } },
    { (void *)fn_2_56E8C, 28, 1, 2, 33, 7, { 0, 0 } },
    { (void *)fn_2_56C34, 29, 0, 2, 34, 0, { 0, 0 } },
    { (void *)fn_2_56C34, 30, 1, 2, 35, 1, { 0, 0 } },
    { (void *)fn_2_5699C, 31, 0, 3, 36, 2, { 0, 0 } },
    { (void *)fn_2_56688, 32, 0, 3, 37, 0, { 0, 0 } },
    { (void *)fn_2_56688, 33, 1, 3, 38, 1, { 0, 0 } },
    { (void *)fn_2_56688, 34, 2, 3, 39, 2, { 0, 0 } },
    { (void *)fn_2_56688, 35, 3, 3, 40, 3, { 0, 0 } },
    { (void *)fn_2_56688, 36, 4, 3, 41, 4, { 0, 0 } },
    { (void *)fn_2_563C0, 37, 0, 3, 42, 8, { 0, 0 } },
    { (void *)fn_2_56160, 38, 0, 6, 43, 0, { 0, 0 } },
    { (void *)fn_2_55FD8, 39, 0, 6, 44, 0, { 0, 0 } },
    { (void *)fn_2_55DD8, 40, 0, 6, 45, 0, { 0, 0 } },
    { (void *)fn_2_55C5C, 41, 0, 6, 46, 0, { 0, 0 } },
    { (void *)fn_2_55AD4, 42, 0, 6, 47, 0, { 0, 0 } },
};

// The 0x18-byte entry that Fn54Rec is copied into.
typedef struct Fn54Entry {
    /* 0x00 */ void *ptr;
    /* 0x04 */ s16 unknown04;
    /* 0x06 */ s16 unknown06;
    /* 0x08 */ s16 j;
    /* 0x0A */ s16 f06;
    /* 0x0C */ s16 i;
    /* 0x0E */ s16 f0A;
    /* 0x10 */ s16 f0C;
    /* 0x12 */ s16 unknown12;
    /* 0x14 */ s16 unknown14;
    /* 0x16 */ u8 _16[2];
} Fn54Entry;

// .text:0x00054BAC size:0x4 mapped:0x80693C40
void fn_2_54BAC(void) {
    return;
}

// .text:0x00054B38 size:0x74 mapped:0x80693BCC
void fn_2_54B38(void) {
    if (hugeAnimStruct._307A == 2) {
        if (*(u8 *)(lbl_2_bss_1A8248 + 0x44F2) != 4) {
            fn_2_68E68();
        }
        fn_2_47FF8();
        if (*(u8 *)(lbl_2_bss_1A8248 + 0x44F2) != 4) {
            fn_2_47CFC();
        }
    }
    GXSetZCompLoc(FALSE);
}

// .text:0x000549B4 size:0x184 mapped:0x80693A48
void fn_2_549B4(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (*(s8 *)((u8 *)item + 0x28)) {
    case 0:
        screenTextArray.textBanks[2] = ARAMTransfer(RecordsBookFiles, 0, 1, 0);
        *(u8 *)((u8 *)item + 0x28) = 1;
        break;
    case 1:
        if (lbl_803C6CF8[0x715] == 1) {
            fn_800111B4(screenTextArray.textBanks[2]);
            *(u8 *)((u8 *)item + 0x28) = 2;
        }
        break;
    case 2:
        if (diskReadRelated(recordsBookTexturesFileDescriptor, 0xA) != 0) {
            *(u8 *)((u8 *)item + 0x28) = 3;
        }
        break;
    case 3:
        *(s16 *)((u8 *)item + 0x10) = 0;
        fn_800216F8(4, pushDictionaryAudioGroup);
        *(u8 *)((u8 *)item + 0x28) = 4;
        break;
    case 4:
        if (*(s16 *)((u8 *)item + 0x10) != 0) {
            *(s16 *)((u8 *)item + 0x10) = 0;
            *(u8 *)((u8 *)item + 0x28) = 5;
        }
        break;
    case 5: {
        DrawingSceneStruct *inserted;

        *(s16 *)(lbl_2_bss_1A824C + 0x197746) = 1;
        inserted = insertSceneTask(fn_2_8E8A4, 2);
        *(u8 *)((u8 *)inserted + 0x28) = 0;
        *(s16 *)((u8 *)inserted + 0x16) = 0xC;
        *(s16 *)((u8 *)item + 0x10) = 0;
        *(u8 *)((u8 *)item + 0x28) = 6;
        break;
    }
    case 6:
        if (*(s16 *)((u8 *)item + 0x10) == 1) {
            *(s16 *)((u8 *)item->currentDrawingItem + 0x10) = 1;
            removeCurrentDrawingItem();
            *(u8 *)((u8 *)item + 0x28) = 0;
        }
        break;
    }
}

// .text:0x00054890 size:0x124 mapped:0x80693924
void fn_2_54890(void) {
    Fn54Rec *src = (Fn54Rec *)lbl_2_data_205D4;
    s32 k;
    DrawingSceneStruct *item;

    menuNumber[9] = menuNumber[8];
    menuNumber[0] = 0x5C;
    menuNumber[8] = *(u16 *)(lbl_800FEF70 + 0x5C8);
    insertSceneTask(fn_80053FE8, 0);
    item = insertSceneTask(fn_2_5389C, 0);
    *(s16 *)((u8 *)item + 0x1C) = 0;
    *(s16 *)((u8 *)item + 0x1E) = 0;

    for (k = 0; k < 0x2B; k++) {
        Fn54Entry *dst = (Fn54Entry *)(lbl_2_bss_1A8234 + src[k].i * 0x5100 + src[k].j * 0x18);
        dst->ptr = src[k].ptr;
        dst->j = src[k].j;
        dst->f06 = src[k].f06;
        dst->i = src[k].i;
        dst->f0A = src[k].f0A;
        dst->f0C = src[k].f0C;
    }

    lbl_2_bss_1A8234[0x160000 + 0x2604] = 1;
    lbl_2_bss_1A8234[0x160000 + 0x2605] = 1;
    lbl_2_bss_1A8234[0x160000 + 0x2606] = 1;
    lbl_2_bss_1A8234[0x160000 + 0x2607] = 1;
    lbl_2_bss_1A8234[0x160000 + 0x260A] = 1;
}

// .text:0x00054874 size:0x1C mapped:0x80693908
void fn_2_54874(void) {
    *(s16 *)(lbl_2_bss_1A824C + 0x197754) = 0;
}

// .text:0x00054848 size:0x2C mapped:0x806938DC
void fn_2_54848(void) {
    *(s16 *)(lbl_2_bss_1A824C + 0x197754) = 1;
    *(s16 *)(lbl_2_bss_1A824C + 0x197752) = 10;
}

// .text:0x00054844 size:0x4 mapped:0x806938D8
void fn_2_54844(void) {
    return;
}

static inline void clearTableEntry(Fn54Entry *entry) {
    entry->ptr = NULL;
    entry->unknown04 = 0;
    entry->unknown06 = 0;
    entry->f0C = 0;
    entry->j = 0;
    entry->f06 = 0;
    entry->i = 0;
    entry->f0A = 0;
    entry->unknown12 = 0;
    entry->unknown14 = 0;
}

// .text:0x00054474 size:0x3D0 mapped:0x80693508
void fn_2_54474(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            Fn54Entry *dst = (Fn54Entry *)(lbl_2_bss_1A8234 + i * 0x5100 + j * 0x18);
            clearTableEntry(dst);
        }
    }
    for (i = 0; i < 0xA; i++) {
        for (j = 0; j < 0x360; j++) {
            Fn54Entry *dst = (Fn54Entry *)(lbl_2_bss_1A8230 + i * 0x5100 + j * 0x18);
            clearTableEntry(dst);
        }
    }
}

// .text:0x00054354 size:0x120 mapped:0x806933E8
void fn_2_54354(void *srcv, s32 count) {
    Fn54Rec *src = (Fn54Rec *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        Fn54Entry *dst = (Fn54Entry *)(lbl_2_bss_1A8234 + src[k].i * 0x5100 + src[k].j * 0x18);
        dst->ptr = src[k].ptr;
        dst->j = src[k].j;
        dst->f06 = src[k].f06;
        dst->i = src[k].i;
        dst->f0A = src[k].f0A;
        dst->f0C = src[k].f0C;
    }
}

// .text:0x00054234 size:0x120 mapped:0x806932C8
void fn_2_54234(void *srcv, s32 count) {
    Fn54Rec *src = (Fn54Rec *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        Fn54Entry *dst = (Fn54Entry *)(lbl_2_bss_1A8230 + src[k].i * 0x5100 + src[k].j * 0x18);
        dst->ptr = src[k].ptr;
        dst->j = src[k].j;
        dst->f06 = src[k].f06;
        dst->i = src[k].i;
        dst->f0A = src[k].f0A;
        dst->f0C = src[k].f0C;
    }
}

// .text:0x00054120 size:0x114 mapped:0x806931B4
void fn_2_54120(void) {
    s32 i;

    for (i = 0; i < 0x46; i++) {
        lbl_2_bss_1A8234[i + 0x160000 + 0x2604] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x264A] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x2690] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x26D6] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x271C] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x2762] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x27A8] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x27EE] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x2834] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x287A] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x28C0] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x2906] = 0;
        lbl_2_bss_1A8234[i + 0x160000 + 0x294C] = 0;
    }
}

// .text:0x0005400C size:0x114 mapped:0x806930A0
void fn_2_5400C(void) {
    s32 i;

    for (i = 0; i < 0xA; i++) {
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A04] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A0E] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A18] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A22] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A2C] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A36] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A40] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A4A] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A54] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A5E] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A68] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A72] = 0;
        lbl_2_bss_1A8230[i + 0x30000 + 0x2A7C] = 0;
    }
}

static inline void updateEntry(void *arg, Fn53Entry *entry) {
    void (*fn)(void *, Fn53Entry *) = (void (*)(void *, Fn53Entry *))entry->ptr;
    if (fn != NULL) {
        fn(arg, entry);
    }
}

// .text:0x00053F88 size:0x84 mapped:0x8069301C
void fn_2_53F88(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            updateEntry(arg, (Fn53Entry *)(lbl_2_bss_1A8234 + i * 0x5100 + j * sizeof(Fn53Entry)));
        }
    }
}

// .text:0x00053F04 size:0x84 mapped:0x80692F98
void fn_2_53F04(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < 0xA; i++) {
        for (j = 0; j < 0x360; j++) {
            updateEntry(arg, (Fn53Entry *)(lbl_2_bss_1A8230 + i * 0x5100 + j * sizeof(Fn53Entry)));
        }
    }
}

static inline TextGraphicsObject *entryObject(void *arg, Fn53Entry *entry) {
    return graphicsRelatedArray[((TextScene *)arg)->firstHandle + entry->index].object;
}

static inline void clearEntryObject(void *arg, Fn53Entry *entry) {
    if (entry->ptr != NULL) {
        *((u8 *)entryObject(arg, entry) + 0x68) = 0;
        entryObject(arg, entry)->flags &= ~0x2;
    }
}

// .text:0x00053DF8 size:0x10C mapped:0x80692E8C
void fn_2_53DF8(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            clearEntryObject(arg, (Fn53Entry *)(lbl_2_bss_1A8234 + i * 0x5100 + j * sizeof(Fn53Entry)));
        }
    }
}

// .text:0x00053CEC size:0x10C mapped:0x80692D80
void fn_2_53CEC(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 0x360; j++) {
            clearEntryObject(arg, (Fn53Entry *)(lbl_2_bss_1A8230 + i * 0x5100 + j * sizeof(Fn53Entry)));
        }
    }
}

static inline u8 *entryFlagRow(u8 **table, s16 index, s32 offset) {
    return *table + offset + index;
}

// .text:0x00053BC8 size:0x124 mapped:0x80692C5C
s16 fn_2_53BC8(void *arg) {
    s32 result = -1;
    s16 index = *(s16 *)((u8 *)arg + 0xC);
    u8 *row = entryFlagRow(&lbl_2_bss_1A8234, index, 0x160000);

    if (row[0x2604] != 0) {
        result = 0;
    } else if (row[0x264A] != 0) {
        result = 2;
    } else if (row[0x2834] != 0) {
        result = 5;
    } else if (row[0x2690] != 0) {
        result = 0x17;
    } else if (row[0x26D6] != 0) {
        result = 8;
    } else if (row[0x271C] != 0) {
        result = 0xB;
    } else if (row[0x2762] != 0) {
        result = 0xE;
    } else if (row[0x27A8] != 0) {
        result = 0x11;
    } else if (row[0x27EE] != 0) {
        result = 0x14;
    } else if (row[0x287A] != 0) {
        result = 0x18;
    } else if (row[0x28C0] != 0) {
        result = 0x1B;
    } else if (row[0x2906] != 0) {
        result = 0x1E;
    } else if (row[0x294C] != 0) {
        result = 0x21;
    }
    return result;
}

// .text:0x00053AA4 size:0x124 mapped:0x80692B38
s16 fn_2_53AA4(void *arg) {
    s32 result = -1;
    s16 index = *(s16 *)((u8 *)arg + 0xC);
    u8 *row = entryFlagRow(&lbl_2_bss_1A8230, index, 0x30000);

    if (row[0x2A04] != 0) {
        result = 0;
    } else if (row[0x2A0E] != 0) {
        result = 2;
    } else if (row[0x2A54] != 0) {
        result = 5;
    } else if (row[0x2A18] != 0) {
        result = 0x17;
    } else if (row[0x2A22] != 0) {
        result = 8;
    } else if (row[0x2A2C] != 0) {
        result = 0xB;
    } else if (row[0x2A36] != 0) {
        result = 0xE;
    } else if (row[0x2A40] != 0) {
        result = 0x11;
    } else if (row[0x2A4A] != 0) {
        result = 0x14;
    } else if (row[0x2A5E] != 0) {
        result = 0x18;
    } else if (row[0x2A68] != 0) {
        result = 0x1B;
    } else if (row[0x2A72] != 0) {
        result = 0x1E;
    } else if (row[0x2A7C] != 0) {
        result = 0x21;
    }
    return result;
}

// .text:0x0005389C size:0x208 mapped:0x80692930
void fn_2_5389C(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (*(u16 *)((u8 *)item + 0x1C)) {
    case 0:
        fn_2_4E878(item, lbl_2_data_1FFB4);
        *(u16 *)((u8 *)item + 0x1C) = 1;
        *(u16 *)((u8 *)item + 0x18) = 0;
        break;
    case 1:
        break;
    }

    fn_2_53F88(item);

    fn_2_54120();

    if (lbl_2_bss_1A8234[0x162992] != 0) {
        fn_8000F8F4(item);
        text_freeAllBlocks();
        fn_2_4E858(item);
        removeCurrentDrawingItem();
        *(u16 *)((u8 *)item + 0x1C) = 0;
        *(u16 *)((u8 *)item + 0x1E) = 0;
        lbl_2_bss_1A8234[0x162992] = 0;
    }
}

// .text:0x000535B0 size:0x2EC mapped:0x80692644
void fn_2_535B0(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 state = *(s8 *)((u8 *)item + 0x28);
    s32 i;

    switch (state) {
    case 0:
        *(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A4) = 0;
        *(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A0) = 0;
        *((u8 *)item + 0x28) = 1;
        break;
    case 1:
        fn_2_1FFC4(2);
        for (i = 0; i < 2; i++) {
            fn_2_1FF10(i);
            switch (i) {
            case 0:
                if (*(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A0) == i) {
                    u8 *entry = g_PadInput + *(s8 *)(lbl_2_bss_1A824C + 0x190000 + MENU_WORK_ACTIVE_PORT) * 0x20;
                    if ((*(u16 *)(entry + 2) & 0x100) || (*(s8 *)(g_PadInput + 0x13) > 0x32)) {
                        *((u8 *)item + 0x28) = 3;
                    }
                }
                break;
            case 1:
                if (*(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A0) == i) {
                    u8 *entry = g_PadInput + *(s8 *)(lbl_2_bss_1A824C + 0x190000 + MENU_WORK_ACTIVE_PORT) * 0x20;
                    if (*(u16 *)(entry + 2) & 0x102) {
                        lbl_2_bss_1A824C[0x190000 + 0x784A] = 1;
                        lbl_2_bss_1A824C[0x190000 + 0x7846] = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7845] = 1;
                        lbl_2_bss_9E10[0] = 1;
                        *((u8 *)item + 0x28) = 2;
                    }
                }
                break;
            }
        }
        {
            u8 *entry = g_PadInput + *(s8 *)(lbl_2_bss_1A824C + 0x190000 + MENU_WORK_ACTIVE_PORT) * 0x20;
            if ((*(u16 *)(entry + 2) & 0x200) || (*(s8 *)(g_PadInput + 0x13) > 0x32)) {
                *((u8 *)item + 0x28) = 3;
            }
        }
        break;
    case 2:
        fn_2_1FF14(1);
        for (i = 0; i < 1; i++) {
            fn_2_1FF0C(i);
            switch (i) {
            case 0:
                if (*(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A4) == i) {
                    u8 *entry = g_PadInput + *(s8 *)(lbl_2_bss_1A824C + 0x190000 + MENU_WORK_ACTIVE_PORT) * 0x20;
                    u16 flags = *(u16 *)(entry + 2);

                    if (flags & 0x200) {
                        lbl_2_bss_1A824C[0x190000 + 0x784A] = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7846] = 0;
                        *(u32 *)(lbl_2_bss_1A824C + 0x190000 + 0x76A4) = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7845] = 0;
                        *((u8 *)item + 0x28) = 1;
                    } else if (flags & 0x100) {
                        lbl_2_bss_9E10[0] ^= 1;
                    } else if (flags & 0x1000) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)lbl_2_bss_9E10[0] != 0) {
                        fn_2_489DC();
                    }
                }
                break;
            }
        }
        break;
    case 3:
        ((DrawingSceneStruct *)item->currentDrawingItem)->state = 1;
        removeCurrentDrawingItem();
        *((u8 *)item + 0x28) = 0;
        break;
    }
}

// .text:0x00053408 size:0x1A8 mapped:0x8069249C
void challengeMap(void) {
    switch ((*(u16 *)lbl_2_bss_33FBCC)) {
    case 0:
        if (diskReadRelated(challengeMapTexturesFileDescriptor, 8) != 0) {
            lbl_2_bss_33FBCC[0xD] = 0;
            if (*(u16 *)(menuControlVariables + 0x6) == 0x10) {
                (*(u16 *)lbl_2_bss_33FBCC) = 1;
                Static_Stats_Tables[0x4756] = 1;
            } else {
                (*(u16 *)lbl_2_bss_33FBCC) = 2;
            }
            if (g_MenuControl.sceneMode == 0xA && cardCheck[0x47] != 0) {
                changeScene(6, 6);
                changeScene(3, 6);
                fn_80035B50(8);
                g_MenuControl.sceneMode = 9;
                g_MenuControl.sceneState = 0;
                fn_80042D38(5);
                menuCursors[0x14] = 0;
                *(u16 *)lbl_2_bss_33FBCC = 0;
                *(s16 *)lbl_2_bss_9E08 = 0;
                cardCheck[0x52] = 0;
            }
        }
        break;
    case 1:
        if (diskReadRelated(skyPanoramaFileDescriptorChallengeMap, 6) != 0) {
            (*(u16 *)lbl_2_bss_33FBCC) = 2;
        }
        break;
    case 2:
        insertSceneTask(fn_2_52690, 0x2000);
        Static_Stats_Tables[0x472B] = g_d_GameSettings[0x6];
        (*(u16 *)lbl_2_bss_33FBCC) = (*(u16 *)lbl_2_bss_33FBCC) + 1;
        break;
    case 3:
        break;
    }
}
