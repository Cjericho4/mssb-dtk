# game/game/camera/camera_script  (.text 99.25%, 45/56 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_105C28 | pending | 98.91 | Frame and fraction registers are reversed |
| camQuatToMtx | pending | 81.46 | No lead logged |
| fn_3_1054D0 | pending | 99.79 | Registers for the stride, next key and fraction |
| fn_3_104B3C | pending | 99.73 | One extra move for the child evaluation pointer |
| fn_3_104B20 | pending | 98.29 | Scalar copy and argument order; no variant beat the current form |
| fn_3_101CC4 | pending | 99.46 | No lead logged |
| fn_3_1000D8 | pending | 99.41 | No lead logged |
| fn_3_FDB30 | pending | 99.71 | No lead logged |
| fn_3_FCF24 | pending | 87.89 | No lead logged |
| fn_3_FCEB0 | pending | 91.07 | Context parameter and cached count variants were worse |
| fn_3_FCE38 | pending | 94.48 | No further lead logged |

## fn_3_104B3C
The retail code starts interpolation scratch at stack offset 0x24C. It writes vectors at +4 and advances by 12 bytes. At .data+0x20FD0 the counts are 7, 7 and 6. The output reaches +0x58 for the first two channel types and +0x4C for the third. The child evaluation starts at stack offset 0x28C. It can reuse the tail beyond +0x40 because the last key field read ends at +0x34.

Keep the scratch union. Separate locals reproduce the address calculations but let the interpolation loop write past a 64-byte buffer. The target passes the child address directly to the initializer and the recursive call. Our code saves the address in r24.

## fn_3_104B20
dead ends:
- Vector assignment instead of scalar temporaries: 96.71 -> 48.57.
- Direct component copy: 41.43.
- Explicit reverse load order: 97.43 -> 96.14.
- Named vector temporary copied component by component: 96.71.
- Scalar declaration orders other than reverse (x,y,z and the other orders tried): 96.71 or 97.43 at best.
- Double scalar locals: 96.71. Double scalar inline parameters: no change.
- Vector-returning getter inlined: 0.0.
- Quaternion-size scalar aggregate: 96.71.
- Other inline argument orders: 97.43 or lower; current order kept.
worked:
- Scalar temporaries declared in reverse order, then x, y, z loaded (96.71 -> 97.43).
- Inline scalar copy helper (97.43 -> 98.29).
next: None logged.

## fn_3_105C28
Use the time stream at +0x08. Its count occupies the first halfword. Each key after +0x04 has a 16-bit frame and a 16-bit value.

dead ends:
- Loading frame before fraction matches this function alone. The inlined copy in fn_3_FD670 then drops to 99.76.
- Table pointer moved first, frame later: 97.61 -> 95.22 (reverted).
- Last pointer moved after the key counter: 97.61 -> 96.96.
- Keys pointer as an inline parameter: 97.61 -> 95.22 (reverted).
next: Check the register order in both copies after each change.

## fn_3_FCEB0
dead ends:
- Explicit count local: no change.
- Count cached for both comparisons: 91.07 -> 84.46.
- Context as an inline parameter: 91.07 -> 90.71.
next: None logged.

## fn_3_FCE38
worked:
- Explicit count local (94.14 -> 94.48).
dead ends:
- Count declared before the context: 94.48 -> 94.14.
- Distinct array index local: 94.48 -> 79.34.
- Context as an inline parameter: 94.48 -> 94.14.
next: None logged.

## Open questions
- Check camera tracking in a replay with cloned Bowser or Petey. The table at game.rel .data+0x3B4C holds 54 part IDs. Character 9 uses part 78. Character 38 uses part 52. The other 52 slots use part 9. Slots 0 through 8 use the fielder ID at +0x17A. Slots 9 through 12 use the runner ID at +0xE2. If the model has no bone for the selected part, the camera retries with part 4.
