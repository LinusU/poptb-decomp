# Copy vector initialization

Status: **raw byte-exact**, 43/43 bytes at `0x0012d400`. Names are descriptive.

`CopyVectorAndInitialize` copies a four-dword vector from its argument into object storage at offset `+0x38`, then invokes the object operation at `0x0012d230` with the object subobject at offset `+0x20`. It uses the observed receiver-in-`ecx` convention with one stack argument. A direct-call scan found 2 callers, beginning at RVA `0x0127072`.

The reconstruction is [`copy_vector_init.cpp`](../src/reconstructed/copy_vector_init.cpp), ordinary C++ with no assembly. A 16-byte structure assignment naturally produces MSVC 4.2's four paired dword copies. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](copy-vector-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](copy-vector-init-ranges.json). Historical naming, vector semantics, inheritance, translation-unit membership, and final link order remain unverified.
