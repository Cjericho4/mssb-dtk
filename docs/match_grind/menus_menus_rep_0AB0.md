# menus/menus/rep_0AB0  (.text 100.00%, 12/12 functions matched)
Status: complete

## recordsScreen

Initialize the saved and working records pointers in screen order. Use the
same ranking copy loops as fn_2_5E84C. Initialize all three coordinates and
pass a zero angle to fn_2_6AB3C. The state 7 exit flag is at offset 0x32A86
from lbl_2_bss_1A8230.

## fn_2_59CF8 and fn_2_5979C

Use the character flags array at offset 0xCF18 and the original enum bound
for both fill loops. Read the active controller through PadInput. In the
last submenu, read trg and hold directly. Caching trg changes the register
assignment.

## fn_2_5AFB0

State 12 with cursor 3 stores 13 at offset 0x32. The reset after the switch
then overwrites it with 0.
