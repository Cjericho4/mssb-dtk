#include "menus/rep_0F60.h"
#include "header_rep_data.h"
#include "game/match_setup/match_loading.h"
#include "Unknown/File_0x800bdd74.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/skinning.h"

/* One 0x64-byte model block, as filled in by fn_800126EC. */
typedef struct Rep0F60Block {
    u32 *files;
    u8 _04[0x14 - 0x4];
    f32 scale;
    u8 _18[0x64 - 0x18];
} Rep0F60Block;

/* The 0xD4-byte record at hugeAnimStruct +0x140, one per animation object. */
typedef struct Rep0F60Record {
    Rep0F60Block blocks[2];
    u8 _C8[0xCC - 0xC8];
    u8 _CC;
    u8 _CD[0xD4 - 0xCD];
} Rep0F60Record;

typedef struct Rep0F60Obj {
    void *actor;
    u8 _04[0x8 - 0x4];
    u32 *files;
    u8 _0C[0x10 - 0xC];
    void *_10;
    u8 _14[0x2C - 0x14];
    void *_2C;
    Rep0F60Record *_30;
    u8 _34[0x40 - 0x34];
    f32 _40;
    f32 _44;
    f32 _48;
    f32 _4C;
    u8 _50[0x5C - 0x50];
    u32 _5C;
    s16 _60;
    s16 _62;
    s16 _64;
    s16 _66;
    s16 _68;
    s16 _6A;
    s16 _6C;
    s16 _6E;
    u8 _70[0x162 - 0x70];
    union {
        /* Indexed by bone id; holds the actor's bone index, 0xFFFF for none. */
        u16 boneSlots[(0x252 - 0x162) / 2];
        struct {
            u8 _162[0x16A - 0x162];
            u16 _16A;
        };
    };
    E(s8, CHAR_ID) _252;
    u8 _253;
    u8 _254;
    s8 _255;
    u8 _256[0x25D - 0x256];
    u8 _25D;
    u8 _25E;
    u8 _25F;
    u8 _260;
    u8 _261;
    u8 _262;
    u8 _263;
    u8 _264;
    u8 _265;
    u8 _266;
    u8 _267;
    u8 _268;
    u8 _269;
    u8 _26A;
    u8 _26B;
    u8 _26C;
    u8 _26D;
    u8 _26E;
    u8 _26F;
    u8 _270;
    u8 _271;
    u8 _272;
    u8 _273;
    u8 _274[0x277 - 0x274];
    u8 _277;
    u8 _278[0x27C - 0x278];
} Rep0F60Obj;

#define BONE_SLOT_NONE 0xFFFF

/* Models in the loaded archive; each has a layout, geometry and texture offset. */
#define REP0F60_SOURCE_COUNT 19

typedef struct Rep0F60Slot {
    void *layout;
    void *geometry;
    void *texture;
} Rep0F60Slot;

typedef struct Rep0F60Huge {
    u8 _0000[0x60];
    ActorObjectTable *actorTables[2];
    u8 *unk68;
    u8 _006C[0xAC - 0x6C];
    s32 lights[4];
    u8 _00BC[0x140 - 0xBC];
    Rep0F60Record records[13];
    Rep0F60Obj pool[13];
    Rep0F60Obj *objects[13];
    u8 _2C84[0x2C88 - 0x2C84];
    u8 *unk2C88;
    u8 *unk2C8C;
    u32 unk2C90;
    u8 _2C94[0x2D6A - 0x2C94];
    s8 unk2D6A[0x2D94 - 0x2D6A];
    u8 *unk2D94;
    u8 _2D98[0x2D9C - 0x2D98];
    u8 *unk2D9C;
    union {
        Rep0F60Slot slots[REP0F60_SOURCE_COUNT];
        u32 sourceWords[REP0F60_SOURCE_COUNT * 3];
    };
    u8 _2E84[0x3078 - 0x2E84];
    u16 unk3078;
    u8 _307A;
} Rep0F60Huge;

extern Rep0F60Huge hugeAnimStruct;
extern Rep0F60Huge *lbl_2_bss_340140;

typedef struct Rep0F60ChallengeFile {
    u32 _00;
    u32 _04;
    u32 _08;
    u32 _0C;
} Rep0F60ChallengeFile;

void fn_2_8ACDC(void);

Rep0F60ChallengeFile ChallengeMapCharacterFiles[13] = {
    { 0x0000040B, 0x4005A338, 0x19233000, 0x0003A448 },
    { 0x0000040B, 0x4004D644, 0x1926D800, 0x00030E60 },
    { 0x0000040B, 0x40061CB0, 0x1929E800, 0x0003E260 },
    { 0x0000040B, 0x4004A820, 0x1930B800, 0x000316E0 },
    { 0x0000040B, 0x40046B64, 0x192DD000, 0x0002E4EC },
    { 0x0000040B, 0x40047D78, 0x1933D000, 0x0002F2DC },
    { 0x0000040B, 0x40042A7C, 0x1936C800, 0x0002AD8C },
    { 0x0000040B, 0x40047B30, 0x19397800, 0x0002D5A8 },
    { 0x0000040B, 0x4003F9D0, 0x193C5000, 0x00025C68 },
    { 0x0000040B, 0x400413A4, 0x193EB000, 0x000292B0 },
    { 0x0000040B, 0x40044F28, 0x19432000, 0x0002D5EC },
    { 0x0000040B, 0x40030574, 0x19414800, 0x0001D740 },
    { 0x0000040B, 0x40036CD8, 0x1945F800, 0x00023828 },
};

