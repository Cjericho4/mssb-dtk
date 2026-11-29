#ifndef MSSB_MINIGAME_RECORDS_H
#define MSSB_MINIGAME_RECORDS_H

#include "mssbTypes.h"

typedef struct Gap80069B08Lineup {
    /* 0x00 */ s16 values[6]; /* indexed by order[] entry - 1 */
    /* 0x0C */ u8 order[6];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 charID;
    u8 _pad15;
} Gap80069B08Lineup;

// Array of minigame mode data entries, indexed by MINI_GAME_ID.
// base is the entry for MINI_GAME_ID_NONE; modes[0..6] map to IDs 1-7.
typedef struct {
    s32 score;  /* 0x0 */
    s16 sub;    /* 0x4 */
    s16 detail;
} MinigameScoreEntry; /* size: 0x8 */

typedef struct {
    MinigameScoreEntry entries[5];
} MinigameModeData; /* size: 0x28 */

typedef struct {
    MinigameModeData base;      /* 0x000 */
    MinigameModeData modes[7];  /* 0x028 - 0x118 */
    Gap80069B08Lineup players[32]; /* 0x140 */
    u8 _rest[0x454 - 0x400];
} MinigameModeTable;            // size: 0x454

extern MinigameModeTable lbl_803616CC;
STATIC_ASSERT(sizeof(Gap80069B08Lineup) == 0x16);
STATIC_ASSERT(sizeof(MinigameScoreEntry) == 8);
STATIC_ASSERT(sizeof(MinigameModeTable) == 0x454);

#endif
