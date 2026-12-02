# C3 animation key decoding

`GetData` decodes unsigned byte, signed byte, unsigned halfword and signed halfword components by multiplying by the scale argument. Format 4 copies the IEEE float components directly. For example, a float track with quantization byte 0x43 retains its stored values. This corrects the older float-scaling description in `.agent/animations.md` section 2. The Cloner Rust glTF reader already implements the retail behavior.

The key count and loop index are both bytes. The compiler unrolls the five typed loops by eight in the retail decoder.
