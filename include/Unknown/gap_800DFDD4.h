#ifndef __UNKNOWN_gap_800DFDD4_H_
#define __UNKNOWN_gap_800DFDD4_H_

#include "mssbTypes.h"
typedef struct Gap800DFDD4Header {
    u32 unk0;
    u16 width;
    u16 height;
    u8 format;
    u8 flags;
} Gap800DFDD4Header;

void fn_800DFDD4(void);
void fn_800E0488(void);
void fn_800E07E8(void);
void fn_800E0904(void);
typedef struct MovieHuffmanTree {
    u32 _pad0;
    u32 root;
    s16 zero[512];
    s16 one[512];
} MovieHuffmanTree;
typedef struct MovieBitReader {
    const u8* next;
    u8 _pad4[8];
    u8 bits;
    u8 mask;
    u8 _padE[2];
    const MovieHuffmanTree* tree;
} MovieBitReader;
s16 fn_800E0CC8(MovieBitReader* reader);
void fn_800E0D60(void);
void fn_800E10B4(void);
void fn_800E11C8(void);
void fn_800E156C(void);
void fn_800E1708(void);
void fn_800E1BB4(void);
void fn_800E20A0(void);
void fn_800E2310(void);
void fn_800E2580(void);
void fn_800E2898(void);
void fn_800E29DC(void);
void fn_800E2AB0(void);
void fn_800E2B8C(void);
void fn_800E2C18(void);
void fn_800E32E8(void);
void fn_800E33AC(void);
void fn_800E3860(void);
void fn_800E3E3C(void);
void fn_800E40E4(void);
void fn_800E423C(void);
void fn_800E46D4(void);
void fn_800E4AC8(void);
void fn_800E4AE8(Gap800DFDD4Header* header, u8* bytes);
u32 fn_800E4B1C(Gap800DFDD4Header* header);
void fn_800E4B90(Gap800DFDD4Header* header);
void fn_800E4FF4(void);
void fn_800E591C(void);
void fn_800E5940(void);

#endif // !__UNKNOWN_gap_800DFDD4_H_
