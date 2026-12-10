# Flags table initialization

Status: **raw byte-exact**, 39/39 bytes at `0x00177460`. Names are descriptive.

`InitializeFlagsTable` invokes the base table initialization at `0x00178330`, installs vtable constant `0x005946c0`, clears fields `+0x2c` through `+0x3c` and word field `+0x40`, and returns the object. A direct-call scan found 6 callers, beginning at RVA `0x00177683`.

The reconstruction is [`flags_table_init.cpp`](../src/reconstructed/flags_table_init.cpp), ordinary C++ with no assembly. Volatile-qualified field writes preserve the reference's independent store ordering while producing ordinary word/dword move instructions. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](flags-table-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](flags-table-init-ranges.json). Historical naming, class identity, translation-unit membership, and final link order remain unverified.
