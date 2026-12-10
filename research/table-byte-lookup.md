# Table byte lookup

Status: **raw byte-exact**, 30/30 bytes at `0x00086330`. Names are descriptive.

`LookupTableByte` indexes a byte table with stride 24. Index `0x63` is special-cased and returns the byte at `0x0089a315`; other indexes use the table base `0x0089a059`. A direct-call scan found 3 callers, beginning at RVA `0x00027c4e`.

The reconstruction is [`table_byte_lookup.cpp`](../src/reconstructed/table_byte_lookup.cpp), ordinary C++ with no assembly. Addressed data is represented through an extern image-data array whose harness base is `0x00402000`; constant indexes therefore produce the reference's direct absolute memory encodings. This also resolves the blocker documented in [the earlier negative result](table-byte-lookup-codegen-blocked.md). The strict unmasked comparison in [the report](table-byte-lookup-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](table-byte-lookup-ranges.json). Historical naming, table layout, translation-unit membership, and final link order remain unverified.
