# Pointer array initialization

Status: **raw byte-exact**, 86/86 bytes at `0x000ed820`. The name is descriptive; no historical ownership is claimed.

`InitializePointerArray` stores paired pointer values in globals `0x890378` through `0x89038c`, then fills the pointer array at `0x890390` with values beginning at `0x8e0428` and advancing by `0xb3` bytes per entry until `0x8922d0`. It finally clears the first array entry. A direct-call scan found one caller at RVA `0x000a5125`.

The reconstruction is [`pointer_array_initialization.cpp`](../src/reconstructed/pointer_array_initialization.cpp), ordinary C++ with no assembly. Declaring the value before the entry pointer reproduces MSVC 4.2's value-in-`eax` and cursor-in-`ecx` allocation exactly. The strict unmasked comparison in [the report](pointer-array-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](pointer-array-initialization-ranges.json). Historical naming, table ownership, and final link order remain unverified.
