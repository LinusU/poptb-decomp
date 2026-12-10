# Two-vtable array initialization

Status: **raw byte-exact**, 28/28 bytes at `0x000e4530`. Names are descriptive.

`InitializeTwoVtableArray` initializes a descending counter at `0x1ff` and iterates forward through `0x200` stride-`0x64` objects beginning at `0x00a43b20`, invoking the already reconstructed constructor-like operation at `0x000e4550` for each object. A direct-call scan found no direct callers, consistent with indirect static-array construction.

The reconstruction is [`two_vtable_array_init.cpp`](../src/reconstructed/two_vtable_array_init.cpp), ordinary C++ with no assembly. Declaring the object pointer before the loop counter reproduces MSVC 4.2's exact register allocation: `edi` is the advancing object pointer and `esi` is the descending counter. The downstream constructor stub naturally lands at the next aligned boundary, reproducing the reference's short forward-call displacement. The strict unmasked comparison in [the report](two-vtable-array-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](two-vtable-array-init-ranges.json). Historical naming, array type, translation-unit membership, and final link order remain unverified.
