#include "Unknown/gap_80025DDC.h"

// .text:0x80025DDC size:0x110
/* Relocate the extra animation archive embedded in a character model. */
void fn_80025DDC(ItemAnimationArchive* archive) {
    ItemKeyRecord* record;
    ItemKeyGroup* group;
    s32 i, j, k;
    archive->owner = NULL;
    if (archive->channels != NULL)
        archive->channels = (ItemAnimationChannel*)((u8*)archive + (u32)archive->channels);
    if (archive->groups != NULL)
        archive->groups = (ItemKeyGroup*)((u8*)archive + (u32)archive->groups);
    if (archive->groups != NULL) {
        for (i = 0; i < archive->groupCount; ++i) {
            group = &archive->groups[i];
            group->records = (ItemKeyRecord*)((u8*)archive + (u32)group->records);
            record = group->records;
            for (j = 0; j < group->recordCount; ++j) {
                record->data = (u8*)archive + (u32)record->data;
                for (k = 0; k < group->columns; ++k) {
                    record->offsets[k] = (u8*)archive + (u32)record->offsets[k];
                }
                record = (ItemKeyRecord*)((u8*)record + group->recordSize);
            }
        }
    }
    if (archive->channels != NULL) {
        for (i = 0; i < archive->channelCount; ++i) {
            archive->channels[i].data = (u8*)archive + (u32)archive->channels[i].data;
        }
    }
}

// .text:0x80025EEC size:0x110
extern ItemTrackDescriptor lbl_803CB7F0;
static inline void resetItemPlayback(ItemPlaybackState* state) {
    if (state) {
        state->frame = 0.0f;
        state->rate = 0.5f;
        state->playing = 1;
        state->cursor = 0;
        state->tick = 0;
        state->previous = -1;
        state->dirty = 1;
        state->callback = NULL;
    }
}
static inline void repeatItemPlayback(ItemPlaybackState* state) {
    if (state) state->repeat = 3;
}
static inline void modeItemPlayback(ItemPlaybackState* state) {
    if (state) state->mode = 3;
}
static inline void selectItemTrack(ItemPlaybackState* state, ItemAnimationSelector* selector, s32 selected) {
    if (state->active = selected > -1) {
        ItemAnimationTrack* track = selector->tracks[selected];
        state->cursor = 0;
        state->count = track->count;
        state->stride = track->stride;
        state->data = track->data;
    } else {
        state->track = lbl_803CB7F0;
    }
}
void fn_80025EEC(ItemAnimationSelector* selector, s32 category, s32 animation) {
    s8 selected;
    ItemPlaybackState* state = &selector->playback;
    selected = selector->categories[category][animation];
    if (selector->selected != -128 && selected == selector->selected) return;
    selectItemTrack(state, selector, selected);
    resetItemPlayback(state);
    repeatItemPlayback(state);
    modeItemPlayback(state);
    selector->selected = selected;
}

// .text:0x80025FFC size:0x134
/* Bind the selected sub-item's script and make its animation tracks and categories addressable. */
void fn_80025FFC(struct ItemAnimationArchive* archive, ItemAnimationSelector* selector) {
    u32 i;
    ItemPlaybackState* state;
    if (archive == NULL || selector == NULL) return;
    if (selector->model == NULL) return;
    selector->playback.archive = archive;
    selector->model->tracks = (ItemAnimationTrack**)((u8*)selector->model + (u32)selector->model->tracks);
    selector->model->categories = (s8**)((u8*)selector->model + (u32)selector->model->categories);
    selector->tracks = selector->model->tracks;
    for (i = 0; i < selector->model->trackCount; ++i) {
        selector->tracks[i] = (ItemAnimationTrack*)((u8*)selector->model + (u32)selector->tracks[i]);
    }
    selector->categoryTable = selector->model->categories;
    for (i = 0; i < selector->model->categoryCount; ++i) {
        selector->categoryTable[i] = (s8*)((u8*)selector->model + (u32)selector->categoryTable[i]);
        selector->categories[i] = selector->categoryTable[i];
    }
    state = &selector->playback;
    resetItemPlayback(state);
    state->track = lbl_803CB7F0;
    selector->selected = -128;
    selector->enabled = 1;
}

// .text:0x80026130 size:0x4
void fn_80026130(void) {
    return;
}

// .text:0x80026134 size:0x2C8
void fn_80026134(void) {
    return;
}

// .text:0x800263FC size:0x59C
void fn_800263FC(void) {
    return;
}

// .text:0x80026998 size:0x4C0
void fn_80026998(void) {
    return;
}

// .text:0x80026E58 size:0x4A8
void fn_80026E58(void) {
    return;
}

// .text:0x80027300 size:0x374
void fn_80027300(void) {
    return;
}

// .text:0x80027674 size:0x2A4
void fn_80027674(void) {
    return;
}
