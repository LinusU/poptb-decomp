# Conditional copy operations

Status: **raw byte-exact**, 125/125 bytes across two functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs two conditional operations:

- `InitializeByteTriples` uses the observed `cdecl` two-argument ABI. It first zeroes byte triples at object offsets `+0x3fc` through `+0x3fe` and `+0x3f8` through `+0x3fa`. When the byte argument is nonzero, it replaces the first triple with `0xff` bytes and the second triple with `0x83` bytes.
- `PairObject::CopyPair` uses the observed C++ member-function ABI: the object is in `ecx`, one output pointer is passed on the stack, and the callee removes four bytes. When the output pointer is nonzero, it copies the two-dword record at object offset `+0x20`. It always returns a pointer to that record. The two-dword structure copy is significant: it reproduces MSVC 4.2's temporary/register allocation exactly.

The pinned MSVC 4.2 `/O2 /MT /TP` probe was linked without CRT. The strict unmasked comparison in [the report](conditional-copy-operations-byteexact-report.json) matched all 125 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
