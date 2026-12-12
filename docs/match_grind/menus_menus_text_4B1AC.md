# menus/menus/text_4B1AC  (.text 99.31%, 13/16 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_4D194 | pending | 96.69 | The settings address loads two instructions early. |
| fn_2_4C9C4 | pending | 94.70 | The stores of the mode and flags start too soon. |
| fn_2_4C3EC | pending | 95.83 | The recruit mask needs an independent symbol at 0x80361C18. |

## fn_2_4D194

Keep the tracker local, then reload it for the byte at +0x4418. Reusing the local or reversing the stadium branch lost the target order. Check the boundary of the inlined fn_2_4C6A8 next.

## fn_2_4C9C4

Tried a local settings pointer, an early minigame read, and different orders of the first four stores. Loading the tracker before the stores and clearing _35 first was best. Check the signedness and layout of the minigame settings next.

## fn_2_4C3EC

The retail lis at 0x4C3F8 and addi at 0x4C404 address superstarUnlocked + 0xF8 directly. The save code copies 0xF7 bytes from 0x80361B20. The mask covers 54 characters, with two more bytes before g_Challenge. Split the DOL .bss symbol at 0x80361C18 and update the extern bounds together. A separate extern gives 700 bytes with only the two relocation differences. Indexing the 0x130-byte object directly scored 51%. Read the recruitment status as s8 for cmpwi.

The existing dont_inline around this function still matters. Removing it inlines the whole scan into fn_2_4D378, which grows from 772 to 1428 bytes.
