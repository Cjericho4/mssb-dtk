# main/main/mcard/mcard_scene  (.text 99.94%, 11/12 functions matched)
readability pass pending: sceneDrawingLogic

| function | status | pct | what is left |
|---|---|---|---|
| fn_8004053C | pending | 99.08 | step 5 load order (lbl_800E6910 before lbl_802D4AE0) |

## fn_8004053C
- Keep the u8 message arguments from the message box header. Keep the local message ID as u8 here and s32 in sceneDrawingLogic.
- Step 5 loads the filename high word before the serial table. A channel local helps. A filename pointer, serial pointer and permutations of these locals did not recover the order.
- Step 5 with no channel local gives the target's single channel load and `clrlslwi` (98.95); what is left either way is the filename `lis` before the serial table's, the table address in r0 and the mode byte in r7. Channel local as u8, s32, u32 or int with the argument and index taken from it or the node (20 forms): 98.29 to 99.05. A static inline taking a u8 channel, the node, or returning the serial or its address (8 forms): 98.29 to 98.98. The function's savedChan, saved18 and saved1A locals reused for the three fields (24 forms): 98.98 at best.

## Save helpers
- sceneDrawingLogic step 16 goes through `createSave(task)`: initializeSaveFile, then slot, mask and the
  challengeSlotUsed pointer in locals, passed with the save base to `copySaveBlocks`. storeSaveSlots is the same
  copySaveBlocks call without the initialisation. Passing task fields or the global member directly at either call
  loses the global base registers.
- Check ARQ arguments at 0x8003CFA0 and 0x8003DCA0 for backups. Check 0x8003D334 and 0x8003E0B4 for restores. Only restores pass the ARAM address in r7.

## Save validation
- Start at 0x8003FDB8 in fn_8003F2B8. Each of the three blocks starts at image offset 0x5F8 + slot * 0x450C. The state follows its four-byte header.
- The flag at image offset 0x8E + slot must be 0 or 1. It does not select the lineup check. The check runs when state byte 0x1606 or 0x441B is nonzero.
- Keep the nine signed IDs at state offset 0x40B8 distinct. The stride is six bytes. This check ignores the other four bytes of each row. It also requires difficulty below 4 and the signed value at 0x43BC in 0..1000.
- Use indexed blocks and read the occupancy flags through the global image. Advancing a separate block pointer changes the order of the inner loop registers.

## Open questions
- Enum-shaped values with no enum in the repo: SceneNode.step (per-task state machines), result1C (scene result: 1 ok, 2 error, 5, 7, 8, 9, 0xA to 0xD), mcardState.status codes, fn_8004A34C message ids.

## Card resources

DTK extracts the icon, banner and text from the local DOL. The include path in configure.py points to the generated headers. The source-only build substitutes placeholders.
