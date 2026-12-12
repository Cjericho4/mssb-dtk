# menus/menus/text_744C8  (.text 99.86%, 17/18 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_747FC | partial | 98.97 | One address load in case 0x57 |

## fn_2_747FC

The first cursor update now inlines both animation handlers. The last difference is the load of lbl_2_bss_A844[0]. The target uses addi and lwz 0. MWCC emits lwz @l. Explicit array length, a saved pointer, a local index and an inline getter give the same result. Check the menu work layout at .bss +0xA844 and the other uses of this 0x37C-byte block.
