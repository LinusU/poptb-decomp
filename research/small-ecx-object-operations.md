# Small ecx object operations

Status: **raw byte-exact**, 59/59 bytes across five functions. Names are descriptive; no historical symbols or complete object layouts are claimed.

The functions use fastcall-style register input in `ecx`; the two operations with stack arguments pop 4 bytes on return. The reconstruction models the unused second fastcall register parameter explicitly where needed to reproduce that machine-level ABI, without claiming that the original source had such a parameter.

The reconstructed entries are:

- `0x0015a0c0` — return field `+0x18` minus field `+0x14`, 7 bytes
- `0x0016ef90` — load a 16-byte indexed table entry through object field `+0x28` and return its bit-1 value, 22 bytes
- `0x001735c0` — zero object dword `+0x11c4`, 11 bytes
- `0x001743d0` — store the `ecx` value through a pointer argument and return zero, 11 bytes
- `0x00176aa0` — store `3` in object byte `+0x782c`, 8 bytes

The reconstruction is [`small_ecx_object_operations.c`](../src/reconstructed/small_ecx_object_operations.c). MSVC 4.2 register allocation is translation-unit sensitive: placing the indexed table getter after the other small operations reproduces the reference's direct reuse of `ecx`, while placing it earlier saves and uses `esi` instead. The claimed source order is therefore part of the probe evidence, although final translation-unit ownership remains unverified.

The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](small-ecx-object-operations-byteexact-report.json) matched all 59 reference bytes with zero unmatched candidate bytes. Historical naming, object identity, exact source-level ABI, translation-unit boundaries, and final link order remain unverified.
