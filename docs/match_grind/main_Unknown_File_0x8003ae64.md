# main/Unknown/File_0x8003ae64  (.text 99.78%, 9/12 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_8004053C | pending | 99.08 | step 5 load order (lbl_800E6910 before lbl_802D4AE0) |
| fn_80040C14 | pending | 99.38 | register order in saveSizeErrors |
| sceneDrawingLogic | pending | 99.68 | global base registers and store order in step 16 |

## fn_8004053C
- Keep the u8 message arguments from the message box header. Keep the local message ID as u8 here and s32 in sceneDrawingLogic.
- Step 5 loads the filename high word before the serial table. A channel local helps. A filename pointer, serial pointer and permutations of these locals did not recover the order.

## fn_80040C14
- Keep the card serial as a u64. The compiler uses the empty argument register to compute its address.
- The target uses r6 for the error mask, r7 for the requested blocks, r8 for the options size and r9 for the bit. A direct challenge[i - 1] access changes the loop. Declaring a size temporary or reordering locals did not finish the match.

## sceneDrawingLogic
worked:
- The transfer state lbl_803CBCB8 is signed (four cmpwi tests and values 0, 1 and 2). Use the existing
  AudioFileDescriptors fields for the save options. No header change needed.
- Step 16 keeps the save base in r26. Try a different boundary between initializeSaveFile and storeSaveSlots. Separate save and header locals did not recover the global register order.
- Check ARQ arguments at 0x8003CFA0 and 0x8003DCA0 for backups. Check 0x8003D334 and 0x8003E0B4 for restores. Only restores pass the ARAM address in r7.
- Trace step 3 before changing the table at 0x803CB830. The halfword load at 0x8003C280 adds six bytes. The normal path from step 2 goes to 8 or 45. The next symbol at 0x803CB838 belongs to the graphics metrics unit.

## Save validation
- Start at 0x8003FDB8 in fn_8003F2B8. Each of the three blocks starts at image offset 0x5F8 + slot * 0x450C. The state follows its four-byte header.
- The flag at image offset 0x8E + slot must be 0 or 1. It does not select the lineup check. The check runs when state byte 0x1606 or 0x441B is nonzero.
- Keep the nine signed IDs at state offset 0x40B8 distinct. The stride is six bytes. This check ignores the other four bytes of each row. It also requires difficulty below 4 and the signed value at 0x43BC in 0..1000.
- Use indexed blocks and read the occupancy flags through the global image. Advancing a separate block pointer changes the order of the inner loop registers.

## Open questions
- Enum-shaped values with no enum in the repo: SceneNode.step (per-task state machines), result1C (scene result: 1 ok, 2 error, 5, 7, 8, 9, 0xA to 0xD), mcardState.status codes, fn_8004A34C message ids.

## Card resources

DTK extracts the icon, banner and text from the local DOL. The include path in configure.py points to the generated headers. The source-only build substitutes placeholders.
