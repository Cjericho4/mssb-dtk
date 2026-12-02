/* Two aligned rows differ: retail copies the loop counter into the zero timer
 * (mr r31,r30). MWCC loads that zero separately (li r31,0). */
void fn_3_14E894(void) {
    u32 i = 0;
    s16 stopped = i;
    struct Struct_800339F0_Result* res;
    ListNode_14B9F0* node;

    s32 target;

    do {
        s8 idx = i;
        res = fn_800339F0(0, 0x1E);
        if (res != NULL) {
            node = res->listHead;
            target = idx + 1;
            do {
                if (node->field_0x4C == target) {
                    node->field_0x4A = stopped;
                }
                node = node->next;
            } while (node != NULL);
        }
        i++;
    } while (i < 4);
    pitchingMachinePitching(0x1E);
}
