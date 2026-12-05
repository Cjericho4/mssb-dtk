#ifndef __GAME_rep_3520_H_
#define __GAME_rep_3520_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/vec.h"

typedef struct UnknownObj_134908 {
    u8 _pad0[4];
    s16 value;
} UnknownObj_134908;

typedef struct {
    s16 val;
    s16 _2;
} StarDashTimingEntry;
extern StarDashTimingEntry lbl_3_data_21A3C[2];
extern s16 lbl_3_data_21A44;

typedef struct Rep3520Ball {
    Vec pos;            /* 0x00 */
    Vec vel;            /* 0x0C */
    Vec rot;            /* 0x18 */
    Vec rotVel;         /* 0x24 */
    u8 _pad30[0x8];
    s16 timer38;        /* 0x38 */
    s16 frames3A;       /* 0x3A */
    s8 slot3C;          /* 0x3C index into g_Minigame._1D78 */
    u8 state3D;         /* 0x3D */
    u8 flag3E;          /* 0x3E */
    u8 count3F;         /* 0x3F */
} Rep3520Ball;

extern f32 lbl_3_data_21A64[9];
extern s16 lbl_3_data_21A90[][4][2];

void fn_3_132EDC(s32 arg0, s32* stage, s32* coord, s32* map, u8* numTexGens, u8* numStages);
void fn_3_1330E4(void);
void fn_3_133200(void);
void fn_3_133320(void);
void fn_3_13334C(void);
BOOL fn_3_1344BC(s32 a, s32 b);
s16 fn_3_1345AC(s16 a, s16 b, s32 idx);
void fn_3_134658(void);
s32 fn_3_134908(UnknownObj_134908* a, UnknownObj_134908* b);
s32 fn_3_134918(f32* a, f32* b);
void fn_3_13493C(void);
BOOL fn_3_134C80(u32 playerIdx, u32 a, u32 b, f32 x, f32 z);
BOOL fn_3_134D4C(f32 ax, f32 az, f32 radius, f32 bx, f32 bz, f32 px, f32 pz);
void fn_3_1350BC(void);
s32 fn_3_1354BC(s32 idx, f32 f1, f32 f2);
s32 fn_3_135520(f32 x, f32 z, f32 limit);
void fn_3_135600(f32 x, f32 z, f32 *outX, f32 *outZ);
s32 fn_3_13564C(f32 val1, f32 val2);
typedef struct {
    f32 field_0x0;
    u8 _pad[0xD];
    u8 field_0x11;
} Struct_135698_Item;

s32 fn_3_135698(Struct_135698_Item* a, Struct_135698_Item* b);
void fn_3_1356F8(void);
void fn_3_1357A4(Vec* out, Vec* dir);
void fn_3_13583C(Vec* pos);
void fn_3_135924(void);
void fn_3_135A64(void);
void fn_3_135C18(void);
/* Wall-ball beam timing: sweep length in frames and the number of beam objects per beam. */
typedef struct {
    /* 0x00 */ s16 sweepFrames;
    /* 0x02 */ s16 objectsPerBeam;
} Rep3520BeamCounts;
extern Rep3520BeamCounts lbl_3_data_21A60;

/* Wall-ball beam radii from the arena centre. */
typedef struct {
    /* 0x00 */ f32 innerRadius;
    /* 0x04 */ f32 outerRadius;
    /* 0x08 */ f32 unk_0x08;
} Rep3520BeamRadii;
extern Rep3520BeamRadii lbl_3_data_21A54;
extern s16 lbl_3_data_21B8C[4];
void fn_3_135E38(void);
void fn_3_135E98(void);
void fn_3_135F4C(void);
void fn_3_135FF4(void);
void fn_3_136048(void);
void fn_3_1360BC(s32 player);
void fn_3_136220(void);
void fn_3_13688C(f32* pos);
typedef struct Rep3520Obj136CF4 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec vel;
    /* 0x18 */ u8 _pad18[0x1C - 0x18];
    /* 0x1C */ s16 timer;
    /* 0x1E */ u8 state;
} Rep3520Obj136CF4;

void fn_3_136CF4(Rep3520Obj136CF4* obj);
void fn_3_136EA4(void);
struct CameraView;
void fn_3_1370A0(struct CameraView* camera);
void fn_3_1371E8(void);
void fn_3_137224(Vec* center);
void fn_3_1373E0(void);
void fn_3_1379A0(void);
u8 fn_3_137B10(Rep3520Ball* ball);
void fn_3_137CF8(Rep3520Ball* ball);
void fn_3_137DE4(Rep3520Ball* ball);
void fn_3_137F14(Rep3520Ball* ball);
void fn_3_13802C(Rep3520Ball* ball);
void fn_3_1382E0(Rep3520Ball* ball);
typedef struct {
    u8 _pad0[0x38];
    s16 maxCount;   /* 0x38 */
    s16 count;      /* 0x3A */
    u8 _pad1[2];
    u8 flag;        /* 0x3E */
} CounterObj_138448;
void fn_3_138448(CounterObj_138448 *arg0);
void fn_3_1384B4(CounterObj_138448 *arg0);
void fn_3_138AA4(void);
void fn_3_1391C0(void);
void fn_3_139700(void);
void fn_3_13974C(void);
void fn_3_139808(void);
void fn_3_139CA0(void);
void fn_3_139F84(void);
void fn_3_13A048(s32 destIdx, s32 srcIdx);
void fn_3_13A0AC(void);
void fn_3_13A724(void);
void fn_3_13A89C(void);
void fn_3_13AA78(void);
void fn_3_13ACB4(WallBallMovingWall* wall);
void fn_3_13ADC0(VecXYZ* dst, VecXYZ* a, VecXYZ* b);
void fn_3_13AE1C(void);
void fn_3_13AFE4(void);
void fn_3_13B284(void);
void fn_3_13B9C4(void);
void fn_3_13BB30(void);
void fn_3_13BBF4(void);
void fn_3_13BCB8(void);
void fn_3_13C464(void);
void fn_3_13C468(void);

extern s16 lbl_3_bss_B702;
extern s16 lbl_3_data_21AF0;
// No local headers needed.
#endif // !__GAME_rep_3520_H_
