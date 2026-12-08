# Link and decode operations

Status: **raw byte-exact**, 229/229 bytes across eight functions. Names are descriptive; no historical symbol is claimed.

The family contains four linked-list operations, three big-endian decoders, and a thiscall range initializer writing fields `+0x10`, `+0x14`, and `+0x18`. The sources are `src/reconstructed/link_structure_operations.c`, `src/reconstructed/endian_decoders.c`, and `src/reconstructed/range_object_initializer.c`; they use ordinary C/C++ with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](link-decode-operations-byteexact-report.json). `InitializeObjectRange` was compiled as C++ with `/TP` to reproduce the observed thiscall return.

MSVC 4.2 register selection is sensitive to translation-unit context. `link_structure_operations.c` retains the small unclaimed `LinkNodePairNonzero` predecessor because its presence reproduces the reference comparison operand order in `ChainContainsLink`; the linker drops the unreferenced function from the probe, and it is not counted as reconstruction coverage. Exact type ownership, translation-unit boundaries, and final link order remain unverified.
