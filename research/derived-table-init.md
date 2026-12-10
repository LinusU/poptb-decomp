# Derived table object initialization

Status: **raw byte-exact**, 26/26 bytes at `0x00178690`. Names are descriptive.

`InitializeDerivedTable` invokes the base table initialization operation at `0x00178330`, stores the observed vtable-address constant `0x594ca8`, clears dword fields at object offsets `+0x30` and `+0x38`, and returns the object pointer. A direct-call scan found 3 callers, beginning at RVA `0x01739f6`.

The reconstruction is [`derived_table_init.cpp`](../src/reconstructed/derived_table_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](derived-table-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](derived-table-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
