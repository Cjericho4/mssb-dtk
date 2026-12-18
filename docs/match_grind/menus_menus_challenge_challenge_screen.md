# menus/menus/challenge/challenge_screen  (.text 99.98%, 19/20 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_1C860 | pending | 99.88 | node and the case 2 pad trg base (g_PadInput+2, CSE) swap r29/r30 |

## fn_2_1C860

Worked
- Keep the two checks for the character mission flag. Read the byte before fetching the mission type. Test it as a signed word afterwards.
- Use the typed controller and challenge state. Track completed missions separately from the available missions.

Dead ends
- A typed task swaps the node and character registers instead.
- Moving both bulk update loops into helpers changes code generation.
- Caching pressed buttons and reordering locals do not recover the target registers.
- A shared mission-test inline in the case 2 L/R loops drops to 91.10.
- node assigned after the declarations, declared last, or replaced by currentDrawingItem in case 3: no change.
- Storing the final fn_8006CDC0 result in completed or available, `!= 0` on the trg test, or `int row`: no change. Swapping i/j declarations drops to 99.80. Computing character inside the if drops to 94.57.
- An explicit `PadInput *pads = g_PadInput` for the case 2 trg reads (declared first, last or after node) drops to 97.43.
- match_sweep plain and --perm found nothing.
- The only lever found: any cast on node's initializer (`(DrawingSceneStruct *)currentDrawingItem`, `const`, or a ChallengeSelectionTask node). The pad base then takes r30 as in the target, but node drops to r28 and character takes r29 (99.80). Which node uses go through the typed field or DRAW_STATE does not matter (126 mixes).
- On both the plain and the cast base: all 720 orders of node, character, i, j, completed and available (1439 builds) give 99.88, 99.80 or 99.73.
- On the cast base, every dead end above, a u16 buttons local (reloaded or not), inline trg/rep accessors, splitting character per case, merging j into i, inlining row/entry/available, and register: no 100. Splitting character per case or an inline PadInput accessor make it worse.
- Spelling node's init as `*&`, `+ 0`, `&[0]`, `&*` or via a second local, or the switch on the global or a cast: no change.
- A typed node through an inline getter (`return (ChallengeSelectionTask *)currentDrawingItem;`) ranks node like the plain form (99.88). `(void *)` and a cast on a plain getter's result rank it like the cast (99.80). Assigning node inside the switch expression: 99.80.
- Typed node plus a separate pointer local for the case 1 loops (`tracker`; character only in case 2): registers match through instruction 355 (completed r31, pad base r30, node r29, character r28). But the case 2 L/R loops then copy character into a volatile walker (`mr r9, r28`) instead of stepping r28 (98.47). The result is the same with the split the other way round, with the local declared before or after character, with i as the case 2 counter, and with `tracker = character;` before the loops. Declaring it in the loop block or keeping the plain node is worse.
- Typed node with character shared by only one of the case 1 loops: the walker steps r28 again, but character goes back above node (98.59).
- A redundant `character =` at the top of case 2 (removed by the optimiser), or `character = tracker` after `tracker =`: no change, or back to 99.80.
- A `starMissionValid(hasMissions, type)` inline for the toggle test materialises a BOOL (97.68 to 98.85).
- Case 1 loops without a pointer local: 84.5.

Next
- Twin: fn_2_1CF94 in this file is matched and uses `ChallengeSelectionTask *node = (ChallengeSelectionTask *)currentDrawingItem` with `node->state` and `node->parent->state`, so the original probably used the typed node too.
- With the typed node, the case 1 loops need a pointer that is not case 2's `character`: then the ranking matches. The open problem is that the case 2 L/R loops' strength-reduced walker only reuses character's register (r28) while character also has a definition in case 1. Look for a case 1 or case 2 shape that keeps character multiply defined, or keeps its walker coalesced, without raising it above node.
