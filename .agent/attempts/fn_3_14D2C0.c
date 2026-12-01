/* rep_3880.h requires fn_3_14D2C0(ListNode_14B9F0* node).
 * Single remaining addressing difference: | clrrwi r4, r4, 2
 */
typedef struct Rep3880ActorBones {
    u8 _pad0[0x18];
    AnimObjMtxHolder** bones;
} Rep3880ActorBones;

static inline Rep3880ActorBones* barrelEffectActor(s32 slot) {
    u32 word = (slot * sizeof(HugeAnimEntry68) + 0x34) / sizeof(void*);
    return ((Rep3880ActorBones**)g_hugeAnimStruct.entries_68)[word];
}

void fn_3_14D2C0(ListNode_14B9F0* node) {
    AnimObjMtxHolder* bone = barrelEffectActor(node->field_0x45 + 16)->bones[node->unk46];
    node->offset.x = bone->mtxEC[0][3];
    node->offset.y = bone->mtxEC[1][3];
    node->offset.z = bone->mtxEC[2][3];
}
