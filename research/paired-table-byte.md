# Paired table byte lookup

Status: **raw byte-exact**, 47/47 bytes at `0x000c2d50`. Names are descriptive.

`LookupPairedTableByte` multiplies its index by 62 and selects between adjacent table-byte bases `0x005a80fe` and `0x005a80fd` according to bit `0x20` of the byte at `0x0089d17c`. A direct-call scan found 7 callers, beginning at RVA `0x0001a9c8`.

The reconstruction is [`paired_table_byte.cpp`](../src/reconstructed/paired_table_byte.cpp), ordinary C++ with no assembly. Writing the multiply inside each conditional result preserves MSVC 4.2's exact test-first branch layout and duplicated multiply schedule. Addressed data is represented through an extern image-data array whose harness base is `0x00402000`, producing the reference's direct absolute memory encodings. The strict unmasked comparison in [the report](paired-table-byte-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](paired-table-byte-ranges.json). Historical naming, table layout, translation-unit membership, and final link order remain unverified.
