#ifndef __UNKNOWN_gap_8000F8F4_H_
#define __UNKNOWN_gap_8000F8F4_H_

#include "mssbTypes.h"
typedef struct Gap8000F8F4Entry {
    u32 unk0;
    u32 data;
    s32 unk8;
    u8 _padC[0x4];
    s16 unk10, unk12;
    u8 _pad14[0x4];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    s16 state; /* 0x28 */
    /* 0x2A */ u8 unk2A;
    u8 condition; /* 0x2B */
    u8 _pad2C[5];
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    u8 _pad33;
    u8 flags34, flags35;
    u8 _pad36[2];
} Gap8000F8F4Entry;
typedef struct Gap8000F8F4Table { u32 unk0; u32 values[256]; } Gap8000F8F4Table;
typedef struct Gap8000F8F4Object {
    /* 0x00 */ u32 unk0;
    u8 _pad4[8];
    /* 0x0C */ u8 unkC[0x48];
    /* 0x54 */ u32 flags;
    u8 _pad58[0x67 - 0x58];
    /* 0x67 */ u8 unk67;
} Gap8000F8F4Object;
typedef struct Gap8000F8F4Slot { union { u32 value; Gap8000F8F4Object* object; }; /* 0x4 */ u16 entry; /* 0x6 */ u16 unk6; } Gap8000F8F4Slot;
typedef struct Gap8000F8F4Range { u8 _pad0[0x14]; u16 first, count; } Gap8000F8F4Range;
extern Gap8000F8F4Slot lbl_80371C30[];
typedef struct Gap8000F8F4Archive {
    /* 0x0 */ u32 offsets[4]; /* from the start of the file */
} Gap8000F8F4Archive;
typedef struct Gap8000F8F4TexEntry {
    u8 _pad0[0x1C];
    /* 0x1C */ u16 link; /* index of another entry */
    u8 _pad1E[0x2];
} Gap8000F8F4TexEntry;
STATIC_ASSERT(sizeof(Gap8000F8F4TexEntry) == 0x20);
typedef struct Gap8000F8F4Textures {
    u8 _pad0[0x4];
    /* 0x4 */ Gap8000F8F4TexEntry entries[1];
} Gap8000F8F4Textures;
void convertTextureHeader(void* textures);
typedef struct Gap8000F8F4State {
    union {
        Gap8000F8F4Entry entries[34];
        struct { u8 _pad0[0x690]; Gap8000F8F4Slot slots[30]; };
    };
    /* 0x780 */ struct Gap8000F8F4Archive* archive;      /* file with four texture sets */
    /* 0x784 */ struct Gap8000F8F4Textures* textures[5]; /* the archive's four sets, then one more */
    Gap8000F8F4Table* tables[8];
    /* 0x7B8 */ struct Gap8000F8F4TexEntry* setEntries[4];  /* per archive set: the entry its first entry links to */
    /* 0x7C8 */ struct Gap8000F8F4TexEntry* lastEntries[9]; /* for textures[4]: the entries its first nine link to */
    /* 0x7EC */ u32 unk7EC; /* text file words 1, 2, 5 and 6 (fn_80010FA0) */
    /* 0x7F0 */ u32 unk7F0;
    /* 0x7F4 */ u32 unk7F4;
    /* 0x7F8 */ u32 unk7F8;
    /* 0x7FC */ u8 unk7FC;
    /* 0x7FD */ u8 unk7FD;
    u8 flag7FE;
} Gap8000F8F4State;
extern Gap8000F8F4State lbl_80366B18;

extern s32 lbl_803CBC18;

void fn_8000F8F4(Gap8000F8F4Range* range);
s32 fn_8000F988(Gap8000F8F4Range* range, s32 id, s32 unk6, s32 a, s32 b, s32 flag8);