MatchFileDescriptor lbl_2_data_2FA60[54] = {
    { 0x0000040B, 0x4005A338, 0x19233000, 0x0003A448 },
    { 0x0000040B, 0x40062C34, 0x19483800, 0x000405F4 },
    { 0x0000040B, 0x4004A820, 0x1930B800, 0x000316E0 },
    { 0x0000040B, 0x4005C0CC, 0x194C4000, 0x0003C38C },
    { 0x0000040B, 0x4004D644, 0x1926D800, 0x00030E60 },
    { 0x0000040B, 0x4004E624, 0x19500800, 0x000333F4 },
    { 0x0000040B, 0x40046B64, 0x192DD000, 0x0002E4EC },
    { 0x0000040B, 0x40047BF8, 0x19534000, 0x0002D124 },
    { 0x0000040B, 0x400474C4, 0x19561800, 0x0002D2C4 },
    { 0x0000040B, 0x40047D78, 0x1933D000, 0x0002F2DC },
    { 0x0000040B, 0x40061CB0, 0x1929E800, 0x0003E260 },
    { 0x0000040B, 0x4005C08C, 0x1958F000, 0x0003F088 },
    { 0x0000040B, 0x40044F28, 0x19432000, 0x0002D5EC },
    { 0x0000040B, 0x4003F9D0, 0x193C5000, 0x00025C68 },
    { 0x0000040B, 0x4002F3E8, 0x195CE800, 0x0001E374 },
    { 0x0000040B, 0x40049F94, 0x195ED000, 0x0002D67C },
    { 0x0000040B, 0x40030574, 0x19414800, 0x0001D740 },
    { 0x0000040B, 0x4004EB58, 0x1961A800, 0x00031A64 },
    { 0x0000040B, 0x4002D3B8, 0x1964C800, 0x0001C224 },
    { 0x0000040B, 0x40042A7C, 0x1936C800, 0x0002AD8C },
    { 0x0000040B, 0x400425E0, 0x19669000, 0x0002BC8C },
    { 0x0000040B, 0x40047B30, 0x19397800, 0x0002D5A8 },
    { 0x0000040B, 0x400425E0, 0x19669000, 0x0002BC8C },
    { 0x0000040B, 0x40040EF0, 0x19695000, 0x00028E20 },
    { 0x0000040B, 0x40035DC0, 0x196BE000, 0x00021B80 },
    { 0x0000040B, 0x40027FF8, 0x196E0000, 0x00018538 },
    { 0x0000040B, 0x40027FF8, 0x196F8800, 0x00018538 },
    { 0x0000040B, 0x4003F0E8, 0x19711000, 0x00026FA4 },
    { 0x0000040B, 0x40036CD8, 0x1945F800, 0x00023828 },
    { 0x0000040B, 0x4003F9D0, 0x19738000, 0x00025C68 },
    { 0x0000040B, 0x4003F9D0, 0x1975E000, 0x00025C68 },
    { 0x0000040B, 0x4003F9D0, 0x19784000, 0x00025C68 },
    { 0x0000040B, 0x4003F9D0, 0x197AA000, 0x00025C68 },
    { 0x0000040B, 0x400413A4, 0x193EB000, 0x000292B0 },
    { 0x0000040B, 0x40034750, 0x197D0000, 0x000200C4 },
    { 0x0000040B, 0x40034750, 0x197F0800, 0x000200C4 },
    { 0x0000040B, 0x40034750, 0x19811000, 0x000200C4 },
    { 0x0000040B, 0x4002E558, 0x19831800, 0x0001C538 },
    { 0x0000040B, 0x4003CA98, 0x1984E000, 0x0002768C },
    { 0x0000040B, 0x4005577C, 0x19875800, 0x000386A0 },
    { 0x0000040B, 0x40023EF8, 0x198AE000, 0x00017274 },
    { 0x0000040B, 0x4003307C, 0x198C5800, 0x000203B8 },
    { 0x0000040B, 0x4003EF28, 0x198E6000, 0x000297C4 },
    { 0x0000040B, 0x4003CC00, 0x1990F800, 0x00027F38 },
    { 0x0000040B, 0x40030574, 0x19937800, 0x0001D740 },
    { 0x0000040B, 0x40030574, 0x19955000, 0x0001D740 },
    { 0x0000040B, 0x40030574, 0x19972800, 0x0001D740 },
    { 0x0000040B, 0x40030574, 0x19990000, 0x0001D740 },
    { 0x0000040B, 0x40038A88, 0x199AD800, 0x00023C60 },
    { 0x0000040B, 0x4002A408, 0x199D1800, 0x0001AB60 },
    { 0x0000040B, 0x40038A88, 0x199EC800, 0x00023C60 },
    { 0x0000040B, 0x4002A408, 0x19A10800, 0x0001AB60 },
    { 0x0000040B, 0x4003AD18, 0x19A2B800, 0x00021DBC },
    { 0x0000040B, 0x4003AD18, 0x19A4D800, 0x00021DBC },
};

u32 lbl_2_data_2FDC0[34] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x18, 0x1B,
    0x1C, 0x21, 0x25, 0x26, 0x27, 0x28, 0x29, 0x30,
    0, 0,
};

MatchFileDescriptor challengeMapModelsFileDescriptor[1] = {
    { 0x0000040B, 0x400D198C, 0x191D5800, 0x0005D268 },
};

MatchFileDescriptor cupModelsFileDescriptorChallengeMap[1] = {
    { 0x0000040B, 0x400204C0, 0x191C1800, 0x00013FCC },
};

void *lbl_2_data_2FE68[5] = { NULL, NULL, NULL, (void *)2, (void *)fn_2_8ACDC };

u8 lbl_2_data_2FE7C[2][4] = {
    { 0x05, 0x06, 0x09, 0x0B },
    { 0x07, 0x08, 0x0A, 0x0C },
};

u32 lbl_2_data_2FE84[10] = {
    1, 1, 5, 5, 5, 5, 5, 5, 2, 5,
};

u32 lbl_2_data_2FEAC[10] = {
    2, 0xB, 4, 7, 0xA, 2, 8, 0xB, 0x26, 0,
};

f32 lbl_2_data_2FED4[3] = {
    0.0f, 0.0f, 0.0f,
};

f32 lbl_2_data_2FEE0[3] = {
    0.0f, 0.0f, 0.0f,
};

extern void *lbl_2_bss_1A824C;
extern u8 lbl_2_data_3CD0[];
extern u8 lbl_800E869C[];

