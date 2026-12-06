# menus/menus/text_5E84C  (.text 99.70%, 16/18 functions matched)
readability pass pending: fn_2_60DF4, fn_2_60C78, fn_2_60AF0, fn_2_60968, fn_2_607DC, fn_2_60394, fn_2_6020C, fn_2_60084, fn_2_5F2A8, fn_2_5F08C, fn_2_5EEBC, fn_2_5EE34, fn_2_5ED3C

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_5E84C | pending | 97.65 | register only: stwx base and index swap in the copy loop |
| fn_2_5EB78 | pending | 97.63 | register only: same stwx base and index swap in the copy loop |

## fn_2_5E84C
next: the stwx base and index swap in the copy loop.

## fn_2_5EB78
next: the stwx base and index swap in the copy loop, as in fn_2_5E84C.

## Open questions
- fn_2_5FDC4 leaves `value` unset for unitIndex outside 0..7 and still draws it. The quirk is kept and commented in the file.
