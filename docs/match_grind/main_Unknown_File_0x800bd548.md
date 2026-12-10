# main/Unknown/File_0x800bd548  (.text 99.18%, 2/3 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800BD670 | exhausted | 98.49 | loop index and entry pointer swapped: target has i in r31 and entry in r30; every other instruction matches |

## fn_800BD670
worked:
- actor and applyControl read through table->entries[i], with `entry = &table->entries[i]` taken afterwards
dead ends:
- `u16 i` changed to int: 92.32 (match_sweep)
- entry declared inside the loop body with `entry = &table->entries[i]` as its initialiser: 96.73
- `while` loop: 96.44. `++i` and `i += 1`: no change. `table->count > i`: no change.
- split guard (`if (actor == NULL) continue;` before applyControl): no change
- no entry local (table->entries[i] everywhere): 97.46. No actor local either: 85.55.
- callback and switch inlined as a static inline taking (entry, actor, cam): 98.49. Only the switch inlined: 98.49. The whole guarded body inlined with an entry argument: 97.46. The inline makes the element pointer, not entry+0x34, the live register.
- ACTRender(entry->actor, ...) in the switch: 79.46. `MtxPtr cam`: 98.49. `u32 i` with a (u16)i compare: 93.36.
- match_sweep --perm: no gain
- declaration order: entry before i, and actor hoisted to the top in all six orders of i/entry/actor: no change
Exhausted. No structurally distinct spelling moves i ahead of entry in the register allocator.

## Open questions
- fn_800BD478 (gap function, placed here by default rule) is a per-actor twin of ProcessActorBonesForShadows in src/C3/actor/act.c (same pad16 & 0x18 test, same geoFileID 0xFFFF sentinel, same updateMemoryLocation(.., ShouldDrawShadows()->unk08) call) but takes an ActorObjectEntry, which fits this unit; placement still unproven.
- ActorBone.pad16 & 0x18 is a shadow flag mask with no enum (also used in act.c).
- sta_c6.c declares `fn_800BD478(void* actor, void* file)`; the real signature is (ActorObjectEntry*, ActorLayoutFile*). No header prototype yet.
- File_0x800bd478.h still says "no C yet" for fn_800BD548. The fn_800BD670 prototype needs the other units' externs unified (void* against ActorObjectTable*).