void setLITLightPtr(void *light);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void LoadActorLayout(void *a);
void convertGeometryAndSknHeader(void *a, s32 b);
void haveActLayoutPointToGeoHeader(void *a, void *b);
void convertTextureHeader(void *a);
void UpdateTexturePalettePointers(void *a, void *b);
void animateBallRelated(void *table, u16 index, u16 slot, void *data, int anim, int arg5);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void removeCurrentDrawingItem(void);
void fn_2_4E824(void);
void fn_80052D70(void);
void fn_2_48DB4(void);
void menuCamera_snapToPreset(void);
extern void *currentDrawingItem;
extern s8 lbl_803C6CF8[];
extern u8 lbl_80366158[];
extern u8 highLevelSimulationFlag;
void *memset(void *dst, s32 value, u32 size);
void characterAndBallDisplayRelated(void *entry, u16 buffer, u16 slot, void *layout, void *anim, void *skn);
void callDSInsertListObject(void *actor, u16 value);
void fn_800B2BA8(void *actor, u16 bone, s32 a, s32 b);
void setHandModelAttached(int idx, s32 hand, s32 flag);
void adjustInternalPointers(void *p);
void fn_80014990(int idx, void *a, void *b);
void ACTActorRelated(void *a, void *b);
void fn_800B2C08(void *a, u16 b);
void initShortsHandleCompressedDiskReads(void *rec);
void fn_800126EC(Rep0F60Block *block, void *tex, u8 *partIndex);
void fn_800638B4(void *rec, void *actor);
void fn_80063010(void *rec, void *actor);
void fn_8004B7B4(void *rec, void *actor);
void fn_800637BC(void *rec, void *actor);
void fn_800637D4(void *rec, void *actor);
void fn_80052634(void *rec, void *actor);
void fn_80062ED4(void *rec, void *actor);
void initSpecialHandBones(void *rec, void *actor);
void initActorArray(void);
void ANIMGet(void *anim);
void fn_80014204(s32 count);
void *fn_80023AA4(void);
extern void *lbl_2_bss_1A8248;
void fn_2_94854(s32 a);
void menuCamera_setFollowSlot(s32 a);
void menuCamera_setEyeFollowsSlot(s32 a);
void menuCamera_setSpringPreset(s32 a);
void fn_800B2B54(void *actor, u16 bone, s32 mode);
void fn_800B2B4C(void *actor, f32 value);
void actorRelated(void *a, u32 b, u32 c);
void fn_8001B5EC(s32 slot, u8 value);
void fn_8001B308(s32 slot, u8 value);
extern u8 lbl_2_bss_1A81D4[];
u8 *fn_80052768_getCamera(s32 idx);
void fn_2_190DC(void *a, void *b);
void *getAnimObjectActor(void *obj);
f32 getActorBoneAnimTime(void *actor, u16 bone);
typedef struct Rep0F60AnimSet {
    u8 _00[0x10];
    void *anims10[7];
    void *anims2C[2];
    void *anims34[7];
    u8 unk50[0x1D];
} Rep0F60AnimSet;

extern Rep0F60AnimSet lbl_2_bss_3401C0;
extern Rep0F60AnimSet *lbl_2_bss_3401BC;
extern f32 lbl_2_bss_B2B8;
void *memcpy(void *dst, const void *src, u32 size);
f32 fn_2_4A1E8(f32 x);
void fn_800BD548(void *actor, int mode, ...);


// .text:0x0008EA80 size:0x2CC mapped:0x806CDB14
void fn_2_8EA80(void) {
    s32 i;
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        lbl_2_bss_340140 = (Rep0F60Huge *)&hugeAnimStruct;
        lbl_2_bss_3401BC = &lbl_2_bss_3401C0;
        *(s16 *)(item + 0x14) = 0;
        fn_2_4E824();
        fn_80052D70();
        fn_2_8DCD8();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        lbl_2_bss_340140->pool[*(s16 *)(item + 0x14)].files = ARAMTransfer(&ChallengeMapCharacterFiles[*((u8 *)lbl_2_bss_1A8248 + 0x441C)], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 3;
        }
        break;
    case 3:
        lbl_2_bss_340140->pool[*(s16 *)(item + 0x14)].files = ARAMTransfer(&ChallengeMapCharacterFiles[*(s16 *)(item + 0x14) + 5], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 4;
        break;
    case 4:
        if (lbl_803C6CF8[0x715] == 1) {
            if (*(s16 *)(item + 0x14) == *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746)) {
                item[0x28] = 5;
            } else {
                item[0x28] = 3;
            }
        }
        break;
    case 5:
        for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
            lbl_2_bss_340140->objects[i] = &hugeAnimStruct.pool[i];
            lbl_2_bss_340140->objects[i]->_255 = i;
            lbl_2_bss_340140->objects[i]->_254 = i;
            lbl_2_bss_340140->objects[i]->_252 = lbl_2_data_3CD0[i];
            fn_2_8D270((u8)i);
        }
        item[0x28] = 6;
        break;
    case 6:
        item[0x28] = 7;
        break;
    case 7:
        fn_2_94854(0xB);
        menuCamera_setFollowSlot(0);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_setSpringPreset(1);
        menuCamera_snapToPreset();
        lbl_2_bss_340140->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008E8A4 size:0x1DC mapped:0x806CD938
