# menus/menus/challenge/challenge_results  (.text 99.60%, 14/16 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_4D194 | pending | 96.69 | The settings address loads two instructions early. |
| fn_2_4C9C4 | exhausted | 94.70 | Pure scheduling: the target issues the tracker lwz before the mode store, and the 0x4420 read after the 1A824C lwz. |

## fn_2_4D194

Keep the tracker local, then reload it for the byte at +0x4418. Reusing the local or reversing the stadium branch lost the target order. Check the boundary of the inlined fn_2_4C6A8 next.

## fn_2_4C9C4
dead ends:
- types: _33 (minigame ID), _35 (player slot) and _3A (solo minigame difficulty) are u8 in GameInitVariables and every reader agrees; lbl_2_data_2E64 is an 8-byte u8 table; no extsb anywhere, so no signedness lead.
- twin fn_2_4CD30 (settings pointer, direct lbl_2_bss_1A8248-> reads, order mode/exhib/_33/_35): every order of that form is 89-94.4.
- store orders with _35 after exhib (MX35_33, M35X33, XM35): 94.4-94.5; _33 before _35: 92.2; _35/_33 first: 89.
- local `game = challenge->_4420[0]` between the exhib and _35 stores (u8 or s32): puts _35 after the lbzx as in the target, but 92.2; the read at the top or as an initialiser: 83.
- settings pointer and challenge local in either declaration order, with or without that read: identical code (both are copy-propagated).
- local u8 *minigames = challenge->_4420, or local table pointer: same as base.
- WORK_BASE read moved before the _33 line (89) or to the top (83); _36/difficulty/bJMatchRelated/_3A reorders: 94.4.
- static inline helpers (mode+exhib setter, tracker getter, minigame lookup): same as base.
- match_sweep plain and --perm: only `deinit`, no change.
worked:
- tracker in a local before the stores, _35 cleared first (current source).
next: the residual is scheduler priority (target: lwz of the tracker before stb 0x7, stb 0x8 after cmpwi, lbz 0x4420 after the 1A824C lwz); needs a second opinion or a new structural idea, e.g. a different object for the 0x78F1 work byte.

## Recruitment mask

Keep a local pointer to challengeRecruitMask. Direct indexing changes the loop. Keep fn_2_4C3EC out of line so the scan stays out of fn_2_4D378.

The menus module uses high and low relocations at .text+0x4C3FA and +0x4C406 for 0x80361C18. It clears 54 bytes. The tracker stride is 0x34. The saved unlock bytes start at 0x80361B20. The load at 0x800411BC sets a copy length of 0xF7. It excludes the mask.
