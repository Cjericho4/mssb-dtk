#include "challenge/rep_0138.h"

/* The preview archive stores each material as a byte offset from the block header. */
static inline ChallengeMaterial* relocatePreviewMaterial(ChallengeMaterialBlock* block, u32 offset) {
    return (ChallengeMaterial*)(offset + (u32)block);
}

// .text:0x00004DD8 size:0xC0
/* Publish the preview material table and resolve its file-relative entries in place. */
void fn_1_4DD8(ChallengeMaterialBlock* block) {
    ChallengeMaterialRef* entry;
    s32 index;
    s32 lastIndex = lbl_1_common_bss_472B4.lastMaterialIndex = block->lastIndex;
    entry = lbl_1_common_bss_472B4.materials = block->entries;
    for (index = 0; index <= lastIndex; index++, entry++) {
        entry->material = relocatePreviewMaterial(block, entry->offset);
    }
}
