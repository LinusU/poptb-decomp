# Indexed entry test

Status: **raw byte-exact**, 47/47 bytes at `0x00019480`. Names are descriptive.

`TestIndexedEntry` scales an index by 3173 from table base `0x0089d1c8`, then tests byte field `+0xc20` and signed dword field `+0x949`. It returns zero only when the byte is nonzero and the signed dword is at most `0x60`; otherwise it returns one. MSVC 4.2 strength-reduces the constant multiply into the reference's exact five-`lea` sequence. A direct-call scan found 20 callers, beginning at RVA `0x00022f64`.

The reconstruction is [`indexed_entry_test.cpp`](../src/reconstructed/indexed_entry_test.cpp), ordinary C++ with no assembly. Absolute image addresses are represented as constant pointers because this leaf needs no harness relocation scaffolding. The strict unmasked comparison in [the report](indexed-entry-test-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-entry-test-ranges.json). Historical naming, table layout, translation-unit membership, and final link order remain unverified.
