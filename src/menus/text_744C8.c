#define SQRT2_LINKAGE static
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "menus/text_744C8.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x800363d8.h"
#include "Unknown/File_0x800625a4.h"
#include "Unknown/File_0x80062674.h"
#include "Unknown/orderchange.h"
#include "Unknown/File_0x800204cc.h"
#include "text/text.h"
#include "menus/text_00110.h"
#include "game/character_stats.h"
#include "Unknown/mb_subfunc.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "Unknown/File_0x80034cec.h"
#include "menus/css_work.h"
#include "menus/text_71EC4.h"
#include "Unknown/game_set_up_step.h"

extern GameSetUpStep gameSetUpStep;
extern int menuCursors[0x16];
extern int mainMenuCursorShown;
extern u8 lbl_8037169C[];
extern u8 superstarUnlocked[];
extern CssWork cssWork;
extern Text00110Ctl *menuControlVariables;
extern E(u8, CHAR_ID) challengeCaptainCharIDArray[][6];
extern u8 lbl_2_data_2B3A4[];
extern s32 lbl_2_bss_A844[0x37C / sizeof(s32)];
extern UIRecordDescriptor lbl_2_data_2D33C[];
void load_Icon(void *scene, int handle, u32 part, u32 element, int frame);
s32 fn_80036214(MenuScene *scene, s32 arg1, s32 arg2, s32 size);
s32 fn_2_8794(s32 arg0, s32 arg1);

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)

#define STAT_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * 4].object)

#define STAR_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * 5].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline BOOL cursorLockStateIs(u8 state) {
    return (gameSetUpStep.stepFlags[1][0] == state) ? TRUE : FALSE;
}

// .text:0x00076650 size:0x224 mapped:0x806B56E4
void fn_2_76650(MenuScene *scene, u8 channel, u32 mask) {
    s32 icons[2];
    s32 iconCount;
    s32 i;

    // The retail code fills two bytes of the pair of s32 icon indices.
    memset(icons, -1, 2);
    for (i = 0, iconCount = 0; i < 14; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0:
                i++;
                break;
            case 1:
                icons[iconCount++] = 1;
                break;
            case 2:
                icons[iconCount++] = 2;
                break;
            case 3:
                icons[iconCount++] = 3;
                break;
            case 4:
                icons[iconCount++] = 4;
                break;
            case 5:
                icons[iconCount++] = 5;
                break;
            case 6:
                icons[iconCount++] = 6;
                break;
            case 7:
                icons[iconCount++] = 7;
                break;
            case 8:
                icons[iconCount++] = 8;
                break;
            case 9:
                icons[iconCount++] = 9;
                break;
            case 10:
                icons[iconCount++] = 10;
                break;
            case 11:
                icons[iconCount++] = 11;
                break;
            case 12:
                icons[iconCount++] = 12;
                break;
            default:
                icons[iconCount++] = 13;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        icons[i]--;
    }
    for (i = 0; i < 2; i++) {
        if (icons[i] < 0) {
            icons[i] = 12;
        }
    }
    CHANNEL_RECORD(scene, channel, 0xCE)->frame = icons[0] << 16;
    CHANNEL_RECORD(scene, channel, 0xD0)->frame = icons[1] << 16;
}

// .text:0x0007664C size:0x4 mapped:0x806B56E0
void fn_2_7664C(void) {
    return;
}

// .text:0x0007630C size:0x340 mapped:0x806B53A0
void fn_2_7630C(MenuScene *scene, u8 channel) {
    u8 slot;
    E(s32, CHAR_ID) current;
    E(s32, CHAR_ID) previous;
    u8 currentStar;
    u8 previousStar;

    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        slot = gameSetUpStep.portCaptainSlot[0];
    } else {
        slot = gameSetUpStep.portCaptainSlot[channel];
    }
    current = mapCaptainCursorPositionToCharID[menuCursors[slot + 4]];
    previous = mapCaptainCursorPositionToCharID[cursorPositions.cursor[slot]];
    currentStar = Static_Stats_Tables.characterStats[current / PLAYERS_PER_TEAM][current % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previous / PLAYERS_PER_TEAM][previous % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, slot, 0x82)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    CHANNEL_RECORD(scene, slot, 0x85)->frame = 10 << 16;
    CHANNEL_RECORD(scene, slot, 0x87)->frame = 10 << 16;
    CHANNEL_RECORD(scene, slot, 0x85)->playMode = UI_PLAY_STOP;
    CHANNEL_RECORD(scene, slot, 0x87)->playMode = UI_PLAY_STOP;
    load_Icon(scene, slot + 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    load_Icon(scene, slot + 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
    CHANNEL_RECORD(scene, slot, 0x7E)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    CHANNEL_RECORD(scene, slot, 0x1A)->flags |= UI_FLAG_VISIBLE;
    CHANNEL_RECORD(scene, slot, 0x1A)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x80)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x89)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x8B)->frame = 10 << 16;
    CHANNEL_RECORD(scene, slot, 0x78)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x7C)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x80)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x89)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x8B)->playMode = UI_PLAY_BACKWARD;
    CHANNEL_RECORD(scene, slot, 0x78)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x7C)->playMode = UI_PLAY_FORWARD;
}

