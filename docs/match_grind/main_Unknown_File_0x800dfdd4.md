# main/Unknown/File_0x800dfdd4

Status: in progress (partial draft; see the function table for what is drafted)

HVQM4 decoder (Hudson's HVQM4 video format, version string "HVQM4 1.3"; called only from Unknown/movie.c).
Progress is recorded per function below; undrafted rows have no C yet (the unit links them from the original asm).

| Function | Target size | Role | After | Status |
|---|---|---|---|---|
| fn_800DFDD4 | 1716 | (not yet drafted) | -- | pending |
| fn_800E0488 | 864 | builds the saturation / reciprocal tables | 40.41 | pending |
| fn_800E07E8 | 284 | initialises one plane record | 79.62 | pending |
| fn_800E0904 | 964 | reads a Huffman tree (recursive) | ~55 | pending |
| fn_800E0CC8 | 152 | decodes one Huffman symbol | 86.26 | pending |
| fn_800E0D60 | 852 | decodes the run-length coded flat planes | 71.95 | pending |
| fn_800E10B4 | 276 | decodes the DC planes (delta + escape sums) | 48.22 | pending |
| fn_800E11C8 | 932 | fetches a block with edge mirroring | 83.06 | pending |
| fn_800E156C | 412 | 4x4 bilinear block writer | 24.74 | pending |
| fn_800E1708 | 1196 | luma 4x4 motion block decode | 39.65 | pending |
| fn_800E1BB4 | 1260 | chroma 4x4 motion block decode | 39.82 | pending |
