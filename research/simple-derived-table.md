# Simple derived table initialization

Status: **raw byte-exact**, 25/25 bytes at `0x001774e0`. Names are descriptive.

`InitializeSimpleDerivedTable` invokes the base table initialization at `0x00178330`, installs vtable constant `0x00594728`, clears field `+0x2c`, and returns the object. A direct-call scan found 1 caller, beginning at RVA `0x001702a9`.

The reconstruction is [`simple_derived_table.cpp`](../src/reconstructed/simple_derived_table.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the reference-relative forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](simple-derived-table-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](simple-derived-table-ranges.json). Historical naming, class identity, translation-unit membership, and final link order remain unverified.