void fn_2_8E8A4(void) {
    s32 i;
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        lbl_2_bss_340140 = (Rep0F60Huge *)&hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        fn_2_4E824();
        fn_80052D70();
        fn_2_8DCD8();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        lbl_2_bss_340140->pool[*(s16 *)(item + 0x14)].files = ARAMTransfer(&ChallengeMapCharacterFiles[*(s16 *)(item + 0x16)], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
            lbl_2_bss_340140->objects[i] = &hugeAnimStruct.pool[i];
            lbl_2_bss_340140->objects[i]->_255 = i;
            lbl_2_bss_340140->objects[i]->_254 = i;
            lbl_2_bss_340140->objects[i]->_252 = 0x1C;
            fn_2_8D270((u8)i);
        }
        item[0x28] = 6;
        break;
    case 6:
        lbl_2_bss_340140->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008E6A4 size:0x200 mapped:0x806CD738
void fn_2_8E6A4(void) {
    s32 i;
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        lbl_2_bss_340140 = (Rep0F60Huge *)&hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        fn_2_4E824();
        fn_80052D70();
        fn_2_8DCD8();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        lbl_2_bss_340140->pool[*(s16 *)(item + 0x14)].files = ARAMTransfer(&lbl_2_data_2FA60[lbl_2_data_2FDC0[*(s16 *)(item + 0x16)]], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
            lbl_2_bss_340140->objects[i] = &hugeAnimStruct.pool[i];
            lbl_2_bss_340140->objects[i]->_255 = i;
            lbl_2_bss_340140->objects[i]->_254 = i;
            lbl_2_bss_340140->objects[i]->_252 = lbl_800E869C[*(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197706)];
            fn_2_8D270((u8)i);
        }
        item[0x28] = 6;
        break;
    case 6:
        lbl_2_bss_340140->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008E478 size:0x22C mapped:0x806CD50C
void fn_2_8E478(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        lbl_2_bss_340140 = (Rep0F60Huge *)&hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        item[0x28] = 1;
        break;
    case 1:
        lbl_2_bss_340140->unk2D9C = ARAMTransfer(challengeMapModelsFileDescriptor, 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        fn_2_8C910();
        item[0x28] = 6;
        break;
    case 6:
        fn_2_8B418();
        fn_2_8C724();
        fn_80052D70();
        *((u8 *)lbl_2_bss_1A824C + 0x1978F3) = 1;
        lbl_2_bss_340140->_307A = 4;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008DFB0 size:0x4C8 mapped:0x806CD044
void fn_2_8DFB0(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        lbl_2_bss_340140 = (Rep0F60Huge *)&hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        fn_2_4E824();
        fn_80052D70();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746) = 0;
        lbl_2_bss_340140->unk2D9C = ARAMTransfer(cupModelsFileDescriptorChallengeMap, 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        fn_2_8B2C0();
        item[0x28] = 6;
        break;
    case 6:
        fn_2_8B158();
        fn_2_8C724();
        fn_80052D70();
        item[0x28] = 7;
        break;
    case 7:
        item[0x28] = 8;
        break;
    case 8:
        lbl_2_bss_340140->_307A = 3;
        item[0x28] = 9;
        break;
    case 9:
        item[0x28] = 10;
        break;
    case 10:
        lbl_2_bss_340140->_307A = 3;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008DCD8 size:0x2D8 mapped:0x806CCD6C
#pragma dont_inline on
void fn_2_8DCD8(void) {
    s32 i;

    fn_2_8DC00();
    fn_2_8DB14();

    initActorArray();
    fn_80014204(*(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746));
    *(void **)((u8 *)lbl_2_bss_340140 + 0x13C) = fn_80023AA4();

    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        *((u8 *)lbl_2_bss_340140 + 0xE59 + i * 0x27C) = i;
        lbl_2_bss_340140->objects[i] = NULL;
        lbl_2_bss_340140->unk2D6A[i] = -1;
        *((s8 *)lbl_2_bss_340140 + 0xE5B + i * 0x27C) = -1;
    }

    for (i = 0; i < 9; i++) {
        *((s8 *)lbl_2_bss_340140 + 0x2D7F + i) = -1;
    }
    for (i = 0; i < 4; i++) {
        *((s8 *)lbl_2_bss_340140 + 0x2D89 + i) = -1;
    }
    *((u8 *)lbl_2_bss_340140 + 0x2D77) = 0;
    *((u8 *)lbl_2_bss_340140 + 0x2D7B) = 0;
}
#pragma dont_inline reset

// .text:0x0008DC00 size:0xD8 mapped:0x806CCC94
void fn_2_8DC00(void) {
    s32 i;
    u32 max = 0;
    s32 stride;

    for (i = 0; i < 13; i++) {
        u32 v = ChallengeMapCharacterFiles[i]._04 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    lbl_2_bss_340140->unk2C8C = _OSAllocFromHeap(32, stride * *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746));
    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        *(u8 **)((u8 *)lbl_2_bss_340140 + 0xC0C + i * 0x27C) = lbl_2_bss_340140->unk2C8C + i * stride;
    }
}

// .text:0x0008DB14 size:0xEC mapped:0x806CCBA8
void fn_2_8DB14(void) {
    s32 i;
    u32 max = 0;
    u32 stride;

    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        u32 v = ChallengeMapCharacterFiles[i]._04 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    lbl_2_bss_340140->unk2C90 = stride;
    lbl_2_bss_340140->unk2C88 = _OSAllocFromHeap(32, stride * *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746));
    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        *(u32 *)((u8 *)lbl_2_bss_340140 + 0xC14 + i * 0x27C) = 0;
    }
}

// .text:0x0008D9DC size:0x138 mapped:0x806CCA70
void fn_2_8D9DC(s32 mode) {
    s32 i;

    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        lbl_2_bss_340140->objects[i] = &hugeAnimStruct.pool[i];
        lbl_2_bss_340140->objects[i]->_255 = i;
        lbl_2_bss_340140->objects[i]->_254 = i;
        switch (mode) {
        case 0:
            lbl_2_bss_340140->objects[i]->_252 = lbl_2_data_3CD0[i];
            break;
        case 2:
            lbl_2_bss_340140->objects[i]->_252 = 0x1C;
            break;
        case 1:
            lbl_2_bss_340140->objects[i]->_252 = lbl_800E869C[*(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197706)];
            fn_2_8D270((u8)i);
            break;
        }
    }
}

static inline u8 isSpecialHandChar(s8 id) {
    BOOL result = FALSE;

    if (id == CHAR_ID_MONTY || id == CHAR_ID_PETEY || id == CHAR_ID_GOOMBA || id == CHAR_ID_PARAGOOMBA) {
        result = TRUE;
    }
    return result != FALSE;
}

