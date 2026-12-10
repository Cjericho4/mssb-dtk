#include "Unknown/File_0x80058050.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "text/text.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x800363d8.h"
#include "Unknown/File_0x80034cec.h"
#include "Unknown/orderchange.h"
#include "musyx/musyx.h"

#define MENU_RECORD(scene, slot) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (slot)].object)

/* Scout flag icon j of roster player i: five icons per player from handle 32. */
#define SCOUT_FLAG_RECORD(scene, i, j) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + 32 + (j) + (i) * 5].object)

#define SCOUT_SHOW_RECORD(slot)                                              \
    do {                                                                     \
        UIRecord* rec = MENU_RECORD(scene, slot);                            \
        rec->flags |= UI_FLAG_VISIBLE;                                       \
        rec->frame = (Static_Stats_Tables.teamName[1] % 4) << 16;           \
    } while (0)

void fn_80057CAC(void) {
    MenuScene* scene = (MenuScene*)currentDrawingItem;
    s32 i;
    s32 j;
    u8 played;
    s32 done;

    switch (g_TeamManagement.scoutFlagMenuState) {
    case SCOUT_FLAG_MENU_STATE_OPEN:
        if (!g_TeamManagement.scoutFlagMenuStepStarted) {
            MENU_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            MENU_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                MENU_RECORD(scene, 0x17 + i)->playMode = UI_PLAY_FORWARD;
            }
            g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
        }
        if (g_TeamManagement.scoutFlagMenuStepStarted) {
            done = 0;
            done += fn_80042D68(scene, 0, 10) != FALSE;
            if (done == 1) {
                g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
                g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_SHOW_FLAGS;
            }
        }
        break;
    case SCOUT_FLAG_MENU_STATE_SHOW_FLAGS:
        if (!g_TeamManagement.scoutFlagMenuStepStarted) {
            played = FALSE;
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                for (j = 0; j < g_TeamManagement.scoutFlagsAchieved[i]; j++) {
                    SCOUT_FLAG_RECORD(scene, i, j)->playMode = UI_PLAY_FORWARD;
                    played = TRUE;
                }
            }
            if (played) {
                sndFXStartEx(0x1B1, 0x7F, 0x3F, SND_STUDIO_DEFAULT);
            }
            g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
        }
        if (g_TeamManagement.scoutFlagMenuStepStarted) {
            g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
            g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_IDLE;
        }
        break;
    case SCOUT_FLAG_MENU_STATE_CLOSE:
        if (!g_TeamManagement.scoutFlagMenuStepStarted) {
            MENU_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
            g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
        }
        if (g_TeamManagement.scoutFlagMenuStepStarted) {
            done = 0;
            done += maybeCheckAndResetGrapicsElement(scene, 0, 0) != FALSE;
            if (done == 1) {
                g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
                g_TeamManagement.scoutFlagMenuRemoveRequested = TRUE;
                g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_IDLE;
            }
        }
        break;
    }

    if (g_TeamManagement.scoutFlagMenuRemoveRequested) {
        g_TeamManagement.scoutFlagMenuRemoveRequested = FALSE;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

void scoutFlagMenu(void) {
    MenuScene* scene;
    s16 charID;
    s32 i;
    s32 j;
    s32 opponentCharID;
    ScoutFlagTable* table;

    addGraphicsElementToScene(currentDrawingItem, lbl_80107688);
    scene = (MenuScene*)currentDrawingItem;

    for (i = 0; i < 9; i++) {
        charID = inMemRoster[1][i].stats.CharID;

        table = g_Challenge.characters[charID].scoutFlagPointer;
        g_TeamManagement.scoutFlagsRequired[i] = table->flagsRequired[g_Challenge.difficulty][g_Challenge.captain];
        g_TeamManagement.scoutFlagsAchieved[i] = g_Challenge.characters[charID].scoutFlagsAchieved;

        for (j = 0; j < 5; j++) {
            if (j < g_TeamManagement.scoutFlagsRequired[i]) {
                if (g_TeamManagement.scoutFlagsRequired[i] - g_TeamManagement.scoutFlagsAchieved[i] > j) {
                    SCOUT_FLAG_RECORD(scene, i, j)->frame = 0;
                }
            } else {
                SCOUT_FLAG_RECORD(scene, i, j)->flags &= ~UI_FLAG_VISIBLE;
            }
        }

        MENU_RECORD(scene, 5 + i)->frame = i << 16;
        load_Icon(scene, i + 0xE, 1, 0x83, charID);
    }

    MENU_RECORD(scene, 4)->frame = 0x50000;

    opponentCharID = g_Challenge.opponentCaptainCharID;
    if (opponentCharID == CHAR_ID_BOWSERJR) {
        if (g_d_GameSettings.home_AwaySetting == 1) {
            SCOUT_SHOW_RECORD(3);
        } else {
            SCOUT_SHOW_RECORD(2);
        }
    } else {
        if (g_d_GameSettings.home_AwaySetting == 0) {
            SCOUT_SHOW_RECORD(3);
        } else {
            SCOUT_SHOW_RECORD(2);
        }
    }

    currentDrawingItem->func = fn_80057CAC;
}
