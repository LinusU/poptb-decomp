# Vtable initialization operation

Status: **raw byte-exact**, 18/18 bytes at `0x00178290`. Names are descriptive.

`InitializeVtable` invokes the base initialization operation at `0x00178330` using the observed receiver-in-`ecx` convention, stores the observed vtable-address constant `0x594bf8` in the first object dword, and returns the object pointer. A direct-call scan found 1 callers, beginning at RVA `0x0170ae1`.

The reconstruction is [`vtable_initialization.cpp`](../src/reconstructed/vtable_initialization.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](vtable-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](vtable-initialization-ranges.json). Historical naming, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