// .text:0x000760CC size:0x240 mapped:0x806B5160
void fn_2_760CC(MenuScene *scene) {
    E(s32, CHAR_ID) current = challengeCaptainCharIDArray[superstarUnlocked[0xF4]][menuCursors[4]];
    E(s32, CHAR_ID) previous = challengeCaptainCharIDArray[superstarUnlocked[0xF4]][cursorPositions.cursor[0]];
    u8 currentStar = Static_Stats_Tables.characterStats[current / PLAYERS_PER_TEAM][current % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    u8 previousStar = Static_Stats_Tables.characterStats[previous / PLAYERS_PER_TEAM][previous % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;

    SCENE_RECORD(scene, 0x82)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    load_Icon(scene, 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    load_Icon(scene, 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
    SCENE_RECORD(scene, 0x7E)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    SCENE_RECORD(scene, 0x80)->frame = 0;
    SCENE_RECORD(scene, 0x89)->frame = 0;
    SCENE_RECORD(scene, 0x8B)->frame = 10 << 16;
    SCENE_RECORD(scene, 0x78)->frame = 0;
    SCENE_RECORD(scene, 0x7C)->frame = 0;
    SCENE_RECORD(scene, 0x80)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x89)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x8B)->playMode = UI_PLAY_BACKWARD;
    SCENE_RECORD(scene, 0x78)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x7C)->playMode = UI_PLAY_FORWARD;
}

// .text:0x0007609C size:0x30 mapped:0x806B5130
void fn_2_7609C(s32 unused, u8 value, u8 state) {
    if (state == 0) {
        fn_2_8794(value, 0);
    }
}

// .text:0x00076098 size:0x4 mapped:0x806B512C
void fn_2_76098(void) {
    return;
}

// .text:0x00075BE4 size:0x4B4 mapped:0x806B4C78
void teamSelectionSetChemStars(MenuScene *scene, s32 channel) {
    s32 level;
    s32 i;
    s32 sum = 0;
    s32 average = 0;
    s32 count = 0;

    level = 0;
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (cursorPositions.roster.chemWCaptain[channel][i] != 0 && cursorPositions.roster.rosterCharID[channel][i] != Static_Stats_Tables.captainSelectedID[channel]) {
            sum += cursorPositions.roster.chemWCaptain[channel][i];
            count++;
        }
    }
    if (count != 0) {
        average = sum / count;
    }
    if (average >= 70) {
        level = 5;
    } else if (average <= 69 && average >= 55) {
        level = 4;
    } else if (average <= 54 && average >= 35) {
        level = 3;
    } else if (average <= 34 && average >= 15) {
        level = 2;
    } else if (average <= 14 && average > 0) {
        level = 1;
    }
    Static_Stats_Tables.startingChemStars[channel] = level;
    for (i = 0; i < 5; i++) {
        if (STAR_RECORD(scene, 0x6E, i, channel)->frame >> 16 == 30) {
            STAR_RECORD(scene, 0x6E, i, channel)->playMode = UI_PLAY_FORWARD;
        }
    }
    for (i = 0; i < level; i++) {
        STAR_RECORD(scene, 0x6E, i, channel)->frame = 0;
        STAR_RECORD(scene, 0x6E, i, channel)->playMode = UI_PLAY_FORWARD;
    }
}

// .text:0x00075B58 size:0x8C mapped:0x806B4BEC
E(u8, BOOL) fn_2_75B58(MenuScene *scene, s32 channel) {
    s32 i;
    u8 count = Static_Stats_Tables.startingChemStars[channel];
    s32 hits = 0;
    s32 total = 0;

    for (i = 0; i < count; i++) {
        total++;
        hits += maybeCheckAndResetGrapicsElement(scene, 0x6E + i + channel * 5, 0x1E) != 0;
    }
    return hits == total;
}

