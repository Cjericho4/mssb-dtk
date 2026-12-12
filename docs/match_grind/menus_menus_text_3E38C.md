# menus/menus/text_3E38C  (.text 100.00%, 18/18 functions matched)
Status: complete

- fn_2_405B4 and fn_2_4041C read the selected map node at ChallengeState._16C2. Each node has a 10-byte stride from _40EE.
- fn_2_3FDE0 uses the captain and stage to read a 6 by 6 table of halfwords at menus .data+0x3CE8. Reuse the outer loop counter for each map scan.
- fn_2_3FA14 and fn_2_3F66C use the active port's trigger mask. The two volume fades in fn_2_3E38C test the low byte of the result.
- The 0x3C-byte jump table starts at .data+0x1246C. MWCC emits 8-byte alignment for .data. The isolated link trial failed the menus checksum. Keep this unit unlinked.
