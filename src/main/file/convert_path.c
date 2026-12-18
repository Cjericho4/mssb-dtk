#include "main/file/convert_path.h"
#include "Dolphin/dvd.h"

s32 ConvertPathToEntryNum(char** path) {
    return DVDConvertPathToEntrynum(*path);
}
