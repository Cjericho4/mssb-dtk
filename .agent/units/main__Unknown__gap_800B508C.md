# C3 animation key decoding

`GetData` decodes unsigned byte, signed byte, unsigned halfword and signed halfword components by multiplying by the scale argument. Format 4 copies the IEEE float components directly. For example, a float track with quantization byte 0x43 retains its stored values. This corrects the older float-scaling description in `.agent/animations.md` section 2. The Cloner Rust glTF reader already implements the retail behavior.

The key count and loop index are both bytes. The compiler unrolls the five typed loops by eight in the retail decoder.

`DoEulerAnimation` now matches the complete Euler rotation sampler. The mode-1 path corrects angles only when the delta exceeds ±180 degrees. Mode 2 uses cubic Bezier offsets, with scale-channel auxiliary data skipped before the rotation data. Euler mode 3 panics. The temporary coefficient values must be initialized separately from their declarations to reproduce the original vector schedule.

`DoQuatAnimation` remains register-only near the slerp antipodal branch. Changing the order of the temporary perpendicular components reproduced the dot product's register assignments but altered the store order. Keep the shared slerp source unchanged to preserve the other consumers.

`DoTranslationAnimation` now matches. For translation following scale or rotation channels, skip their settings and their interpolation payloads independently. Quaternion controls consume 16 bytes (20 with the ease pair). Euler Bezier controls use two quantized vectors; mode 3 reserves four more bytes. The Hermite weights act on the two tangent values directly, without multiplying by the interval between the keyframe times. Explicit byte truncation after each packed-mode shift preserves the retail decode.
