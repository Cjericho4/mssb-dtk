/* Retail addresses the field files, UI table and trailing effects through one base. */
typedef struct {
    CompressedDiskRead fieldFiles[2];
    CompressedDiskRead resources[62];
    CompressedDiskRead fieldEffects[5];
} GameAssetSet5985C;
extern GameAssetSet5985C lbl_3_data_3D60;

typedef struct {
    u8 _pad0[0x7B0];
    void* fieldArchive;
} GameArchiveState5985C;
extern GameArchiveState5985C lbl_80366B18;
BOOL fn_3_11D6A0(void);
void fn_3_106DFC(void);
s32 fn_3_106E50(void);
s32 fn_3_BF878(void);
void fn_8001CE74(void);
void fn_8001A25C(void);
void fn_800111B4(void* archive);
s32 fn_80035838(CompressedDiskRead* entry, s32 slot);

extern CompressedDiskRead lbl_3_data_3D80[];
extern CompressedDiskRead lbl_3_data_3D70;
void fn_8001A3FC(s32 mode);
void fn_80019A60(void);

void fn_3_59F40(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    GameAssetSet5985C* assets = &lbl_3_data_3D60;

    switch (g_UnkSimulation_31AC0.assetLoadStep) {
    case 0:
        scene->loadingState = 0;
        lbl_3_common_bss_32724.unkD8 = 0;
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 1:
        if (g_d_GameSettings.GameModeSelected == 6) {
            fn_800216F8(0x2D, fn_3_90798);
        } else {
            fn_800216F8(0x2E, fn_3_90764);
        }
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 2:
        if (scene->loadingState != 0) {
            scene->loadingState = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 3:
        lbl_3_common_bss_34C58._00 = (u32)ARAMTransfer(&assets->fieldFiles[0], NULL, 0, NULL);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 4:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_3_906FC();
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 5:
        fn_8001CE74();
        g_hugeAnimStruct.field192_0x2d7d = 0;
        fn_8001A25C();
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 6:
        if (g_hugeAnimStruct.field192_0x2d7d != 0) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 7:
        if (fn_3_BF878()) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 8:
        if (lbl_3_common_bss_35154.unk_3b0 == 0) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 9:
        if (fn_3_11D6A0()) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 10:
        fn_3_106E50();
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 11:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_3_106DFC();
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 12:
        lbl_80366B18.fieldArchive = ARAMTransfer(&assets->fieldEffects[2], NULL, 1, NULL);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 13:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_800111B4(lbl_80366B18.fieldArchive);
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 14:
        if (fn_80035838(&assets->resources[0], 2)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 15:
        if (fn_80035838(&assets->resources[3], 3)) {
            if (g_d_GameSettings.GameModeSelected == 6) {
                g_UnkSimulation_31AC0.assetLoadStep = 16;
            } else {
                g_UnkSimulation_31AC0.assetLoadStep = 17;
            }
        }
        break;
    case 16:
        if (fn_80035838(&assets->resources[4], 0xE)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 17:
        if (fn_80035838(&assets->resources[5], 0x14)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 18:
        scene->aFunctionPointer = fn_3_5AE0C;
        break;
    }
}
