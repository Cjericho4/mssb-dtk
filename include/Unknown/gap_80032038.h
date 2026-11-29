#ifndef __UNKNOWN_gap_80032038_H_
#define __UNKNOWN_gap_80032038_H_

#include "mssbTypes.h"
typedef struct Gap80032038Vec { f32 x, y, z; } Gap80032038Vec;
/* One element of an object's chain (a particle / sprite record). */
typedef struct Gap80032038Chain {
    /* 0x00 */ struct Gap80032038Chain* next;
    /* 0x04 */ Gap80032038Vec pos;
    /* 0x10 */ f32 size;
    /* 0x14 */ f32 sizeStep;
    /* 0x18 */ s32 initialAlpha;
    /* 0x1C */ s32 lifetime;
    /* 0x20 */ s32 halfLife;
    u8 _pad24[0x14];
    /* 0x38 */ f32 width;
    /* 0x3C */ f32 height;
    /* 0x40 */ u32 color; /* RGBA */
    u8 _pad44[0x4];
    /* 0x48 */ s16 unk48; /* depth-sorted only while <= 0 */
    /* 0x4A */ s16 unk4A; /* depth-sorted only while non-zero */
    u8 _pad4C;
    /* 0x4D */ u8 texture; /* index in the object's texture archive */
    /* 0x4E */ u8 uvBase;  /* first of its four corners in lbl_800F7860 */
    u8 _pad4F[0x11];
} Gap80032038Chain;
STATIC_ASSERT(sizeof(Gap80032038Chain) == 0x60);
extern Gap80032038Chain* lbl_803CBC74;
typedef struct Gap80032038Obj {
    /* 0x00 */ struct Gap80032038Obj* prev;
    /* 0x04 */ struct Gap80032038Obj* next;
    /* 0x08 */ u32 active;
    /* 0x0C */ Gap80032038Chain* chain;
    /* 0x10 */ s32 resource;
    /* 0x14 */ u16 unk14 : 4;
    /* 0x14 */ u16 count : 12;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 flag : 1;
    /* 0x17 */ u8 id : 7;
} Gap80032038Obj;
/* Extra fields of an emitter running fn_800328E0. */
typedef struct Gap80032038Emitter {
    Gap80032038Obj obj;
    Gap80032038Vec position;
    Gap80032038Vec direction;
    f32 speed;
    s32 frames;
    f32 gravity;
    f32 drag;
    u32 color;
    f32 size;
} Gap80032038Emitter;
typedef struct Gap80032038ObjList {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ Gap80032038Obj* next;
} Gap80032038ObjList;
extern Gap80032038ObjList lbl_803CBC84;
extern Gap80032038Obj* lbl_803CBC80;
extern f32 lbl_8017ED68[];
typedef struct Gap80032038SortEntry {
    u32 unk0;
    f32 key;
} Gap80032038SortEntry;
extern f32 lbl_8017FF78[3][4];
extern f32 lbl_8017FFE0[3][4];
void PSMTXCopy(f32 src[3][4], f32 dst[3][4]);
extern Gap80032038Vec lbl_80180010[4];
void PSMTXMultVec(f32 m[3][4], Gap80032038Vec* src, Gap80032038Vec* dst);

/* Parameters shared by the two single-sprite effect emitters. */
typedef struct Gap80032038Spawn {
    s32 resource;
    s32 texture;
    s32 size;
    s32 sizeStep;
    s32 alpha;
    s32 lifetime;
    s32 remaining[8];
    u32 red, green, blue;
} Gap80032038Spawn;
STATIC_ASSERT(sizeof(Gap80032038Spawn) == 0x44);
extern Gap80032038Spawn lbl_800F787C;
void fn_8002E3DC(void);
void fn_8002E828(void);
void fn_8002A1CC(Gap80032038Vec* position, void* effect);
extern s32 lbl_803CBD0C;

