# main/Unknown/File_0x800bd548  (.text 98.99%, 1/2 functions matched)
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
Exhausted. No structurally distinct spelling moves i ahead of entry in the register allocator.

## Open questions
- File_0x800bd478.h still says "no C yet" for fn_800BD548. The fn_800BD670 prototype needs the other units' externs unified (void* against ActorObjectTable*).
