# Value table object initialization

Status: **raw byte-exact**, 32/32 bytes at `0x001771c0`. Names are descriptive.

`InitializeValueTable` invokes the base table initialization operation at `0x00178330`, stores the observed vtable-address constant `0x5945f0`, stores `9999` in object field `+0x2c`, clears field `+0x30`, and returns the object pointer. A direct-call scan found 2 callers, beginning at RVA `0x017037b`.

The reconstruction is [`value_table_init.cpp`](../src/reconstructed/value_table_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](value-table-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](value-table-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