s32 fn_80032038(Gap80032038SortEntry* a, Gap80032038SortEntry* b);
void fn_80032064(Gap80032038Vec* position, void* secondaryEffect);
void fn_80032284(Gap80032038Vec* position);
typedef struct Gap80032038AnimSlots {
    u8 _pad0[0x2C50];
    void* slots[13];
} Gap80032038AnimSlots;
extern Gap80032038AnimSlots g_hugeAnimStruct;
BOOL getAnimRelatedCoordinates(s32 slot, s32 bone, Gap80032038Vec* position);
void PSVECSubtract(const Gap80032038Vec* a, const Gap80032038Vec* b, Gap80032038Vec* out);
void PSVECAdd(const Gap80032038Vec* a, const Gap80032038Vec* b, Gap80032038Vec* out);
void PSVECScale(const Gap80032038Vec* v, f32 scale, Gap80032038Vec* out);
void fn_800324EC(u16 bone, s32 first, s32 second, void* secondaryEffect);
void fn_800328E0(void);
void fn_800330CC(s32 count, u32 color, Gap80032038Vec* position, Gap80032038Vec* direction, s32 frames, s32 resource, f32 speed, f32 size);
void fn_800332B8(void);
f32 fn_800335BC(s32 angle);
f32 fn_800335EC(s32 angle);
void fn_80033620(Gap80032038Obj* obj);
void fn_80033794(Gap80032038Chain* head);
Gap80032038Obj* fn_800337CC(Gap80032038Obj* obj, s32 count, BOOL exact);
void pitchingMachinePitching(u8 id);
BOOL fn_80033928(u8 id);
void fn_80033964(Gap80032038Obj* obj);
Gap80032038Obj* fn_800339F0(Gap80032038Obj* obj, u8 id);
Gap80032038Obj* fn_80033A24(void (*callback)(void), u8 priority, s32 unk14, s32 count, BOOL exact, u8 id);
/* One texture of a converted texture archive (convertTextureHeader; Gap8000F8F4TexEntry in
   gap_8000F8F4.h is the same record). */
