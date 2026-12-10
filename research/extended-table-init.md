# Extended table object initialization

Status: **raw byte-exact**, 32/32 bytes at `0x00176d00`. Names are descriptive.

`InitializeExtendedTable` invokes the base table initialization operation at `0x00178330`, stores the observed vtable-address constant `0x594508`, clears dword fields at offsets `+0x30`, `+0x34`, `+0x2c`, and `+0x14` in that order, and returns the object pointer. A direct-call scan found 2 callers, beginning at RVA `0x0170463`.

The reconstruction is [`extended_table_init.cpp`](../src/reconstructed/extended_table_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](extended-table-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](extended-table-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
