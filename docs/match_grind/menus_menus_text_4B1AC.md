# menus/menus/text_4B1AC  (.text 99.60%, 14/16 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_4D194 | pending | 96.69 | The settings address loads two instructions early. |
| fn_2_4C9C4 | pending | 94.70 | The stores of the mode and flags start too soon. |

## fn_2_4D194

Keep the tracker local, then reload it for the byte at +0x4418. Reusing the local or reversing the stadium branch lost the target order. Check the boundary of the inlined fn_2_4C6A8 next.

## fn_2_4C9C4

Tried a local settings pointer, an early minigame read, and different orders of the first four stores. Loading the tracker before the stores and clearing _35 first was best. Check the signedness and layout of the minigame settings next.

## Recruitment mask

Keep a local pointer to challengeRecruitMask. Direct indexing changes the loop. Keep fn_2_4C3EC out of line so the scan stays out of fn_2_4D378.

The menus module uses high and low relocations at .text+0x4C3FA and +0x4C406 for 0x80361C18. It clears 54 bytes. The tracker stride is 0x34. The saved unlock bytes start at 0x80361B20. The load at 0x800411BC sets a copy length of 0xF7. It excludes the mask.