typedef struct Gap80032038TexEntry {
    /* 0x00 */ void* image;
    /* 0x04 */ void* tlut; /* NULL for a direct-colour texture */
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u8 wrapS;
    /* 0x0D */ u8 wrapT;
    /* 0x0E */ u8 minFilter;
    /* 0x0F */ u8 magFilter;
    /* 0x10 */ f32 lodBias;
    u8 _pad14;
    /* 0x15 */ u8 minLod;
    /* 0x16 */ u8 maxLod;
    /* 0x17 */ u8 format;
    /* 0x18 */ u16 tlutEntries;
    /* 0x1A */ u8 tlutFormat;
    u8 _pad1B;
    /* 0x1C */ u16 link; /* index of the entry that holds this slot's image */
    u8 _pad1E[2];
} Gap80032038TexEntry;
STATIC_ASSERT(sizeof(Gap80032038TexEntry) == 0x20);
typedef struct Gap80032038Textures {
    u8 _pad0[4];
    /* 0x4 */ Gap80032038TexEntry entries[1];
} Gap80032038Textures;
typedef struct Gap80032038TexObj { u32 words[8]; } Gap80032038TexObj;   /* GXTexObj */
typedef struct Gap80032038TlutObj { u32 words[3]; } Gap80032038TlutObj; /* GXTlutObj */
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXInitTexObj(Gap80032038TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void GXInitTexObjCI(Gap80032038TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                    u8 mipmap, u32 tlutName);
void GXInitTlutObj(Gap80032038TlutObj* obj, void* lut, s32 format, u16 entries);
void GXLoadTlut(Gap80032038TlutObj* obj, u32 tlutName);
void GXInitTexObjLOD(Gap80032038TexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, s32 maxAniso);
void GXLoadTexObj(Gap80032038TexObj* obj, s32 map);
void fn_80033B58(Gap80032038Textures* textures, s32 index, s32 wrapS, s32 wrapT);
typedef struct Gap80032038TexCoord { u16 s, t; } Gap80032038TexCoord;
extern Gap80032038TexCoord lbl_800F7860[7]; /* quad corner texture coordinates, 0 or 1 */
typedef union Gap80032038WGPipe { /* PPCWGPipe */
    f32 f32;
    u32 u32;
} Gap80032038WGPipe;
#define GAP80032038_WGPIPE (*(volatile Gap80032038WGPipe*)0xCC008000) /* GXWGFifo */
void GXBegin(s32 primitive, s32 format, u16 count);
void fn_80033CC8(Gap80032038Chain* particle, Gap80032038Textures* textures);
void PSMTXRotRad(f32 m[3][4], char axis, f32 radians);
void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
void fn_80033F64(f32 width, f32 height, f32 degrees);
void fn_8003403C(f32 width, f32 height);
void fn_800340F4(f32 matrix[3][4]);
void fn_80034120(f32 matrix[3][4]);
void fn_8003414C(void);
#define GAP80032038_PARTICLES 5120
#define GAP80032038_EMITTERS 16
#define GAP80032038_COS_VALUES 1025
typedef struct Gap80032038PoolSlot {
    Gap80032038Obj obj;
    u8 _pad18[0x48];
} Gap80032038PoolSlot;
STATIC_ASSERT(sizeof(Gap80032038PoolSlot) == 0x60);
extern Gap80032038Chain lbl_80180040[GAP80032038_PARTICLES];
extern Gap80032038PoolSlot lbl_801F8040[GAP80032038_EMITTERS];
extern u8 lbl_803CBC78;
extern s32 lbl_803CBC7C;
void minigamesSetSomePointers(void);
void minigamesGXStuff(void);
void minigamesSetSomePointers2(void);
typedef struct Gap80032038Color { u8 r, g, b, a; } Gap80032038Color;
typedef struct Gap80032038SpriteKey {
    /* 0x0 */ s16 unk_0x0; /* compared with the owner's unk_0x64 */
    /* 0x2 */ s16 unk_0x2; /* compared with the sprite's unk_0x72 */
} Gap80032038SpriteKey;
/* Source of a sprite update (fn_80034BCC). */
typedef struct Gap80032038SpriteSource {
    u8 _pad0[0x64];
    /* 0x64 */ f32 (*matrix)[4];
    /* 0x68 */ Gap80032038Color color;
    /* 0x6C */ Gap80032038SpriteKey* key;
} Gap80032038SpriteSource;
typedef struct Gap80032038SpriteOwner {
    u8 _pad0[0x64];
    /* 0x64 */ u16 unk_0x64;
} Gap80032038SpriteOwner;
typedef struct Gap80032038Sprite {
    /* 0x00 */ Gap80032038SpriteOwner* owner;
    /* 0x04 */ struct Gap80032038Sprite* next;
    u8 _pad8[0x50];
    /* 0x58 */ Gap80032038Color baseColor;
    u8 _pad5C[0x16];
    /* 0x72 */ s16 unk_0x72;
    /* 0x74 */ Gap80032038Color color; /* baseColor modulated by the source's colour */
    /* 0x78 */ f32 matrix[3][4];
    /* 0xA8 */ u8 unk_0xA8;
} Gap80032038Sprite;
typedef struct Gap80032038SpriteList {
    u8 _pad0[0x8];
    /* 0x8 */ Gap80032038Sprite* head;
} Gap80032038SpriteList;
extern Gap80032038SpriteList* lbl_803CBC9C;
s32 fn_80034BCC(Gap80032038SpriteSource* source);
void fn_80035168(void);
typedef struct Gap80032038Actor {
    /* 0x00 */ struct Gap80032038Actor* unk0; /* parent */
    /* 0x04 */ struct Gap80032038Actor* unk4; /* next child of the same parent */
    /* 0x08 */ struct Gap80032038Actor* unk8; /* most recently added child */
    /* 0x0C */ f32 matrix[3][4];
    u8 _pad3C[0xC];
    /* 0x48 */ f32 x;
    /* 0x4C */ f32 y;
    /* 0x50 */ f32 z;
    /* 0x54 */ u32 flags; /* 0 = free; 1 in use, 2 drawMode kept as given, 4 script type 1 */
    /* 0x58 */ u32 textureOverride;
    /* 0x5C */ u32 unk5C;
    /* 0x60 */ u32 unk60; /* 0x10000 when created */
    /* 0x64 */ u16 sequence;
    /* 0x66 */ u8 slot; /* index of the entry's resource in lbl_8023D6C0 */
    /* 0x67 */ u8 unk67;
    /* 0x68 */ u8 drawMode;
    u8 _pad69[0x3];
    /* 0x6C */ f32 scale;
    /* 0x70 */ u8 playMode;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ u32 texture;
    u8 _pad78[0x30];
    /* 0xA8 */ u8 unkA8;
    u8 _padA9[0x3];
    /* 0xAC */ u16 unkAC[10]; /* 0xFFFF when created */
} Gap80032038Actor;
STATIC_ASSERT(sizeof(Gap80032038Actor) == 0xC0);
/* One entry of a scene script (MenusSceneScript in menus/menu_ui.h); type 3 ends the list. */
typedef struct Gap80032038ScriptEntry {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 sequence;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ u32 textureOverride;
    /* 0x10 */ u8 drawMode; /* 2 and 3 become 0 and 1 */
    /* 0x11 */ u8 unk11;
    /* 0x12 */ s16 parent; /* index of the parent entry, 0xFF = none */
    /* 0x14 */ u8 resource; /* resource id, looked up in lbl_8023D6C0 */
    u8 _pad15[0x3];
    /* 0x18 */ f32 scale;
    /* 0x1C */ u8 playMode;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ s16 unk1E;
} Gap80032038ScriptEntry;
STATIC_ASSERT(sizeof(Gap80032038ScriptEntry) == 0x20);
#define GAP80032038_SCRIPT_END 3
/* View of a queue task (Gap80069B08Queue and others): the range of lbl_80371C30 it owns. */
typedef struct Gap80032038Task {
    u8 _pad0[0x14];
    /* 0x14 */ u16 slot;  /* first entry */
    /* 0x16 */ u16 count; /* entries in use */
} Gap80032038Task;
#define GAP80032038_ACTOR_REF_COUNT 864
typedef struct Gap80032038ActorRef {
    /* 0x0 */ Gap80032038Actor* actor;
    /* 0x4 */ Gap80032038Task* owner; /* task whose range starts at this entry */
} Gap80032038ActorRef;
void fn_80034CEC(Gap80032038Task* task);
void fn_80034E20(Gap80032038Task* task, Gap80032038ScriptEntry* script);
Gap80032038Actor* fn_80034F50(Gap80032038ScriptEntry* entry);
extern Gap80032038Actor lbl_8039C3E0[864];
extern Gap80032038ActorRef lbl_80371C30[864];
extern u8 lbl_803C5F74[0xB4];
void PSMTXIdentity(f32 matrix[3][4]);
void fn_80011140(void);
void fn_800356B8(void);
/* One of the 20 UI resource slots (data_map.md "UI slots"). */
typedef struct Gap80032038UiSlot {
    /* 0x00 */ f32 matrix[3][4];
    /* 0x30 */ void* file;     /* NULL = free */
    /* 0x34 */ void* textures; /* texture archive, converted on load */
    /* 0x38 */ void* layout;
} Gap80032038UiSlot; /* 0x3C */
extern Gap80032038UiSlot lbl_803C4BE0[20];
#define GAP80032038_RESOURCE_SLOT_COUNT 864
extern s16 lbl_8023D6C0[GAP80032038_RESOURCE_SLOT_COUNT]; /* resource id held by each slot (-1 = free); the first 20 are the UI slots */
typedef struct Gap80032038SlotStrings {
    /* 0x00 */ char report[0x1C];
    /* 0x1C */ char file[0x10];
    /* 0x2C */ char message[1];
} Gap80032038SlotStrings;
extern Gap80032038SlotStrings lbl_800E68A8;
void OSReport(const char* message, ...);
void OSPanic(const char* file, s32 line, const char* message, ...);
void convertTextureHeader(void* textures);
void fn_8000B9C8(void* layout);
void fn_80035750(void* file, void* textures, s32 resourceID);
/* Start of a UI resource file (MenuUiFileHeader in menus/menu_ui.h): offsets from the file start. */
typedef struct Gap80032038UiFile {
    /* 0x0 */ u32 texturesOffset;
    /* 0x4 */ u32 layoutOffset;
} Gap80032038UiFile;
typedef struct Gap80032038LoadStatus {
    u8 _pad0[0x715];
    /* 0x715 */ s8 allowLoad; /* 1 when the disc loader is idle */
} Gap80032038LoadStatus;
extern Gap80032038LoadStatus lbl_803C6CF8;
void* ARAMTransfer(void* desc, void* dest, s32 loadInfo, void* aramAddress);
extern u8 lbl_803CBC90;   /* fn_80035838's step: 0 start, 1 loading, 2 done */
extern u8 lbl_803CBC91;   /* UI slot being loaded */
extern void* lbl_803CBC94; /* descriptor being loaded */
extern s32 lbl_803CB810;  /* resource id being loaded, -1 = none */
u8 fn_80035838(void* desc, u8 resourceID);
void fn_80035A00(void);
void fn_80035B50(s32 resourceID);
void fn_80035CA4(s32 resourceID);

void fn_800ACFB0(void* block); /* frees a heap block */

#endif // !__UNKNOWN_gap_80032038_H_
