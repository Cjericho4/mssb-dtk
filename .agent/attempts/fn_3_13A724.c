// .text:0x0013A724 size:0x178 mapped:0x807797B8
typedef struct {
    f32 minRange, maxRange, minHeight, maxHeight, landingHeight;
} Rep3520ArcParameters;

typedef struct {
    s16 _pad0[2];
    s16 cooldown, minFrames, maxFrames;
} Rep3520ArcTiming;

extern Rep3520ArcParameters lbl_3_data_21A14;
extern Rep3520ArcTiming lbl_3_data_21A30;

static inline void initializeWallBallArc(void) {
    Vec delta;
    f32 radius;
    g_Minigame._6F4 = g_Minigame._6E8;
    g_Minigame._6F8 = g_Minigame._6EC;
    g_Minigame._6FC = g_Minigame._6F0;
    g_Minigame._728 = RandomInt_Game_Range(lbl_3_data_21A30.minFrames, lbl_3_data_21A30.maxFrames);
    radius = RandomF32_Game_Range(lbl_3_data_21A14.minRange, lbl_3_data_21A14.maxRange);
    delta.x = lbl_3_data_219AC.x - g_Minigame._6E8;
    delta.y = lbl_3_data_219AC.y - g_Minigame._6EC;
    delta.z = lbl_3_data_219AC.z - g_Minigame._6F0;
    {
        s16 angle;
        if (delta.x * delta.x + delta.z * delta.z > 0.0f) {
            angle = fn_3_9EE24(0x1000);
        } else {
            angle = fn_3_9EE24(0x1000);
        }
        fn_3_9F9C8(angle, &delta.x, &delta.z);
    }
    g_Minigame._70C = delta.x * radius + g_Minigame._6F4;
    g_Minigame._714 = delta.z * radius + g_Minigame._6FC;
    g_Minigame._710 = lbl_3_data_21A14.landingHeight;
    g_Minigame._700 = 0.5f * (g_Minigame._6F4 + g_Minigame._70C);
    g_Minigame._708 = 0.5f * (g_Minigame._6FC + g_Minigame._714);
    g_Minigame._704 = g_Minigame._6F8 + RandomF32_Game_Range(lbl_3_data_21A14.minHeight, lbl_3_data_21A14.maxHeight);
    g_Minigame._726 = 0;
}

void fn_3_13A724(void) {
    initializeWallBallArc();
}

// .text:0x0013A89C size:0x1DC mapped:0x80779930
void fn_3_150010(s32 arg);
void fn_3_14E988(s8 id);
void fn_800115C8(s8 id);

static inline void startWallBallArc(void) {
    if (g_Minigame.turnOverStatus == 0 && --g_Minigame._1D52 <= 0) {
        g_Minigame._6E8 = lbl_3_data_219AC.x;
        g_Minigame._6EC = lbl_3_data_219AC.y;
        g_Minigame._6F0 = lbl_3_data_219AC.z;
        g_Minigame._72B = 0;
        initializeWallBallArc();
        g_Minigame._72A = 1;
        g_Minigame._724 = 0;
        g_Minigame._1D52 = lbl_3_data_21A30.cooldown;
        fn_3_150010(4);
        fn_3_106EB0();
    }
}

void fn_3_13A89C(void) {
    startWallBallArc();
}

// .text:0x0013AA78 size:0x23C mapped:0x80779B0C
void fn_3_13AA78(void) {
    if (g_Minigame._72A != 0) {
        fn_3_13A0AC();
    } else {
        startWallBallArc();
    }
    if ((s8)g_Minigame._1D6D >= 0 && (--g_Minigame._1D56 < 0 || g_Minigame.turnOverStatus != 0)) {
        ((void (*)(u8))fn_3_14E988)(g_Minigame._1D6D);
        ((void (*)(u8))fn_800115C8)(g_Minigame._1D6D);
        *(s8*)&g_Minigame._1D6D = -1;
    }
}
