# main/C3/skinning/SKNControl  (.text 100.00%, 7/7 functions matched)

Status: complete

## Common storage

Compile this object with `-common on`. Keep the first reference to
`SKAccBuffers` before the first reference to `SKBuffers`. The static
`GetAccBuffer` accessor establishes this order without an extra unwind entry.
The linker puts `SKAccBuffers` at 0x803CB6FC and `SKBuffers` at 0x803CB724.
The first symbol includes the extra 0x10 bytes from common allocation.
The accumulator still has two entries of 0x0C bytes each.
