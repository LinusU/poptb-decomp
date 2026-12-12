# Thresholded object byte update (`0x0014bea0`)

Status: **raw byte-exact**, 25/25 bytes. `UpdateObjectThreshold` and `ObjectWithThreshold` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The range is `[0x0014bea0, 0x0014beb9)`. The next export entry is RVA `0x0014bec0`; seven `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. When the unsigned byte at `+0x11f` is below 8, the function sets bit 2 in dword `+0x68` and writes 8 to byte `+0x120`. Values 8 or higher leave the object unchanged.

The pinned export records one reference. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same site at `0x001285f6`. The caller loads dword `+0x434` from another structure into `edx`, pushes it, invokes the function, and discards the argument with `add esp,4`. This confirms the one-argument cdecl form.

See the [original comparison](threshold-byte-byteexact-report.json) and [mapping](threshold-byte-ranges.json) from ae8bd37. The source was restored as [threshold_byte.c](../src/reconstructed/threshold_byte.c).
