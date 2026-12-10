# Table object initialization

Status: **raw byte-exact**, 29/29 bytes at `0x00178330`. Names are descriptive.

`InitializeTableObject` invokes the base initialization operation at `0x001784d0`, stores the observed vtable-address constant `0x594c30`, clears dword fields at object offsets `+0x20`, `+0x28`, and `+0x24` in that order, and returns the object pointer. A direct-call scan found 8 callers, beginning at RVA `0x0170a7e`.

The reconstruction is [`object_table_init.cpp`](../src/reconstructed/object_table_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](object-table-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-table-init-ranges.json). Historical naming, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