void fn_8000FA9C(void);
void fn_8000FD54(s32 index, s16 a, s16 b, s16 c, s16 d);
void fn_8000FD78(s32 index, s16 a, s16 b, s16 c, s16 d);
void fn_8000FD9C(s32 index, s32 flag, s32 state);
void fn_8000FE08(s32 index, s32 table, s32 value);
void fn_8000FE54(void);
void fn_8000FEE8(s32 index);
s32 fn_8000FF04(s32 table, s32 index, s32 x, s32 y, s32 condition, s32 parameter, s32 flags);
typedef struct Gap8000F8F4Mtx Gap8000F8F4Mtx;
typedef struct MenuGlyphPoint { f32 x, y, z; } MenuGlyphPoint;
typedef struct MenuGlyphCorner { MenuGlyphPoint pos; f32 pad; } MenuGlyphCorner;
typedef struct MenuGlyphVertex { MenuGlyphPoint pos; u32 color; u16 s, t; } MenuGlyphVertex;
void fn_800B2160(u8 value);
void PSMTXTrans(Gap8000F8F4Mtx* matrix, f32 x, f32 y, f32 z);
void PSMTXScale(Gap8000F8F4Mtx* matrix, f32 x, f32 y, f32 z);
void PSMTXMultVec(Gap8000F8F4Mtx* matrix, MenuGlyphPoint* in, MenuGlyphPoint* out);
void fn_800B1314(MenuGlyphVertex* vertices, Gap8000F8F4TexEntry* texture, u32 height, u32 width);
void DrawSprite_TexObj(MenuGlyphVertex* vertices, Gap8000F8F4TexEntry* texture);
extern f32 lbl_803CBBE0, lbl_803CBBDC;
void fn_800100A4(s32 x, s32 y, u16 s, u16 t, u16 width, u32 color, s32 font, Gap8000F8F4Mtx* parent);
void DrawText(s32 index);
void DrawTextOnCondition(s32 condition);
extern u16 lbl_80366218[]; /* copy of the text file's first u16 list, without its 0x4001 end mark */
void fn_80010FA0(void);
void fn_80011000(void);
void fn_80011140(void);
typedef struct MenuPointerArchive {
    u16 count;
    u16 unk_0x2;
    u8* entries[1]; /* Variable-length table with count entries. */
} MenuPointerArchive;
void fn_800111B4(MenuPointerArchive* archive);
void fn_80011468(void);
s32 fn_80011570(void);
struct Gap8000F8F4Mtx {
    f32 m[3][4];
};
extern Gap8000F8F4Mtx lbl_800E6630;
void PSMTXConcat(Gap8000F8F4Mtx* a, Gap8000F8F4Mtx* b, Gap8000F8F4Mtx* out);
void fn_80011640(Gap8000F8F4Mtx* src, Gap8000F8F4Mtx* dst);
void PSMTXCopy(Gap8000F8F4Mtx* src, Gap8000F8F4Mtx* dst);
void fn_800117CC(Gap8000F8F4Mtx* position, Gap8000F8F4Mtx* view, Gap8000F8F4Mtx* out);
extern Gap8000F8F4Mtx lbl_800E6600;
u32 PSMTXInverse(Gap8000F8F4Mtx* src, Gap8000F8F4Mtx* inv);
Gap8000F8F4Mtx* fn_800118AC(Gap8000F8F4Mtx* src, Gap8000F8F4Mtx* dst);

/* Local views of AnimLevel1, HugeAnimEntry68, AnimationStruct and hugeAnimStruct
   (UnknownHeaders.h); that header cannot be included here because this unit declares its own
   matrix types for the PSMTX functions. */