// .text:0x0008D270 size:0x76C mapped:0x806CC304
void fn_2_8D270(u8 idx) {
    Rep0F60Obj *rec = &lbl_2_bss_340140->pool[idx];
    u32 tex;
    ActorObjectEntry *entry;
    u32 layout;
    u32 geo;
    u32 skn;
    ActorObjectEntry *tableEntry;
    u16 boneCount;
    u16 boneId;
    s32 bone;
    s32 i;
    u32 *header;
    s32 handA;
    s32 handB;
    Rep0F60Record *record;
    void *file13;
    void *file14;

    entry = getAnimObjectActor(rec);
    header = rec->files;
    for (i = 0; i < 15; i++) {
        if (rec->files[i] == 0) {
            break;
        }
        rec->files[i] = (u32)header + header[i];
    }
    tex = rec->files[0];
    convertTextureHeader((void *)tex);
    layout = rec->files[1];
    if (layout != 0) {
        geo = rec->files[2];
        skn = rec->files[3];
        LoadActorLayout((void *)layout);
        convertGeometryAndSknHeader((void *)geo, skn);
        haveActLayoutPointToGeoHeader((void *)layout, (void *)geo);
        UpdateTexturePalettePointers((void *)geo, (void *)tex);
    } else {
        return;
    }
    rec->_10 = (void *)rec->files[4];
    ANIMGet(rec->_10);
    characterAndBallDisplayRelated(entry, rec->_255, idx, (void *)layout, rec->_10, (void *)skn);

    tableEntry = &lbl_2_bss_340140->actorTables[0]->entries[idx];
    if (rec == NULL && lbl_2_bss_340140->actorTables[0] == NULL && tableEntry == NULL) {
        return;
    }
    boneCount = tableEntry->actor->totalBones;
    memset(rec->boneSlots, 0xFF, sizeof(rec->boneSlots));
    for (i = 0; i < boneCount; i++) {
        boneId = tableEntry->actor->boneArray[i]->boneID;
        if (boneId != BONE_SLOT_NONE) {
            rec->boneSlots[boneId] = i;
        }
    }
    bone = rec->boneSlots[19];
    callDSInsertListObject(entry->actor, bone);
    bone = rec->boneSlots[25];
    callDSInsertListObject(entry->actor, bone);
    bone = rec->boneSlots[36];
    callDSInsertListObject(entry->actor, bone);
    rec->actor = entry->actor;
    bone = rec->boneSlots[3];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2B54(rec->actor, bone, 13);
    }
    fn_800BD548(entry, 4, lbl_2_bss_340140->lights[0], lbl_2_bss_340140->lights[1], lbl_2_bss_340140->lights[2],
                lbl_2_bss_340140->lights[3]);
    rec->_40 = rec->_44 = rec->_48 = 0.0f;
    CTRLSetTranslation(&entry->control, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&entry->control, 0.0f, 0.0f, 0.0f);
    entry->speed = 0.5f;
    entry->speedPending = 1;
    bone = rec->boneSlots[3];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2BA8(entry->actor, bone, 0, 0);
        entry->actor->boneArray[(u16)bone]->unk136 = TRUE;
    }
    bone = rec->boneSlots[2];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2BA8(entry->actor, bone, 0, 0);
        entry->actor->boneArray[(u16)bone]->unk136 = TRUE;
    }
    bone = rec->boneSlots[1];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2BA8(entry->actor, bone, 0, 0);
        entry->actor->boneArray[(u16)bone]->unk136 = TRUE;
    }
    bone = rec->boneSlots[36];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2BA8(entry->actor, bone, 0, 0);
    }
    bone = rec->boneSlots[46];
    if (bone != BONE_SLOT_NONE) {
        fn_800B2BA8(entry->actor, bone, 0, 0);
        entry->actor->boneArray[(u16)bone]->unk136 = TRUE;
    }

    record = &lbl_2_bss_340140->records[rec->_255];
    if (rec->files[5] != 0) {
        rec->_30 = &lbl_2_bss_340140->records[idx];
        record->blocks[0].files = rec->files;
        fn_800126EC(&record->blocks[0], (void *)tex, lbl_2_data_2FE7C[0]);
        record->blocks[1].files = rec->files;
        fn_800126EC(&record->blocks[1], (void *)tex, lbl_2_data_2FE7C[1]);
    }

    if (isSpecialHandChar(rec->_252) & 1) {
        switch (rec->_252) {
        case CHAR_ID_MONTY:
            handA = 4;
            handB = 5;
            break;
        case CHAR_ID_PETEY:
            handA = 2;
            handB = 3;
            break;
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            handA = 6;
            handB = 7;
            break;
        }
    } else {
        handA = 1;
        handB = 0;
    }
    setHandModelAttached(idx, handA, TRUE);
    setHandModelAttached(idx, handB, TRUE);
    rec->_2C = NULL;
    file13 = (void *)rec->files[13];
    if (file13 != NULL) {
        file14 = (void *)rec->files[14];
        if (file14 != NULL) {
            adjustInternalPointers(file13);
            fn_80014990(idx, file13, file14);
            ACTActorRelated(file13, entry);
        }
    }
    rec->_30->_CC = 1;
    rec->_30->blocks[1].scale = 0.5f;
    rec->_30->blocks[0].scale = 0.5f;
    fn_800B2C08(entry->actor, rec->_16A);
    initShortsHandleCompressedDiskReads(rec);
    entry->callback = (void (*)(ActorObjectEntry *))fn_2_8D24C;

    rec->_60 = -1;
    rec->_62 = -1;
    rec->_64 = -1;
    rec->_66 = -1;
    rec->_68 = -1;
    rec->_6A = -1;
    rec->_6C = -1;
    rec->_6E = -1;
    rec->_25D = 0;
    rec->_25E = 0;
    rec->_25F = 0;
    rec->_260 = 0;
    rec->_261 = 0;
    rec->_262 = 1;
    rec->_263 = 1;
    rec->_264 = 1;
    rec->_265 = 0;
    rec->_266 = 0;
    rec->_267 = 0;
    rec->_268 = 0;
    rec->_269 = 0;
    rec->_26A = 0;
    rec->_26B = 0;
    rec->_26C = 0;
    rec->_26D = 0;
    rec->_26E = 0;
    rec->_270 = 0;
    rec->_271 = 0;
    rec->_272 = 0;
    rec->_273 = 0;
    rec->_277 = 0xFF;
    rec->_5C = 0;
    rec->_4C = 0.5f;

    switch (rec->_252) {
    case CHAR_ID_DK:
        fn_800638B4(rec, entry);
        break;
    case CHAR_ID_YOSHI:
    case CHAR_ID_WARIO:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        fn_80063010(rec, entry);
        break;
    case CHAR_ID_BOWSERJR:
        fn_8004B7B4(rec, entry);
        break;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_KOOPA_RED:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_NOKI_GREEN:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        fn_800637BC(rec, entry);
        break;
    case CHAR_ID_PETEY:
        entry->actor->unk99 = 1;
        initSpecialHandBones(rec, entry);
        break;
    case CHAR_ID_PARAGOOMBA:
        fn_800637D4(rec, entry);
        /* fallthrough */
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        initSpecialHandBones(rec, entry);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        fn_80052634(rec, entry);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        fn_80062ED4(rec, entry);
        break;
    }

    fn_2_8CD58(idx, 0, 1, 1, 0, 0, 0);
}

