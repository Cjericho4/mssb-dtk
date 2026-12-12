# main/Unknown/File_0x800a9520  (.text 100.00%, 4/4 functions matched)
Status: complete

The four pad records occupy the common range 0x803C77B8–0x803C7838 in splits.txt.
The code matches before the link. With `-common off`, the pad array moves to ordinary
`.bss` and all four checksums fail. With `-common on`, readelf shows a 0x80-byte
common object with alignment 4. It links at 0x803C77B8. All four checksums pass.

## Open questions
- The rumble state has no enum. The reader uses 0 for idle, 1 for a request, and 2 for a running motor.
- The source of the two 4-byte copies could use structures or the compiler copy built-in.
