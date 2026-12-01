/* Nine register-only differences in the stage-3 countdown comparison.
 * Include game/gap_5985C.h. fn_3_A9354 takes (s32 fielderIdx, s32 arg1). */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 angle;
} BodyCheckDirection;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 duration;
    u8 contactFrame;
} BodyCheckTiming;

extern BodyCheckDirection lbl_3_data_4860[4];
extern f32 lbl_3_data_4878[2];
extern s16 lbl_3_data_4880;
extern BodyCheckTiming lbl_3_data_7E34[54];

void fn_3_A96FC(s32 fielderIdx) {
    Fielder* fielder = &g_Fielders[fielderIdx];
    InMemRunnerType* runner = &g_Runners[fielder->unk213];
    f32 dx;
    f32 dz;

    if (fielder->unk212 == 0) {
        fielder->unk212 = 1;
        g_FieldingLogic.bodyCheckStageCountdown = runner->actionFrames_countDown - 1;
    } else if (fielder->unk212 == 1) {
        if (--g_FieldingLogic.bodyCheckStageCountdown <= 0) {
            if (fielder->unk211 == 1) {
                fielder->unk212 = 2;
                g_FieldingLogic.bodyCheckStageCountdown = lbl_3_data_4880;
            } else {
                fielder->unk212 = 3;
                g_FieldingLogic.bodyCheckStageCountdown = lbl_3_data_7E34[fielder->unk_0x17A].duration;
                fielder->unk174 = lbl_3_data_4878[0];
                fielder->unk1C2 = lbl_3_data_4860[(s8)fielder->_pad1F6[1]].angle;
            }
        }
    } else {
        --g_FieldingLogic.bodyCheckStageCountdown;
        if (g_FieldingLogic.bodyCheckStageCountdown ==
                lbl_3_data_7E34[fielder->unk_0x17A].duration - lbl_3_data_7E34[fielder->unk_0x17A].contactFrame && fielder->unk212 == 3) {
            fn_3_A9354(fielderIdx, 0);
            g_FieldingLogic.unk_13B = 1;
            g_FieldingLogic.unk111 = 0;
        }
        if (fielder->unk212 == 3) {
            fn_3_9F9C8(fielder->unk1C2, &dx, &dz);
            fielder->unk174 *= lbl_3_data_4878[1];
            fielder->unk30 = dx * fielder->unk174;
            fielder->unk34 = dz * fielder->unk174;
            fielder->unk50 = fielder->unk174;
            fielder->pos[0] += fielder->unk30;
            fielder->pos[2] += fielder->unk34;
        }
        if (g_FieldingLogic.bodyCheckStageCountdown <= 0) {
            if (fielder->unk212 == 3) {
                fn_3_5985C(fielderIdx, 9);
                g_FieldingLogic.unkD0[fielder->unk18C] = -1;
                g_FieldingLogic.unk101[fielder->unk18C] = 0;
                fielder->unk18C = -1;
                fielder->unk1D7 = 0;
                if (g_Ball.fielderWBallIndex == -1) {
                    g_FieldingLogic.unk_13B = 1;
                }
            }
            fielder->unk212 = 0;
            fielder->unk211 = 0;
        }
    }
}