// .text:0x0008D24C size:0x24 mapped:0x806CC2E0
void fn_2_8D24C(void *obj) {
    setLITLightPtr(*(void **)((u8 *)obj + 0x70));
}

// .text:0x0008D024 size:0x228 mapped:0x806CC0B8
void fn_2_8D024(void) {
    Rep0F60Obj *obj;
    s32 i;
    s32 boneIdx;
    f32 time;

    for (i = 0; i < *(s16 *)((u8 *)lbl_2_bss_1A824C + 0x197746); i++) {
        obj = lbl_2_bss_340140->objects[i];
        if (obj == NULL || obj->_25D == 0) {
            continue;
        }
        if (obj->_6A < 0x258 && lbl_80366158[0x28] == 0 && highLevelSimulationFlag == 0 && obj->_26F == 0) {
            obj->_6A++;
        }
        time = 1.0f;
        if (hugeAnimStruct.objects[i] != NULL) {
            boneIdx = hugeAnimStruct.objects[i]->_16A;
        } else {
            boneIdx = 0xFFFF;
        }
        if (boneIdx != 0xFFFF) {
            time = getActorBoneAnimTime(*(void **)getAnimObjectActor(obj), boneIdx);
        }
        obj->_68 = time / obj->_4C;

        if (obj->_25E == 1 || (obj->_25E == 2 && obj->_68 == 0 && obj->_6A > 1) || obj->_62 == -1) {
            if (obj->_64 >= 0) {
                fn_2_8CD58(i, obj->_64, obj->_260, obj->_263, obj->_6C, obj->_266, obj->_26A);
                obj->_60 = obj->_62;
                obj->_62 = obj->_64;
                obj->_64 = -1;
                obj->_25F = obj->_260;
                obj->_262 = obj->_263;
                obj->_265 = obj->_266;
                obj->_269 = obj->_26A;
                obj->_26C = obj->_26D;
                obj->_6A = 0;
                if (obj->_66 >= 0) {
                    obj->_64 = obj->_66;
                    obj->_6C = obj->_6E;
                    obj->_260 = obj->_261;
                    obj->_263 = obj->_264;
                    obj->_25E = 2;
                    obj->_266 = obj->_267;
                    obj->_26A = obj->_26B;
                    obj->_26D = obj->_26E;
                    obj->_66 = -1;
                    continue;
                }
            }
            obj->_25E = 0;
        }
    }
}

// .text:0x0008CD58 size:0x2CC mapped:0x806CBDEC
void fn_2_8CD58(int slot, int a, u8 b, int c, s16 d, int e, u8 f) {
    Rep0F60Obj *obj = lbl_2_bss_340140->objects[slot];
    u32 tableA;
    u32 tableB;
    u8 *actor;
    f32 scale = 0.0f;
    u16 bone;
    void *anim;

    if (slot == 4) {
        tableA = 1;
        tableB = 0;
    } else {
        tableA = lbl_2_data_2FE84[a];
        tableB = lbl_2_data_2FEAC[a];
    }
    if (obj == NULL) {
        return;
    }
    actor = getAnimObjectActor(obj);
    if (f != 0) {
        scale = 1.0f / (f32)f;
    }
    if (obj->_26C == 0) {
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->_16A : 0xFFFF;
        fn_800B2B54(*(void **)obj, bone, 13);
    } else {
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->_16A : 0xFFFF;
        fn_800B2B54(*(void **)obj, bone, 1);
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->_16A : 0xFFFF;
        fn_800B2B54(*(void **)actor, bone, 1);
        fn_800B2B4C(*(void **)actor, 0.125f);
        *(f32 *)(*(u8 **)actor + 0x8C) = 0.0f;
    }
    if (obj->_2C != NULL) {
        actorRelated((u8 *)obj->_2C + 4, tableA, tableB);
    }
    if (obj->_30 != NULL && *((u8 *)obj->_30 + 0xCC) != 0) {
        actorRelated((u8 *)obj->_30 + 0x68, tableA, tableB);
        actorRelated((u8 *)obj->_30 + 4, tableA, tableB);
    }
    anim = obj->_10;
    if (anim != NULL) {
        if (a >= *(u16 *)((u8 *)anim + 0xA) || a < 0) {
            return;
        }
        *(void **)(actor + 4) = anim;
        *(s16 *)(actor + 0x0E) = a;
        actor[0x58] = 1;
        actor[0x59] = anim != NULL;
        actor[0x5A] = anim != NULL;
        *(f32 *)(actor + 0x5C) = 0.0f;
        *(f32 *)(actor + 0x60) = scale;
    }
    if (b != 0) {
        actor[0x5B] = 3;
    } else {
        actor[0x5B] = 2;
    }
    *(f32 *)(actor + 0x5C) = d * obj->_4C;
    actor[0x59] = 1;
    fn_8001B5EC(slot, c);
    fn_8001B308(slot, e);
    obj->_268 = c;
}

// .text:0x0008CCCC size:0x8C mapped:0x806CBD60
void fn_2_8CCCC(int slot, int a, u8 b, u8 mode, u8 c, s16 e, u8 f, int g) {
    Rep0F60Obj *obj = lbl_2_bss_340140->objects[slot];

    if (obj == NULL) {
        return;
    }
    if (mode == 1 && obj->_62 == a) {
        return;
    }
    if (mode == 3) {
        mode = 1;
        obj->_64 = a;
    }
    obj->_6C = e;
    obj->_260 = b;
    obj->_25E = mode;
    obj->_263 = c;
    obj->_266 = f;
    obj->_26D = 0;
    if (g == -1) {
        obj->_26A = 5;
    } else {
        obj->_26A = g;
    }
    obj->_66 = -1;
}

