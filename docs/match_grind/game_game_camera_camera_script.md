# game/game/camera/camera_script  (.text 99.09%, 41/56 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_106270 | pending | 99.51 | No lead logged |
| fn_3_105E00 | pending | 96.35 | No lead logged |
| fn_3_105C28 | pending | 97.61 | No lead logged beyond the variants below |
| camQuatToMtx | pending | 81.46 | No lead logged |
| fn_3_1054D0 | pending | 99.79 | No lead logged |
| fn_3_104B3C | pending | 97.91 | No lead logged |
| fn_3_104B20 | pending | 98.29 | Scalar copy and argument order; no variant beat the current form |
| fn_3_101CC4 | pending | 99.48 | No lead logged |
| fn_3_1000D8 | pending | 99.43 | No lead logged |
| fn_3_FDB30 | pending | 99.71 | No lead logged |
| fn_3_FD670 | pending | 99.87 | Register and scheduling; the table-pointer variants were worse |
| fn_3_FCF24 | pending | 88.07 | No lead logged |
| fn_3_FCEB0 | pending | 91.07 | Context parameter and cached count variants were worse |
| fn_3_FCE38 | pending | 94.48 | No further lead logged |
| fn_3_FC938 | pending | 99.83 | No lead logged |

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
dead ends:
- Table pointer moved first, frame later: 97.61 -> 95.22 (reverted).
- Last pointer moved after the key counter: 97.61 -> 96.96.
- Keys pointer as an inline parameter: 97.61 -> 95.22 (reverted).
next: None logged.

## fn_3_FD670
dead ends:
- Table pointer first, frame later (paired with fn_3_105C28): 99.87 -> 99.80.
- Keys pointer as an inline parameter (paired with fn_3_105C28): 99.87 -> 99.76.
next: None logged.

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
