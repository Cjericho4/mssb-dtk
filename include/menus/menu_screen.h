#ifndef __MENUS_MENU_SCREEN_H_
#define __MENUS_MENU_SCREEN_H_

// Menu screen IDs: the index into pCurrentScreenControlFunction (yd_step.c).
// changeScreenVariables and changeMenuScreen take one, and menuControlVariables
// keeps it in currentScreen and previousScreen. Each name is the screen
// function at that index.
typedef enum _MENU_SCREEN {
    /*  0 */ MENU_SCREEN_NONE,                  // emptyStep
    /*  1 */ MENU_SCREEN_TITLE,                 // titleScreen
    /*  2 */ MENU_SCREEN_REMOVED_2,             // removedStep: panics "Removed step was called."
    /*  3 */ MENU_SCREEN_REMOVED_3,             // removedStep
    /*  4 */ MENU_SCREEN_EXIT,                  // endStep: ends the menu task
    /*  5 */ MENU_SCREEN_MAIN_MENU,             // mainMenuScreen
    /*  6 */ MENU_SCREEN_OPTIONS,               // optionsScreen
    /*  7 */ MENU_SCREEN_DICTIONARY,            // dictionaryScreen
    /*  8 */ MENU_SCREEN_RECORDS,               // recordsScreen
    /*  9 */ MENU_SCREEN_CAPTAIN_SELECT,        // captainSelectScreen_manager
    /* 10 */ MENU_SCREEN_CHARACTER_SELECT,      // teamSelectScreenMain
    /* 11 */ MENU_SCREEN_TEAM_MANAGEMENT,       // createTeamManagementScreen_preGame
    /* 12 */ MENU_SCREEN_STADIUM_SELECT,        // selectStadiumScreen
    /* 13 */ MENU_SCREEN_GAME_SETTINGS,         // gameSettingsScreen
    /* 14 */ MENU_SCREEN_CHALLENGE_FILE_SELECT, // challengeFileSelect
    /* 15 */ MENU_SCREEN_CHALLENGE_MAP,         // challengeMap
    /* 16 */ MENU_SCREEN_CHALLENGE,             // challengeModeScreen
    /* 17 */ MENU_SCREEN_PROGRESSIVE_SCAN,      // memoryCardCheckScreen: asks whether to use progressive scan
} MENU_SCREEN;

#endif // !__MENUS_MENU_SCREEN_H_
