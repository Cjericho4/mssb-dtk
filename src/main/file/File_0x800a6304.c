#include "main/file/File_0x800a6304.h"

lbl_803C6780_struct lbl_803C6780;

void fn_800A6304(void)
{
    if (lbl_803C6780.count2 != 0)
    {
        lbl_803C6780.tempValue += lbl_803C6780.values2[lbl_803C6780.count2]._04;
        lbl_803C6780.values2[lbl_803C6780.count2--]._04 = lbl_803C6780.values2[lbl_803C6780.count2]._00 = 0;
    }
}

u32 fn_800A6354(u32 param_1)
{
    u32 new_val;
    u32 base;

    param_1 = ALIGN_NEXT(param_1, 32);
    base = lbl_803C6780.values2[lbl_803C6780.count2]._00;
    lbl_803C6780.count2++;

    new_val = lbl_803C6780.values2[lbl_803C6780.count2]._00 = base - param_1;
    lbl_803C6780.values2[lbl_803C6780.count2]._04 = param_1;

    lbl_803C6780.tempValue = new_val - (lbl_803C6780.values1[lbl_803C6780.count1]._00 + lbl_803C6780.values1[lbl_803C6780.count1]._04);

    return lbl_803C6780.values2[lbl_803C6780.count2]._00;
}

void fn_800A63C8(void)
{
    if (lbl_803C6780.count1 != 0)
    {
        lbl_803C6780.tempValue += lbl_803C6780.values1[lbl_803C6780.count1]._04;

        lbl_803C6780.values1[lbl_803C6780.count1--]._04 = lbl_803C6780.values1[lbl_803C6780.count1]._00 = 0;
    }
}

u32 fn_800A6418(u32 param_1)
{
    u32 new_val;
    u32 base;

    param_1 = ALIGN_NEXT(param_1, 32);
    base = lbl_803C6780.values1[lbl_803C6780.count1]._00;
    new_val = base + lbl_803C6780.values1[lbl_803C6780.count1++]._04;

    lbl_803C6780.values1[lbl_803C6780.count1]._00 = new_val;
    lbl_803C6780.values1[lbl_803C6780.count1]._04 = param_1;

    lbl_803C6780.tempValue = lbl_803C6780.values2[lbl_803C6780.count2]._00 - (new_val + param_1);

    return lbl_803C6780.values1[lbl_803C6780.count1]._00;
}

void fn_800A648C()
{
    memset(&lbl_803C6780, 0, sizeof(lbl_803C6780));
    lbl_803C6780.values1[0]._00 = 0x00804000;
    lbl_803C6780.values2[0]._00 = 0x01000000;
    lbl_803C6780.tempValue = 0x7fc000;
}
