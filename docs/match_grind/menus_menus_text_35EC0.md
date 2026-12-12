# menus/menus/text_35EC0  (.text 99.99%, 29/29 functions matched)
Status: complete

## Open questions
- The movie descriptors and callback table at .data 0x12170..0x12274 sit between two groups of jump tables. MWCC puts explicit globals first. Split at .text 0x37460 and .data 0x12170 before linking. See nlopez99/mssb-decomp ab0e373ed and its rep_07F0 boundary at 0x37D98.