// .text:0x0008CCAC size:0x20 mapped:0x806CBD40
void fn_2_8CCAC(int idx, u8 val) {
    u8 *rec = (u8 *)lbl_2_bss_340140 + idx * 0x27C + 0xC04;

    if (rec != NULL) {
        rec[0x25D] = val;
    }
}

// .text:0x0008CC88 size:0x24 mapped:0x806CBD1C
BOOL fn_2_8CC88(int slot) {
    return hugeAnimStruct.objects[slot]->_68 == 0;
}

// .text:0x0008C910 size:0x378 mapped:0x806CB9A4
void fn_2_8C910(void) {
    u8 *file;
    int i;
    int j;

    lbl_2_bss_340140->unk3078 = 0;
    file = lbl_2_bss_340140->unk2D9C;
    for (i = 0; i < REP0F60_SOURCE_COUNT * 3; i++) {
        lbl_2_bss_340140->sourceWords[i] = (u32)file + *(u32 *)(file + i * 4);
    }
    for (j = 0; j < 7; j++) {
        lbl_2_bss_3401BC->anims10[j] = file + *(u32 *)(file + i * 4);
        ANIMGet(lbl_2_bss_3401BC->anims10[j]);
        i++;
    }
    for (j = 0; j < 2; j++) {
        lbl_2_bss_3401BC->anims2C[j] = file + *(u32 *)(file + i * 4);
        ANIMGet(lbl_2_bss_3401BC->anims2C[j]);
        i++;
    }
    lbl_2_bss_3401BC->anims34[0] = file + *(u32 *)(file + i * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[0]);
    lbl_2_bss_3401BC->anims34[1] = file + *(u32 *)(file + (i + 1) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[1]);
    lbl_2_bss_3401BC->anims34[2] = file + *(u32 *)(file + (i + 2) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[2]);
    lbl_2_bss_3401BC->anims34[3] = file + *(u32 *)(file + (i + 3) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[3]);
    lbl_2_bss_3401BC->anims34[4] = file + *(u32 *)(file + (i + 4) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[4]);
    lbl_2_bss_3401BC->anims34[5] = file + *(u32 *)(file + (i + 5) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[5]);
    lbl_2_bss_3401BC->anims34[6] = file + *(u32 *)(file + (i + 6) * 4);
    ANIMGet(lbl_2_bss_3401BC->anims34[6]);
    for (i = 0; i < REP0F60_SOURCE_COUNT; i++) {
        void *layout = lbl_2_bss_340140->slots[i].layout;
        void *geometry = lbl_2_bss_340140->slots[i].geometry;
        void *texture = lbl_2_bss_340140->slots[i].texture;

        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, 0);
        haveActLayoutPointToGeoHeader(layout, geometry);
        convertTextureHeader(texture);
        UpdateTexturePalettePointers(geometry, texture);
    }
}

// .text:0x0008C80C size:0x104 mapped:0x806CB8A0
void fn_2_8C80C(int slot, int start, int count, int animA, int animB) {
    int end = start + count;
    int i;

    for (i = start; i < end; i++) {
        animateBallRelated(lbl_2_bss_340140->unk68, (u16)i, (u16)i,
                           lbl_2_bss_340140->slots[slot].layout, animA, animB);
        *(u8 *)(*(u8 **)(lbl_2_bss_340140->unk68 + 0x34 + i * 0x90) + 0x99) = 1;
        fn_800BD548(lbl_2_bss_340140->unk68 + 0x34 + i * 0x90, 4,
                    *(int *)((u8 *)lbl_2_bss_340140 + 0xAC), *(int *)((u8 *)lbl_2_bss_340140 + 0xB0),
                    *(int *)((u8 *)lbl_2_bss_340140 + 0xB4), *(int *)((u8 *)lbl_2_bss_340140 + 0xB8));
        CTRLSetTranslation((Control *)(lbl_2_bss_340140->unk68 + 0x44 + i * 0x90), 0.0f, 0.0f, 0.0f);
        CTRLSetRotation((Control *)(lbl_2_bss_340140->unk68 + 0x44 + i * 0x90), 0.0f, 0.0f, 0.0f);
    }
}

// .text:0x0008C724 size:0xE8 mapped:0x806CB7B8
void fn_2_8C724(void) {
    int i;

    for (i = 0; i < lbl_2_bss_340140->unk3078; i++) {
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x04) = 0.0f;
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x08) = 0.0f;
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x0C) = 0.0f;
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x10) = 0.0f;
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x14) = 0.0f;
        *(f32 *)(lbl_2_bss_340140->unk2D94 + i * 0x28 + 0x18) = 0.0f;
        (lbl_2_bss_340140->unk2D94 + i * 0x28)[0x26] = 0;
        *(void **)(lbl_2_bss_340140->unk2D94 + i * 0x28) = NULL;
        lbl_2_bss_340140->unk68[i * 0x90 + 0xA0] = 0;
    }
}

// .text:0x0008B418 size:0x130C mapped:0x806CA4AC
void fn_2_8B418(void) {
    lbl_2_bss_340140->unk3078 = 0x1D;
    lbl_2_bss_340140->unk2D94 = _OSAllocFromHeap(32, lbl_2_bss_340140->unk3078 * 0x28);
    lbl_2_bss_340140->unk68 = ActorObjectInitTable(lbl_2_bss_340140->unk3078);
    fn_2_8C80C(0, 0, 1, 0, 0);
    fn_2_8C80C(1, 1, 1, 0, 0);
    fn_2_8C80C(2, 2, 1, 0, 0);
    fn_2_8C80C(3, 3, 1, 0, 0);
    fn_2_8C80C(4, 4, 1, 0, 0);
    fn_2_8C80C(5, 5, 1, 0, 0);
    fn_2_8C80C(6, 6, 1, 0, 0);
    fn_2_8C80C(7, 7, 1, 0, 0);
    fn_2_8C80C(8, 8, 1, 0, 0);
    fn_2_8C80C(9, 9, 1, 0, 0);
    fn_2_8C80C(10, 10, 1, 0, 0);
    fn_2_8C80C(10, 11, 1, 0, 0);
    fn_2_8C80C(10, 12, 1, 0, 0);
    fn_2_8C80C(10, 13, 1, 0, 0);
    fn_2_8C80C(10, 14, 1, 0, 0);
    fn_2_8C80C(10, 15, 1, 0, 0);
    fn_2_8C80C(11, 16, 1, 0, 0);
    fn_2_8C80C(11, 17, 1, 0, 0);
    fn_2_8C80C(11, 18, 1, 0, 0);
    fn_2_8C80C(11, 19, 1, 0, 0);
    fn_2_8C80C(11, 20, 1, 0, 0);
    fn_2_8C80C(11, 21, 1, 0, 0);
    fn_2_8C80C(12, 22, 1, 0, 0);
    fn_2_8C80C(13, 23, 1, 0, 0);
    fn_2_8C80C(14, 24, 1, 0, 0);
    fn_2_8C80C(15, 25, 1, 0, 0);
    fn_2_8C80C(16, 26, 1, 0, 0);
    fn_2_8C80C(17, 27, 1, 0, 0);
    fn_2_8C80C(18, 28, 1, 0, 0);
}

