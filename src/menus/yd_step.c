#include "menus/yd_step.h"
#include "header_rep_data.h"
#include "Unknown/File_0x800b0a14.h"
#include "Dolphin/os.h"
#include "menus/title_screen.h"
#include "menus/main_menu.h"
#include "menus/options/options_screen.h"
#include "menus/dictionary.h"
#include "menus/records_screen.h"
#include "menus/captain_select/teamselect.h"
#include "menus/character_select/character_select.h"
#include "Unknown/File_0x80048764.h"
#include "menus/stadium_select/stadium_select.h"
#include "Unknown/File_0x8004a2bc.h"
#include "menus/challenge/challenge_file_select.h"
#include "menus/text_53408.h"
#include "menus/challenge/challenge_screen.h"
#include "menus/stadium_select/stadium_select_ui.h"
#include "menus/memory_card_check.h"

extern menuControlStruct *menuControlVariables;
extern DrawingSceneStruct *currentDrawingItem;
void (*pCurrentScreenControlFunction[])(void) = {
    fn_2_119C,
    titleScreen,
    removedStep,
    removedStep,
    fn_2_1164,
    mainMenuScreen,
    optionsScreen,
    fn_2_54BB0,
    recordsScreen,
    captainSelectScreen_manager,
    teamSelectScreenMain,
    createTeamManagementScreen_preGame,
    selectStadiumScreen,
    gameSettingsScreen,
    challengeFileSelect,
    challengeMap,
    fn_2_1B7B4,
    fn_2_854B0,
};
extern void *audioFileDescriptors[];
extern int fn_80021518(int arg0, void *arg1);

// NOTE: -inline deferred makes MWCC emit functions in REVERSE source order,
// so definitions below are written in reverse of their final .text addresses.

// .text:0x0000121C size:0x38 mapped:0x806402B0
void removedStep(void) {
    OSPanic("yd_step.c", 76, "Removed step was called.\n");
}

// .text:0x000011D8 size:0x44 mapped:0x8064026C
void currentScreenFunctionChooser(void) {
    pCurrentScreenControlFunction[menuControlVariables->currentScreen]();
}

// .text:0x000011A0 size:0x38 mapped:0x80640234
void changeScreenVariables(u16 screen) {
    menuControlVariables->previousScreen = menuControlVariables->currentScreen;
    menuControlVariables->previousState = menuControlVariables->currentState;
    menuControlVariables->currentScreen = screen;
    menuControlVariables->currentState = 0;
}

// .text:0x0000119C size:0x4 mapped:0x8064022C
void fn_2_119C(void) {
}

// .text:0x00001164 size:0x38 mapped:0x806401F8
void fn_2_1164(void) {
    currentDrawingItem->currentDrawingItem->state = 1;
    removeCurrentDrawingItem();
}

// .text:0x00001130 size:0x34 mapped:0x806401C4
void fn_2_1130(s16 state) {
    currentDrawingItem->currentDrawingItem->state = state;
    removeCurrentDrawingItem();
}

// .text:0x000010FC size:0x34 mapped:0x80640190
int fn_2_10FC(void) {
    fn_80021518(0x1F, audioFileDescriptors[3]);
    return 0;
}