// .text:0x00074F40 size:0xC18 mapped:0x806B3FD4
void gfx_cssCharStatBars_and_sthgElse(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) character;
    s32 pitching;
    s32 batting;
    s32 running;
    s32 fielding;
    s8 variant;
    s32 i;

    if (menuControlVariables->currentScreen == 9 || gameSetUpStep.currentCharacterSelectProcess[channel] == CHAR_SELECT_PROCESS_CSS_EXIT) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            character = mapCaptainCursorPositionToCharID[menuCursors[channel + 4]];
        } else {
            character = challengeCaptainCharIDArray[superstarUnlocked[0xF4]][menuCursors[4]];
        }
        pitching = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.PitchingStatBar;
        batting = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.BattingStatBar;
        running = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.RunningStatBar;
        fielding = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.FieldingStatBar;
        fn_2_74E14(scene, channel, pitching, 1);
        fn_2_74E14(scene, channel, running, 3);
        fn_2_74E14(scene, channel, batting, 0);
        fn_2_74E14(scene, channel, fielding, 2);
        CHANNEL_RECORD(scene, channel, 0xAE)->flags &= ~UI_FLAG_VISIBLE;
        return;
    }
    if (cssWork.onCharacterGrid[channel]) {
        character = menuCursors[channel + 8];
        CHANNEL_RECORD(scene, channel, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
    } else if (cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_RANDOM) {
        s8 position = cssWork.lineupCursor[channel];

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == position) {
                character = cursorPositions.roster.rosterCharID[channel][i];
            }
        }
    } else {
        character = CHAR_ID_NONE;
    }
    if (character != CHAR_ID_NONE && addRemoveCharVariantRelated(0, character, 2) && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        CHANNEL_RECORD(scene, channel, 0xB2)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB2)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xB2)->playMode = UI_PLAY_FORWARD;
        variant = fn_2_74DB8(character);
        CHANNEL_RECORD(scene, channel, 0xAE)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xAE)->frame = variant << 16;
    } else {
        CHANNEL_RECORD(scene, channel, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
        if (cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0xAE)->flags |= UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0xAE)->frame = 0;
        }
    }
    CHANNEL_RECORD(scene, channel, 0xAC)->flags |= UI_FLAG_VISIBLE;
    if (character >= 0 && character < NUM_CHOOSABLE_CHARACTERS) {
        batting = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.BattingStatBar;
        running = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.RunningStatBar;
        pitching = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.PitchingStatBar;
        fielding = Static_Stats_Tables.characterStats[character / PLAYERS_PER_TEAM][character % PLAYERS_PER_TEAM].stats.FieldingStatBar;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB0)->frame = character << 16;
        CHANNEL_RECORD(scene, channel, 0xAC)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xAC)->playMode = UI_PLAY_FORWARD;
    } else {
        batting = running = pitching = fielding = 0;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (character >= 0 && character < NUM_CHOOSABLE_CHARACTERS) {
        fn_2_74E14(scene, channel, pitching, 1);
        fn_2_74E14(scene, channel, running, 3);
        fn_2_74E14(scene, channel, batting, 0);
        fn_2_74E14(scene, channel, fielding, 2);
    } else {
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
    }
}

// .text:0x00074E14 size:0x12C mapped:0x806B3EA8
void fn_2_74E14(MenuScene *scene, s32 channel, s32 rating, u8 bar) {
    s32 rgba;

    CHANNEL_RECORD(scene, channel, 0x97)->flags |= UI_FLAG_VISIBLE;
    CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
    CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
    STAT_RECORD(scene, 0x9B, bar, channel)->frame = (rating - 1) << 16;
    rgba = fn_80036214(scene, 0xAB, 0, (rating + 1) / 2 - 1);
    STAT_RECORD(scene, 0xA3, bar, channel)->frame = (rating - 1) << 16;
    STAT_RECORD(scene, 0xA3, bar, channel)->rgba = rgba;
}

// .text:0x00074DB8 size:0x5C mapped:0x806B3E4C
s32 fn_2_74DB8(E(s32, CHAR_ID) character) {
    switch (character) {
    case CHAR_ID_TOAD_RED:
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PIANTA_RED:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_KOOPA_RED:
    case CHAR_ID_DRYBONES_RED:
    case CHAR_ID_BRO_FIRE:
        return 1;
    case CHAR_ID_PIANTA_BLUE:
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_TOAD_BLUE:
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_DRYBONES_BLUE:
    case CHAR_ID_BRO_BOOMERANG:
        return 2;
    case CHAR_ID_PIANTA_YELLOW:
    case CHAR_ID_TOAD_YELLOW:
    case CHAR_ID_MAGIKOOPA_YELLOW:
    case CHAR_ID_SHYGUY_YELLOW:
        return 3;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_NOKI_GREEN:
    case CHAR_ID_BRO_HAMMER:
    case CHAR_ID_TOAD_GREEN:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_PARATROOPA_GREEN:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_DRYBONES_GREEN:
        return 4;
    case CHAR_ID_TOAD_PURPLE:
        return 5;
    case CHAR_ID_SHYGUY_BLACK:
        return 6;
    default:
        return 0;
    }
}

