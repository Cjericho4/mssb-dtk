# main/Musyx/synthdata  (.text 100.00%, 27/27 functions matched)
Status: complete

## Open questions
- dataAddSampleReference uses `sdir` and `tab` without a NULL check, so a sample ID that is in no directory, or only unreferenced outside `dataLatestSDir`, dereferences NULL. The target does the same.
- `dataLatestSDir` is our name for the directory given to the latest dataInsertSDir (or an earlier one passed again). MusyX's own name is not known.
- The `dataMacMainTab` loops keep a bare 512: `(s32)ARRAY_SIZE(dataMacMainTab)` drops the loop-entry test in dataInit (89.54).
