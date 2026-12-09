# Conditional object calculations

Status: **raw byte-exact**, 45/45 bytes across two functions. Names are descriptive; no historical symbols or complete object layouts are claimed.

Both functions use the observed fastcall-style single-argument ABI: the object pointer arrives in `ecx`, the result returns in `eax`, and the function uses plain `ret`.

- `0x000f9360`, 21 bytes: if any of object dwords `+0x34`, `+0x54`, or `+0x74` is nonzero, set bit `0x8` in object dword `+0x0c`; always return `0x80`.
- `0x0014d0f0`, 24 bytes: zero-extend object word `+0x4c`, round it up to a multiple of eight, and double the result when object dword `+0x40` equals `0x4d424c49`.

The reconstruction is [`conditional_object_calculations.c`](../src/reconstructed/conditional_object_calculations.c). The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](conditional-object-calculations-byteexact-report.json) matched all 45 reference bytes with zero unmatched candidate bytes. Historical naming, object identity, translation-unit boundaries, and final link order remain unverified.