// .text:0x0008B2C0 size:0x158 mapped:0x806CA354
void fn_2_8B2C0(void) {
    s32 i;
    u8 *base;

    lbl_2_bss_340140->unk3078 = 0;
    base = lbl_2_bss_340140->unk2D9C;
    lbl_2_bss_340140->slots[0].layout = base + ((u32 *)base)[0];
    lbl_2_bss_340140->slots[0].geometry = base + ((u32 *)base)[1];
    lbl_2_bss_340140->slots[0].texture = base + ((u32 *)base)[2];
    lbl_2_bss_340140->slots[1].layout = base + ((u32 *)base)[3];
    lbl_2_bss_340140->slots[1].geometry = base + ((u32 *)base)[4];
    lbl_2_bss_340140->slots[1].texture = base + ((u32 *)base)[5];
    lbl_2_bss_340140->slots[2].layout = base + ((u32 *)base)[6];
    lbl_2_bss_340140->slots[2].geometry = base + ((u32 *)base)[7];
    lbl_2_bss_340140->slots[2].texture = base + ((u32 *)base)[8];
    lbl_2_bss_340140->slots[3].layout = base + ((u32 *)base)[9];
    lbl_2_bss_340140->slots[3].geometry = base + ((u32 *)base)[10];
    lbl_2_bss_340140->slots[3].texture = base + ((u32 *)base)[11];
    for (i = 0; i < 4; i++) {
        void *layout = lbl_2_bss_340140->slots[i].layout;
        void *geometry = lbl_2_bss_340140->slots[i].geometry;
        void *texture = lbl_2_bss_340140->slots[i].texture;

        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, 0);
        haveActLayoutPointToGeoHeader(layout, geometry);
        convertTextureHeader(texture);
        UpdateTexturePalettePointers(geometry, texture);
    }
}

// .text:0x0008B158 size:0x168 mapped:0x806CA1EC
void fn_2_8B158(void) {
    s32 i;

    lbl_2_bss_340140->unk3078 = 4;
    lbl_2_bss_340140->unk2D94 = _OSAllocFromHeap(32, lbl_2_bss_340140->unk3078 * 0x28);
    lbl_2_bss_340140->unk68 = ActorObjectInitTable(lbl_2_bss_340140->unk3078);
    for (i = 0; i < lbl_2_bss_340140->unk3078; i++) {
        fn_2_8C80C(i, i, 1, 0, 0);
    }
}

// .text:0x0008B118 size:0x40 mapped:0x806CA1AC
void fn_2_8B118(f32 x) {
    if (x) {
        lbl_2_bss_340140->_307A = 3;
    } else {
        lbl_2_bss_340140->_307A = 0;
    }
}

// .text:0x0008AEE0 size:0x238 mapped:0x806C9F74
void fn_2_8AEE0(void) {
    fn_2_8ACE0();
    PSMTXCopy((MtxPtr)lbl_2_bss_1A81D4, (MtxPtr)(fn_80052768_getCamera(0) + 0x40));
    fn_2_190DC(lbl_2_bss_340140->unk68, fn_80052768_getCamera(0) + 0x40);
}

// .text:0x0008ACE0 size:0x200 mapped:0x806C9D74
void fn_2_8ACE0(void) {
    u8 *rec;
    s32 i;
    f32 tmp[3];
    f32 delta[3];

    for (i = 0; i < lbl_2_bss_340140->unk3078; i++) {
        rec = lbl_2_bss_340140->unk2D94 + i * 0x28;
        memcpy(tmp, rec + 4, 12);
        PSVECSubtract((Vec *)tmp, (Vec *)lbl_2_data_2FEE0, (Vec *)delta);
        delta[0] *= -1.0f;
        delta[2] *= -1.0f;
        if (delta[0] != 0.0f || delta[2] != 0.0f) {
            lbl_2_bss_B2B8 = fn_2_4A1E8(delta[2]);
        }
        memcpy(lbl_2_data_2FEE0, rec + 4, 12);
        if (tmp[0] != 0.0f) {
            *(f32 *)(rec + 4) = tmp[0] / 2;
        }
        if (tmp[1] != 0.0f) {
            *(f32 *)(rec + 8) = tmp[1] / 2;
        }
        if (tmp[2] != 0.0f) {
            *(f32 *)(rec + 0xC) = tmp[2] / 2;
        }
        lbl_2_data_2FED4[1] = *(f32 *)(rec + 0x14);
        CTRLSetTranslation((Control *)(lbl_2_bss_340140->unk68 + i * 0x90 + 0x44), tmp[0], tmp[1], tmp[2]);
        CTRLSetRotation((Control *)(lbl_2_bss_340140->unk68 + i * 0x90 + 0x44),
                        lbl_2_data_2FED4[0] * 57.2957763671875f,
                        lbl_2_data_2FED4[1] * 57.2957763671875f,
                        lbl_2_data_2FED4[2] * 57.2957763671875f);
        lbl_2_bss_340140->unk68[i * 0x90 + 0xA0] = lbl_2_bss_3401BC->unk50[i];
    }
}
