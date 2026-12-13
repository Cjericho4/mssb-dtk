# menus/menus/rep_0F60  (.text 98.69%, 14/25 functions matched)
readability pass pending: none
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_8D270 | exhausted | 99.96 | layout loads into r3 then `mr r24, r3` in the target; ours loads straight into r24 |
| fn_2_8B158 | pending | 99.44 | near-miss, not worked here |
| fn_2_8B2C0 | pending | 96.28 | near-miss, not worked here |
| fn_2_8CCCC | pending | 94.11 | near-miss, not worked here |
| fn_2_8CD58 | pending | 92.28 | near-miss, not worked here |
| fn_2_8D9DC | pending | 95.13 | near-miss, not worked here |
| fn_2_8DCD8 | pending | 99.95 | near-miss, not worked here |
| fn_2_8DFB0 | pending | 98.57 | near-miss, not worked here |
| fn_2_8E6A4 | pending | 92.15 | near-miss, not worked here |
| fn_2_8E8A4 | pending | 93.02 | near-miss, not worked here |
| fn_2_8EA80 | pending | 95.64 | near-miss, not worked here |

## fn_2_8D270
dead ends:
- layout: `void *` or `s32` local, all three file locals `void *`, `layout = 0` / all initialised, assignment inside the if, `if ((layout = files[1]) != 0)`, `if (files[1])` with the assignment inside (both orders), LoadActorLayout(files[1]) with layout kept for later, geo/skn load order, a static inline helper for the four model calls: none moves the copy.
- Declaration order: actor at every position, tex at every position, 40 random orders, all six layout/geo/skn orders; match_sweep round 1 (75 variants) found nothing.
- `&pool[idx]` / `records[idx]` with an untyped (byte-offset) actor-table entry: 97.87; the byte-offset forms everywhere reach the same 99.96 as the typed form, so they are not kept.
worked:
- Structure from the DOL sibling fn_80017814 (relocate loop to 15, `else return`, `bone` locals) plus captain_model_load's hand-model switch; six-group character switch read from the jump table: 63.6 -> 96.9.
- characterAndBallDisplayRelated prototyped `(entry, u16, u16, ...)`; bone ids read into `s32 bone` before callDSInsertListObject: 98.6.
- Char id (+0x252) and record index (+0x255) read as s8 fields, not `(s8)` casts on a u8: 99.4.
- `header` declared after `i` and assigned after the declarations; actor declared after tex: 99.92.
- Typed `ActorObjectEntry` / `ActorObjectTable` (rep_0F60.c now includes File_0x800bdd74.h) so every index of idx is an array index: 99.79; setHandModelAttached and fn_80014990 prototyped with `int` (fn_80014990's definition takes `int index`): 99.96.
next: same r3/r24 copy is the open item in main/Unknown/model fn_80017814; a fix found for either applies to both.

## Open questions
- Rep0F60Obj bone slots 1, 2, 3, 4 (_16A), 19, 25, 36, 46 are bone-id shaped; no bone enum exists yet.
- The local Rep0F60Huge/Rep0F60Obj/Rep0F60Record views duplicate HugeAnimStruct.h; the file should move to the shared header (HUGE_ANIM_OBJECT_T) once its near-miss functions settle.
- setHandModelAttached is declared `s32 playerIdx` in include/Unknown/File_0x8001d180.h; this unit's codegen wants `int`.
