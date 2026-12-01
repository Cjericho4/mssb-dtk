/* The preview slot is 0xD4 bytes and each actor is 0x27C bytes. */
typedef struct MenusCaptainAnimSlot {
    u8 _pad0[0xCD];
    u8 flags;
    u8 _padCE;
    s8 character;
    s8 active;
    s8 previous;
    u8 _padD2[2];
} MenusCaptainAnimSlot;
typedef struct MenusCaptainAnimBank {
    u8 _pad0[0x140];
    MenusCaptainAnimSlot slots[4];
} MenusCaptainAnimBank;

static inline void updateCaptainSlot(u8 index, s8 character, s8 active, AnimationStruct* animation) {
    if (((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].active == -1) {
        ((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].character = character;
        ((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].previous = ((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].active;
        ((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].active = active;
        ((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index].flags = animation->_pad264[1];
    }
}

void fn_2_16F0C(u8 index) {
    MenusCaptainAnimSlot* slot;
    AnimationStruct* animation = &g_hugeAnimStruct.fielderStructs[index];
    s8 character = g_hugeAnimStruct.fielderStructs[index].unk252;
    s8 active = g_hugeAnimStruct.fielderStructs[index].unk254;
    updateCaptainSlot(index, character, active, animation);
    animation->_unknown30 = &((MenusCaptainAnimBank*)&g_hugeAnimStruct)->slots[index];
}
