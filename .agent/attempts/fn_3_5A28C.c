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

s32 calledWhenStartingMatch(void);
BOOL fn_80020218(void);
BOOL fn_80020278(s32 index);
BOOL fn_80069B68(void);

void fn_3_5A28C(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    switch (g_UnkSimulation_31AC0.assetLoadStep) {
    case 0:
        lbl_8037169C.matchStartVariant = calledWhenStartingMatch();
        g_UnkSimulation_31AC0.assetLoadStep++;
        /* fallthrough */
    case 1:
        lbl_3_common_bss_32724.matchStartVariantLoaded = 0;
        if (fn_80020218()) {
            if (fn_80020278(lbl_8037169C.matchStartVariant)) {
                lbl_3_common_bss_32724.matchStartVariantLoaded = 1;
                g_UnkSimulation_31AC0.assetLoadStep++;
            }
        } else {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 2:
        scene->loadingState = 0;
        fn_800216F8(1, fn_3_910AC);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 3:
        if (scene->loadingState != 0) {
            scene->loadingState = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 4: {
        s32 slot = lbl_800EF808.unk39A;
        s16 index = fn_800698F8(inMemRoster[slot / 9][slot % 9].stats.CharID);
        fn_800216F8(index + 5, fn_3_90F48);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    }
    case 5:
        if (scene->loadingState != 0) {
            if (lbl_800EF808.unk39A != 17) {
                lbl_800EF808.unk39A++;
                g_UnkSimulation_31AC0.assetLoadStep = 4;
            } else {
                lbl_800EF808.unk39A = 0;
                scene->loadingState = 0;
                g_UnkSimulation_31AC0.assetLoadStep++;
            }
        }
        break;
    case 6:
        fn_800216F8(g_d_GameSettings.StadiumID + 39, fn_3_90798);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 7:
        if (scene->loadingState != 0) {
            scene->loadingState = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 8:
        lbl_3_data_228.unk10 = 0;
        fn_800B0A5C_insertQueue(manageLoadingState, 0);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 9:
        if (lbl_3_data_228.unk10 != 0) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 10:
        if (fn_80035838(&lbl_3_data_3D80[0], 2)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 11:
        if (fn_80035838(&lbl_3_data_3D80[g_GameLogic.logo[0].ID / 4 + 17], 15)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 12:
        if (fn_80035838(&lbl_3_data_3D80[g_GameLogic.logo[1].ID / 4 + 17], 16)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 13:
        if (g_d_GameSettings.GameModeSelected == 4 && !fn_80069B68()) break;
        g_UnkSimulation_31AC0.assetLoadStep++;
        /* fallthrough */
    case 14:
        fn_8001CE74();
        fn_8001A3FC(0);
        g_UnkSimulation_31AC0.assetLoadStep = 17;
        break;
    case 17:
        lbl_3_common_bss_34C58._00 = (u32)ARAMTransfer(&lbl_3_data_3D60.fieldFiles[0], NULL, 0, NULL);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 18:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_3_906FC();
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    default:
        scene->aFunctionPointer = fn_3_5AE0C;
        break;
    }
}
