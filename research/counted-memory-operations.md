# Counted memory operations

Status: **raw byte-exact**, 129/129 bytes across four functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs four counted byte operations:

- `CopyObjectBytes` uses the observed register-object ABI with the object in `ecx`. It copies `count` bytes from object field `+0x04` to field `+0x18`, then advances `+0x18` by field `+0x1c`.
- `ByteStringLength` uses the observed `stdcall` one-argument ABI and returns the byte-string length. MSVC 4.2 implements the `strlen` intrinsic with the reference's `repne scasb` sequence.
- `CountedMemoryCopy` uses the observed four-argument ABI. The first stack argument is unreferenced; it copies the fourth-argument byte count from the third argument to the second argument and returns the destination. MSVC expands `memcpy` inline as dword copies followed by residual byte copies.
- `CountedMemoryFill` uses the same four-argument shape. The first stack argument is unreferenced; it fills the second argument with the low byte of the third argument for the fourth-argument byte count and returns the destination. The third parameter must be modeled as `int`, matching the original ABI and producing the reference's initial dword argument load. MSVC expands `memset` inline.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The memory functions are compiler intrinsics, not linked CRT implementations or assembly blocks. The strict unmasked comparison in [the report](counted-memory-operations-byteexact-report.json) matched all 129 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
