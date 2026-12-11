# main/Unknown/File_0x80063028  (.text 100.00%, 2/2 functions matched)
Status: functions complete (readability pass done); not flipped: .sdata2 90.91 needs a symbols.txt fix.

## Open questions
- .sdata2 90.91: values and order match (1.0, -1.0, PI, 0.0, DEG_TO_RAD); the target's last object lbl_803CC8E8 is sized 0x8 in symbols.txt, a 4-byte zero trailing pad before the next unit's 8-aligned .sdata2 at 0x803CC8F0. Fix is in symbols.txt (lbl_803CC8E8 size:0x8 -> size:0x4), then flip per docs/matching/flip-to-matching.md.
- BoneXform, the BONE_* and FLIP_* names are placeholders inferred from the asm. They may match a Ghidra or Rio structure for animation nodes.
