#include "Unknown/File_0x800494cc.h"
#include "Unknown/File_0x8004a2bc.h"
#include "Unknown/File_0x80049d8c.h"
#include "Unknown/File_0x800625a4.h"
#include "Unknown/File_0x80062a50.h"
#include "Unknown/File_0x80021410.h"
#include "Unknown/File_0x800204cc.h"
#include "Unknown/orderchange.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"

typedef struct MenuLabel {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u16 label;
    /* 0xA */ u8 _A[6];
} MenuLabel;

/* Byte view of gameSettings, whose fields past 0x33 are not yet named. */
#define GS ((u8 *)&gameSettings)

extern GameSetUpStep gameSetUpStep;
extern u8 lbl_803C5EE0[0x18];
extern u32 lbl_803CBCF0;
extern u8 menuNumber[0x28];
extern u8 lbl_800EFBA4[];
extern MenuLabel lbl_800FEF70[];

void gameSettingsControllerInputs(u8 port) {
    s32 limit;
    s32 cursor;
    controllerInputStruct inputs;
    int i;
    s8 playerNumber;
    s8 *pn;
    int idx;
    u8 mode;
    u8 isMine = FALSE;

    if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 || gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
        return;
    }

    idx = port;
    pn = &Static_Stats_Tables.playerNumberByPort[idx];
    playerNumber = *pn;
    for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
        if (g_d_GameSettings.PlayerPorts[i] == playerNumber) {
            isMine = TRUE;
        }
    }
    *pn = playerNumber;
    if (!isMine) {
        return;
    }

    inputs.currentHeldInput = Static_Stats_Tables.controllerInputs[idx].currentHeldInput;
    inputs.newInput = Static_Stats_Tables.controllerInputs[idx].newInput;
    inputs.processedInput = Static_Stats_Tables.controllerInputs[idx].processedInput;
    if ((inputs.processedInput & INPUT_BUTTON_UP) || (inputs.processedInput & INPUT_BUTTON_DOWN)) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }

        GS[0x69] = GS[0x65];
        cursor = ((s8 *)&gameSettings)[0x65];
        mode = GS[0x36];
        if (mode == 0) {
            limit = 5;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            limit = 4;
        } else {
            limit = 2;
        }

        if (inputs.processedInput & INPUT_BUTTON_UP) {
            cursor--;
            if (cursor < 0) {
                if (mode == 0) {
                    cursor = 4;
                } else {
                    cursor = 3;
                }
            }
            updateCharacterSelectProcessCode(0, 0x30);
            sndFXRelated(0x8);
        } else if (inputs.processedInput & INPUT_BUTTON_DOWN) {
            cursor++;
            if (cursor == limit) {
                cursor = 0;
            }
            updateCharacterSelectProcessCode(0, 0x30);
            sndFXRelated(0x4);
        }
        GS[0x65] = cursor;
    } else if (inputs.processedInput & INPUT_BUTTON_LEFT) {
        gameSettingsLeftRightPressed(0, 0);
    } else if (inputs.processedInput & INPUT_BUTTON_RIGHT) {
        gameSettingsLeftRightPressed(1, 0);
    } else if (inputs.newInput & INPUT_TRIGGER_R) {
        if (g_d_GameSettings._06 == 2) {
            return;
        }

        GS[0x36] = 1;
        gameSettings.step = 3;
        GS[0x69] = GS[0x65];
        GS[0x65] = 0;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            menuNumber[0] = 0x15;
            menuNumber[9] = menuNumber[8];
            menuNumber[8] = lbl_800FEF70[0x15].label;
        } else {
            menuNumber[0] = 0x7;
            menuNumber[9] = menuNumber[8];
            menuNumber[8] = lbl_800FEF70[0x7].label;
        }

        updateCharacterSelectProcessCode(0, 0x2B);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (inputs.newInput & INPUT_BUTTON_A) {
        if ((s8)GS[0x65] != 0) {
            return;
        }

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            updateCharacterSelectProcessCode(0, 0x31);
            GS[0x35] = 0;
        } else {
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            lbl_803C5EE0[0x15] = 1;
            fn_80062A74();
            maybeLoadsGameSoundFiles();
            GS[0x35] = 1;
        }
        changeScene(0xF, 6);
        gameSettings.step = 5;
        GS[0x34] = 1;
        sndFXRelated(0x100);
    } else if (inputs.newInput & INPUT_BUTTON_B) {
        if ((s8)GS[0x65] != 0) {
            GS[0x69] = GS[0x65];
            GS[0x65] = 0;
            updateCharacterSelectProcessCode(0, 0x30);
        } else {
            lbl_803CBCF0 = 0;
            updateCharacterSelectProcessCode(0, 0x2A);
            gameSettings.step = 5;
            GS[0x34] = 0;
            GS[0x35] = 1;
        }
        sndFXRelated(0x200);
    }
}
