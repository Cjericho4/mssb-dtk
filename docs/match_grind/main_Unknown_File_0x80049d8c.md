# main/Unknown/File_0x80049d8c  (.text 33.04%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| gameSettingsLeftRightPressed | pending | 33.04 | our code is about half the target size (476 vs 880). The draft merged four target blocks into shared flag-driven code. Write the four blocks out in target order |

## gameSettingsLeftRightPressed
dead ends:
- Split into static inline helpers gameSettingsModeStep and gameSettingsSlotStep, each with a switch over value: 31.55 -> 23.13, reverted.
worked:
- Direct decode of the asm: gs byte-array offsets, value-indexed slot at gs+value, mode table at gs+(idx<<2)+0x45: 31.55.
next: write the four blocks (left and right, each with and without mode) in target order. The target's compare trees run cmpwi 2/beq, bge, then cmpwi 0/beq, bge. Each no-mode block (dec at E00, inc at F84) carries its own copy of the limit computation and tail.

## Open questions
- The header include/Unknown/File_0x80049d8c.h prototype changed from (void) to (int direction, u8 idx), matching the declaration in src/Unknown/File_0x80049220.c. direction 0 is left, nonzero is right. idx is u8.
- The gameSettings struct (include/Unknown/File_0x8004a2bc.h) has no named fields for the 0x36 mode flag, the 0x37+idx direction, the 0x3B slot counters, the 0x40 copy, or the 0x45/0x55 tables. The function uses raw byte offsets. Naming them is a judgment call.
- The limit per value (0, or below 0, or 5 and up: 0; 1, 2, 4: 2; 3: 5) is not a known enum. Literals.
