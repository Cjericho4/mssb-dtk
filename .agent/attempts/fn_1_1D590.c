#include "challenge/gap_1D590.h"
#include "Unknown/gap_8002244C.h"

extern u8 lbl_803CBBC0;

// .text:0x0001D590 size:0x104
void fn_1_1D590(TextureHeader* source, TextureHeader* destination, const u8* tiles, s32 tileWidth, s32 tileHeight) {
    s32 row;
    s32 column;
    s32 rows;
    s32 columns;

    memset((u8*)destination->dataOffset, 0, destination->width * destination->height);
    rows = destination->height / tileHeight;
    columns = destination->width / tileWidth;
    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            if (column & lbl_803CBBC0) {
                s32 tile = tiles[column + row * columns];
                fn_80023F0C(source, destination, tileWidth * (tile % columns), tileHeight * (tile / columns),
                            tileWidth, tileHeight, column * tileWidth, row * tileHeight);
            }
        }
    }
    DCStoreRange((void*)destination->dataOffset, destination->width * destination->height);
}
