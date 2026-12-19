#ifndef __MENUS_OPTIONS_OPTIONS_SCREEN_H_
#define __MENUS_OPTIONS_OPTIONS_SCREEN_H_

#include "mssbTypes.h"

/* Working copy of the options being edited (sound mode, music, rumble). */
typedef struct {
    /* 0x00 */ u16 screen;
    /* 0x02 */ s16 cursor;
    /* 0x04 */ s16 prevCursor;
    /* 0x06 */ s8 music;
    /* 0x07 */ s8 soundMode;
    /* 0x08 */ s8 rumble;
    /* 0x09 */ u8 prevSoundMode;
    /* 0x0A */ s8 _0A;
    /* 0x0B */ E(u8, BOOL) editing;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ E(u8, BOOL) musicWasOn;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ E(u8, BOOL) exitRequested;
} OptionsState; // size: 0x10
#include "main/model/File_0x800bdd74.h"

void fn_2_194BC(ActorObjectEntry *entry);
void fn_2_194E8(void);
void fn_2_19520(void);
BOOL fn_2_19554(void);
void fn_2_195D8(void);
void options_applySetting(void);
void fn_2_19778(void);
void options_handleInput(u8 port);
void optionsScreen(void);

#endif // !__MENUS_OPTIONS_OPTIONS_SCREEN_H_
