#include "team_management/star_menu.h"
#include "ui/File_0x80034e20.h"
#include "ui/File_0x800363d8.h"
#include "team_management/check_stars_menu.h"
#include "system/scene_task_list.h"
#include "text/text.h"
#include "game/UnknownHomes_Game.h"

extern UIRecordDescriptor lbl_80108048[];

void starMenu(void) {
    MenuScene* scene = (MenuScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, lbl_80108048);
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        ((UIRecord*)graphicsRelatedArray[scene->firstHandle + 12 + i].object)->frame = i << 16;
        load_Icon(scene, i + 21, 1, 0x83, inMemRoster[0][i].stats.CharID);
    }
    currentDrawingItem->func = challengeCheckStarsMenuLoading;
}
