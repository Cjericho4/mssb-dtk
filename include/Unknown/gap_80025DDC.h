#ifndef __UNKNOWN_gap_80025DDC_H_
#define __UNKNOWN_gap_80025DDC_H_

#include "mssbTypes.h"
#include "game/particleParams.h"
#include "Unknown/particlePool.h"

typedef struct ItemKeyRecord {
    u8 _pad0[8];
    u8* data;
    u8* offsets[1];
} ItemKeyRecord;
typedef struct ItemKeyGroup {
    u16 columns;
    u16 recordCount;
    u32 recordSize;
    ItemKeyRecord* records;
} ItemKeyGroup;
typedef struct ItemAnimationChannel {
    u8 _pad0[0xC];
    u8* data;
} ItemAnimationChannel;
typedef struct ItemAnimationArchive {
    u16 unk0, groupCount, channelCount;
    u8 _pad6[2];
    ItemKeyGroup* groups;
    ItemAnimationChannel* channels;
    void* owner;
} ItemAnimationArchive;
void fn_80025DDC(ItemAnimationArchive* archive);
typedef struct ItemAnimationTrack {
    u16 count;
    u16 stride;
    u8 data[1];
} ItemAnimationTrack;
typedef struct ItemTrackDescriptor { u16 count; u16 stride; u8* data; } ItemTrackDescriptor;
typedef struct ItemPlaybackState {
    f32 frame;
    f32 rate;
    u16 playing;
    u16 cursor;
    u16 tick;
    s16 previous;
    u8 dirty;
    u8 active : 1;
    u8 repeat : 2;
    u8 mode : 2;
    u8 reserved : 3;
    u16 _pad12;
    void* callback;
    union {
        struct { u16 count; u16 stride; u8* data; };
        ItemTrackDescriptor track;
    };
    struct ItemAnimationArchive* archive;
} ItemPlaybackState;
typedef struct ItemModelAnimationFile {
    u32 trackCount;
    ItemAnimationTrack** tracks;
    s8** categories;
    u32 categoryCount;
} ItemModelAnimationFile;
typedef struct ItemAnimationSelector {
    ItemModelAnimationFile* model;
    ItemAnimationTrack** tracks;
    s8** categoryTable;
    ItemPlaybackState playback;
    s8* categories[10];
    s8 selected;
    u8 enabled;
} ItemAnimationSelector;
void fn_80025EEC(ItemAnimationSelector* selector, s32 category, s32 animation);
void fn_80025FFC(struct ItemAnimationArchive* archive, ItemAnimationSelector* selector);
typedef struct RadialParticleSettings {
    void* texture;
    s32 textureIndex, count, speed, minLife, maxLife, minPhase, maxPhase;
    s32 minScale, maxScale, minRate, maxRate, style, step, limit;
    u32 color;
} RadialParticleSettings;
typedef struct RadialParticleGroup {
    Gap80032038Obj pool;
    void* userData;
    f32 scale;
    s16 textureIndex;
    u8 _pad22[0x60 - 0x22];
} RadialParticleGroup;
typedef struct RadialParticle {
    struct RadialParticle* next;
    Gap80032038Vec pos;
    f32 scale, rate, speed;
    u32 color;
    s16 life, initialLife, phase, step, limit;
    u8 style;
} RadialParticle;
void fn_80026130(void);
struct Vec;
void fn_80026134(s32 slot, struct Vec* target);
void fn_800263FC(void);
void fn_80026998(struct ParticleSpawnParams* params);
void fn_80026E58(void);
void fn_80027300(RadialParticleGroup* group, Gap80032038Vec* origin, void* userData, RadialParticleSettings* config, f32 radius);
void fn_80027674(Gap80032038Vec* origin, void* userData, RadialParticleSettings* config, u8 id, f32 radius);

#endif // !__UNKNOWN_gap_80025DDC_H_
