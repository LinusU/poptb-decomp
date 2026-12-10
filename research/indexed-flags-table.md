# Indexed flags table initialization

Status: **raw byte-exact**, 65/65 bytes at `0x00177680`. Names are descriptive.

`InitializeIndexedFlagsTable` invokes the flags-table initialization at `0x00177460`, installs vtable constant `0x00594798`, clears field `+0x38`, copies a pointer to source field `+0x28` into `+0x34`, copies source fields into `+0x3c` through `+0x42`, stores the low bit of source byte `+0x1b` at `+0x43`, and returns the object. A direct-call scan found 3 callers, beginning at RVA `0x00170962`.

The reconstruction is [`indexed_flags_table.cpp`](../src/reconstructed/indexed_flags_table.cpp), ordinary C++ with no assembly. Volatile-qualified field writes preserve the reference's independent store ordering while producing ordinary byte/word/dword move instructions. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](indexed-flags-table-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-flags-table-ranges.json). Historical naming, structure layout, translation-unit membership, and final link order remain unverified.