// .text:0x00074D8C size:0x2C mapped:0x806B3E20
void fn_2_74D8C(void) {
    insertSceneTask(fn_2_74CD8, 0x1000);
}

// .text:0x00074CD8 size:0xB4 mapped:0x806B3D6C
void fn_2_74CD8(void) {
    DrawingSceneStruct *node;
    int i;

    addGraphicsElementToScene(node = currentDrawingItem, lbl_2_data_2D33C);
    for (i = 0; i < 7; i++) {
        load_Icon(node, i + 0x18, 1, 0x36, i);
    }
    load_Icon(node, 0x20, 1, 0x32, 0);
    mainMenuCursorShown = menuCursors[0];
    currentDrawingItem->func = fn_2_747FC;
}

// .text:0x000747FC size:0x4DC mapped:0x806B3890
void fn_2_747FC(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 cursor = menuCursors[0];
    s32 handle;

    if (Static_Stats_Tables.sceneAlive == 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
        Static_Stats_Tables.sceneAlive = 0xFF;
        return;
    }
    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case 0x54:
        fn_2_7463C(scene);
        fn_2_74564(scene);
        break;
    case 0x55:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[1][0] == SET_UP_STEP_PLAYING) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_DONE;
        }
        break;
    case 0x56:
        fn_2_73EFC((DrawingSceneStruct *)scene);
        fn_2_73CBC((DrawingSceneStruct *)scene);
        break;
    case 0x57:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            handle = cursor + 0x11;
            SCENE_RECORD(scene, handle)->frame = 14 << 16;
            SCENE_RECORD(scene, handle)->playMode = UI_PLAY_FORWARD;
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[1][0] == SET_UP_STEP_PLAYING) {
            if (Static_Stats_Tables.controllerInputs[0].currentHeldInput == 0 && Static_Stats_Tables._4744[0xD] != 0) {
                Static_Stats_Tables._4744[0xE] = 1;
                if (menuCursors[0] != menuCursors[1]) {
                    updateCharacterSelectProcessCode(0, 0x56);
                }
                Static_Stats_Tables._4744[0xD] = 0;
                mainMenuCursorShown = lbl_2_bss_A844[0];
            } else {
                handle = cursor + 0x11;
                if (isAnimationDone(scene, handle, 0x37) == TRUE) {
                    SCENE_RECORD(scene, handle)->frame = 14 << 16;
                    SCENE_RECORD(scene, handle)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        break;
    case 0x58:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            CHANNEL_RECORD(scene, cursor, 0x11)->frame = 55 << 16;
            CHANNEL_RECORD(scene, cursor, 0x11)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[1][0] == SET_UP_STEP_PLAYING) {
            if (isAnimationDone(scene, cursor + 0x11, 0x41) == TRUE) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    }
}

// .text:0x0007463C size:0x1C0 mapped:0x806B36D0
void fn_2_7463C(MenuScene *scene) {
    s32 i;
    s32 current;

    current = menuCursors[0];
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < 7; i++) {
            if (current == i) {
                CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, i, 3)->frame = 0;
                CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, i, 0x18)->frame = 0;
                CHANNEL_RECORD(scene, i, 0x18)->playMode = UI_PLAY_FORWARD;
            } else {
                CHANNEL_RECORD(scene, i, 0x18)->frame = 0;
                CHANNEL_RECORD(scene, i, 0x18)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        if (lbl_8037169C[0x10]) {
            changeScene(1, 6);
        }
        SCENE_RECORD(scene, 0x20)->frame = 0;
        SCENE_RECORD(scene, 0x20)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00074564 size:0xD8 mapped:0x806B35F8
void fn_2_74564(MenuScene *scene) {
    s32 i;
    s32 ready;
    s32 expected;
    s32 current;

    current = menuCursors[0];
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        ready = 0;
        expected = 0;
        for (i = 0; i < 7; i++) {
            if (current == i) {
                expected++;
                ready += isAnimationDone(scene, i + 3, 14);
            }
        }
        ready += isAnimationDone(scene, 0x20, 10);
        if (ready == expected + 1) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_DONE;
            updateCharacterSelectProcessCode(0, 0x57);
        }
    }
}

// .text:0x00074518 size:0x4C mapped:0x806B35AC
void fn_2_74518(void) {
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x000744C8 size:0x50 mapped:0x806B355C
void fn_2_744C8(void) {
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_DONE;
    }
}
