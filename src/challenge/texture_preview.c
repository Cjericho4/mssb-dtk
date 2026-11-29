#include "challenge/gap_1538.h"
#include "challenge/challenge.h"

/* gap_8000B9C8.h declares fn_800A7D4C with a conflicting table view.
   Keep the texture conversion signature identical to its owning header. */
typedef struct Gap8000B9C8Texture Gap8000B9C8Texture;
void convertTextureHeader(Gap8000B9C8Texture* texture);
typedef struct ChallengeTextureFile {
    u32 textureOffset;
} ChallengeTextureFile;
/* Partial scene view for the loading callback's file and texture fields. */
typedef struct ChallengeTextureScene {
    void (*callback)(void);
    u8 _pad4[0x10];
    ChallengeTextureFile* file;
    union {
        Gap8000B9C8Texture* texture;
        ChallengeQuadArchive* archive;
    };
} ChallengeTextureScene;


CompressedDiskRead lbl_1_data_0[7] = {
    {0x0000040B, 0x40022EF0, 0x07684800, 0x00016B18},
    {0x0000040B, 0x40020260, 0x0769B800, 0x00012864},
    {0x0000040B, 0x4002FDC0, 0x076AE800, 0x000207F8},
    {0x0000040B, 0x40024E2C, 0x076CF000, 0x000159AC},
    {0x0000040B, 0x4001CB88, 0x076E5000, 0x0000EE60},
    {0x0000040B, 0x40035BD0, 0x076F4000, 0x000257FC},
    {0x0000040B, 0x400397CC, 0x07719800, 0x00023FF4},
};
static ChallengeTextureQuad textureQuads[2] = {
    {{0, fn_1_1240}, NULL, 0, 0, {0, 0, 0, 0}},
    {{0, fn_1_1240}, NULL, 0, 0, {0, 0, 0, 0}},
};
static u32 textureQuadMode = 2;
static GXColor textureQuadColor = {255, 255, 255, 255};
extern u32 lbl_1_bss_0;

// .text:0x00001538 size:0x94
/* Queue a texture preview and fill its draw parameters for the current buffer. */
#pragma pool_data on
void fn_1_1538(void) {
    ChallengeTextureScene* scene = (ChallengeTextureScene*)lbl_803CC1B8;
    fn_800A7D4C(0, &textureQuads[lbl_803CBBC0].node);
    textureQuads[lbl_803CBBC0].archive = scene->archive;
    textureQuads[lbl_803CBBC0].texture = lbl_1_bss_0;
    textureQuads[lbl_803CBBC0].mode = textureQuadMode;
    textureQuads[lbl_803CBBC0].color = textureQuadColor;
}
#pragma pool_data reset

// .text:0x000015CC size:0x68
// Relocate the loaded challenge texture and advance its scene callback.
void fn_1_15CC(void) {
    ChallengeTextureScene* scene = (ChallengeTextureScene*)lbl_803CC1B8;
    if (lbl_803C6CF8.allowLoad == 1) {
        scene->texture = (Gap8000B9C8Texture*)((u8*)scene->file + scene->file->textureOffset);
        convertTextureHeader(scene->texture);
        ((ChallengeTextureScene*)lbl_803CC1B8)->callback = fn_1_1538;
    }
}

// .text:0x00001634 size:0x6C
void fn_1_1634(void) {
    if (lbl_803C6CF8.allowLoad == 1) {
        lbl_803CC1B8->unk14 = ARAMTransfer(&lbl_1_data_0[3], 0, 0, 0);
        lbl_803CC1B8->aFunctionPointer = fn_1_15CC;
    }
}