typedef struct Gap8000F8F4Bone {
    u8 _pad0[0x14];
    /* 0x14 */ u32 attachment; /* display object carried by the bone, 0 = none */
    u8 _pad18[0xEC - 0x18];
    /* 0xEC */ Gap8000F8F4Mtx* matrix;
} Gap8000F8F4Bone;
typedef struct Gap8000F8F4Model {
    u8 _pad0[6];
    /* 0x06 */ u16 totalBones;
    u8 _pad8[0x10];
    /* 0x18 */ Gap8000F8F4Bone** boneArray;
    u8 _pad1C[0x99 - 0x1C];
    /* 0x99 */ u8 unk99;
} Gap8000F8F4Model;
void fn_800116DC(Gap8000F8F4Model** model, Gap8000F8F4Mtx* view, u16 boneIndex);
typedef struct Gap8000F8F4Block {
    u8 _pad0[0x34];
    /* 0x34 */ Gap8000F8F4Model* model;
    u8 _pad38[0x90 - 0x38];
} Gap8000F8F4Block;
typedef struct Gap8000F8F4ActorSlot {
    u8 _pad0[0x5C];
    /* 0x5C */ void* callback; /* AnimationStruct.funcPtr_0x5c */
    u8 _pad60[2];
    /* 0x62 */ s16 animID;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 unk66;
    u8 _pad68[4];
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ s16 unk6E;
    u8 _pad70[0x162 - 0x70];
    /* 0x162 */ u16 boneIndices[120]; /* bone id -> actor bone index, 0xFFFF = none */
    /* 0x252 */ s8 charID;
    u8 _pad253[2];
    /* 0x255 */ s8 blockIndex;
    u8 _pad256[0x25D - 0x256];
    /* 0x25D */ u8 unk25D;
    /* 0x25E */ u8 unk25E;
    /* 0x25F */ u8 unk25F;
    /* 0x260 */ u8 unk260;
    /* 0x261 */ u8 unk261;
    /* 0x262 */ u8 unk262;
    /* 0x263 */ u8 unk263;
    /* 0x264 */ u8 unk264;
    /* 0x265 */ u8 unk265;
    /* 0x266 */ u8 unk266;
    /* 0x267 */ u8 unk267;
    u8 _pad268;
    /* 0x269 */ u8 unk269;
    /* 0x26A */ u8 unk26A;
    /* 0x26B */ u8 unk26B;
    u8 _pad26C;
    /* 0x26D */ u8 unk26D;
    /* 0x26E */ u8 unk26E;
    u8 _pad26F[0x27C - 0x26F];
} Gap8000F8F4ActorSlot;
STATIC_ASSERT(sizeof(Gap8000F8F4ActorSlot) == 0x27C);
typedef struct Gap8000F8F4HugeAnim {
    u8 _pad0[0x60];
    /* 0x60 */ Gap8000F8F4Block* blocks;
    /* 0x64 */ Gap8000F8F4Block* blocks64; /* a second actor block; entries 21..24 hold the held-item models */
    u8 _pad68[0xC04 - 0x68];
    /* 0xC04 */ Gap8000F8F4ActorSlot actors[13]; /* in game mode 6 a player uses entry n or n + 4 */
    /* 0x2C50 */ Gap8000F8F4ActorSlot* slots[13];
} Gap8000F8F4HugeAnim;
extern Gap8000F8F4HugeAnim g_hugeAnimStruct;
Gap8000F8F4Model** fn_800111D8(Gap8000F8F4ActorSlot* slot);
/* Local view of the game settings (gap_8001196C.h: Gap8001196CGameSettings). */
typedef struct Gap8000F8F4GameSettings {
    u8 _pad0[7];
    /* 0x07 */ u8 mode;
    u8 _pad8[0x50];
} Gap8000F8F4GameSettings; /* 0x58 */
extern Gap8000F8F4GameSettings g_d_GameSettings;
/* Owned by gap_8001B200.h. */
void fn_8001BA44(s32 slot, s32 animation, s32 flags260, s32 flags263, s32 frames, s32 flags266, s32 flags26A);
Gap8000F8F4ActorSlot* fn_800111FC(Gap8000F8F4ActorSlot* slot, s32 second);
void fn_80011578(void);
void fn_800115C8(s8 id);
void fn_80011604(s8 id, void* callback);
s32 fn_800B2BA8(Gap8000F8F4Model* model, u16 boneIndex, Gap8000F8F4Model* other, u16 otherIndex);
void fn_80011358(s32 slotKind, s32 item);
/* Per-character slot updates called by fn_80011468 with the slot in r3 and its model pointer in r4; their owning headers
   (gap_80048BEC.h, gap_800506E8.h) still declare them as (void) stubs. */
void fn_8004B6EC(Gap8000F8F4ActorSlot* slot, Gap8000F8F4Model** model);
void fn_8004B7F4(Gap8000F8F4ActorSlot* slot, Gap8000F8F4Model** model);
void fn_8004BAEC(Gap8000F8F4ActorSlot* slot, Gap8000F8F4Model** model);
void fn_8005240C(Gap8000F8F4ActorSlot* slot, Gap8000F8F4Model** model);
#endif // !__UNKNOWN_gap_8000F8F4_H_
