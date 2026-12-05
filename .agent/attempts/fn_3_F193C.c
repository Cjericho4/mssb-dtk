/* fn_3_F193C NONMATCHING (sta_c5.c), 22 differing lines of 338 (2026-12-05, fable-2).
 * Appended to the unit source this compiles as is (batch candidate, v0 is the function).
 * Remaining, both in the collision branch of state 1:
 *  1. Sound inline: target has the g_d_GameSettings pointer in r31 and the stadium in r28; here r28 / r31.
 *  2. Inlined fn_3_F22FC: target computes the fielder pointer (mulli r4; lis; addi r5 = &dir; add r27) before
 *     `addi r4, r29, 0xa0`; here the standalone order (mulli; addi r4; add).
 * Tried: 12 declaration orders, the hit branch / emitter stop / fielder check as nested inlines, explicit
 * settings-pointer sound inlines, s32 stadium, a bss-pointer or macro-base turnFielder, a Fielder* local, s8 idx.
 * Structure: switch ((u8)obj->unkC1): 0 = follow the angle pointed to by obj+0xBC (fn_3_F3A5C inline with the
 * object's own position), 1 = walk the path (fn_3_F2938) and test the segment with checkCollision (hit 2 or 5:
 * stop emitter, sound 3, fn_3_F3A04's empty loop, fn_3_F18A4's anim swap; else bump the fielder found by
 * fn_3_F2448 through fn_3_F22FC), 2 = when the anim ends reset through resetPlacedObj.
 * Needs: fn_3_F2938 typed (StaC5PlacedObj*); StaC5PlacedObj +0xBC as `f32*` for this kind of object (union with
 * unkBC); StaC5Bss_AEE0 +0x338 (lbl_3_bss_B218); the byte-pointer inlines below above the function.
 */
#define F2938(o) ((void (*)(StaC5PlacedObj*))fn_3_F2938)(o)
typedef struct BssS { u8 _pad0[0x338]; u8 unk338; u8 unk339; u8 unk33A; u8 unk33B; u8 unk33C; } BssS;
static inline void turnFielderX(StaC5PlacedObj* obj, s32 fielderIdx, u8* first, u8* num) {
    Vec dir;
    StadiumObjectElem* elem;
    u32 i;
    s32 idx;

    idx = (s8)fielderIdx;
    PSVECSubtract((Vec*)g_Fielders[idx].pos, (Vec*)&obj->pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    fn_3_253A4(idx, fn_3_9FB8C(dir.x, dir.z));
    fn_800527C4((Vec*)&obj->pos);
    for (i = 0; i < *num; i++) {
        elem = &lbl_3_common_bss_350E4[0].src[*first + i];
        if (elem->unkC6 == 3 && (s8)elem->unkC1 == (s8)fielderIdx) {
            elem->unkB8 = 0.017453292f * (-elem->unkAC_f32 - 180.0f);
            elem->unkC6 = 4;
            elem->unk_0xBC = 0.5f;
            g_Fielders[idx].unk_0x217--;
        }
    }
}
static inline void swapAnimX(StaC5PlacedObj* obj, u8* animIdx) {
    ActorAnimState* state = &g_hugeAnimStruct.animTable->entries[*animIdx].anim;
    obj->animState = state;
    state->time = 0.0f;
    state->setTime = 1;
    fn_800B4CA0(state->actor, state->time);
    obj->rotY += 180.0;
    AnimateActorBones(state->actor);
}
static inline void emptyLoopX(OuterStruct_F13F8* arg0) {
    u32 i;
    for (i = 0; i < (u32)arg0->unk74->unk0->unk6; i++) {
    }
}
void v0(StaC5PlacedObj* obj);
void v0(StaC5PlacedObj* obj) {
    BssS* bss = (BssS*)&lbl_3_bss_AEE0;
    ActorAnimState* state = obj->animState;
    VecSrcDst seg;
    CollisionStruct hitInfo;
    s32 fielder;
    u32 hit;

    switch ((u8)obj->unkC1) {
    case 0:
        fn_3_F3A5C_inline(obj, obj->pos.x, obj->pos.y, obj->pos.z, **(f32**)&obj->unkBC);
        break;
    case 1:
        if (!obj->flag90_7) {
            obj->flag90_7 = 1;
        }
        memcpy(&seg.src, &obj->pos, sizeof(Vec));
        seg.src.y *= -1.0f;
        F2938(obj);
        memcpy(&seg.dst, &obj->pos, sizeof(Vec));
        seg.dst.y *= -1.0f;
        AnimateActorBones(state->actor);
        hit = checkCollision(&seg, &hitInfo, 0, 0) & 0xF;
        if (hit == 2 || hit == 5) {
            obj->unkC1 = 2;
            fn_3_8B890(lbl_3_data_1B820.emitter0);
            lbl_3_data_1B820.emitter0 = -1;
            playStadiumSound(3);
            emptyLoopX((OuterStruct_F13F8*)obj);
            swapAnimX(obj, &bss->unk338);
        } else if (g_GameLogic.gameStatus == 2) {
            fielder = fn_3_F2448(obj);
            if ((s8)fielder > -1) {
                turnFielderX(obj, fielder, &bss->unk33B, &bss->unk33C);
            }
        }
        break;
    case 2:
        if (!((f32 (*)(GameActor*))fn_800B4A94)(state->actor)) {
            resetPlacedObj(obj, &bss->unk339);
        } else {
            AnimateActorBones(state->actor);
        }
        break;
    }
}
