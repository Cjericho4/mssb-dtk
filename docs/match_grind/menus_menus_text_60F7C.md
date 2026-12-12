# menus/menus/text_60F7C  (.text 100.00%, 17/17 functions matched)
Status: complete

Keep this unit unlinked until the records split is resolved. Its jump tables
start at .data+0x29994. MWCC gives this section 8-byte alignment. A link
trial with this unit changed the checksum of menus.rel.

## fn_2_62A38

Read the hundreds digit directly from the selected ranking field. Load the
same field into a local for the two lower digits. MWCC shares the load and
computes the hundreds digit before the first draw. If the local comes first,
MWCC moves the division past the first two draws.
