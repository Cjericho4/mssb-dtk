# menus/menus/text_1B1BC  (.text 99.98%, 19/20 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_1C860 | exhausted | 99.88 | node and the case 2 pad trg base (g_PadInput+2, CSE) swap r29/r30 |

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

Next
- Target priority is completed r31, pad base r30, node r29, character r28. Plain source puts node above the pad base; any cast on node puts it below character. Look for something that lowers node only slightly, or raises character. A second opinion from someone who hasn't seen these attempts is the best next step.
