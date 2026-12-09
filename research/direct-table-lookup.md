# Direct table lookup

Status: **raw byte-exact**, 33/33 bytes. `LookupTableOnly` bounds-checks an index against the first table dword and writes the table-relative indexed address through its output pointer. Its entry VA is embedded at `.rdata` RVA `0x00194330`. The reconstruction is ordinary C++ in [`direct_table_lookup.c`](../src/reconstructed/direct_table_lookup.c), with no assembly. The strict comparison in [the report](direct-table-lookup-byteexact-report.json) has zero unmatched bytes. Historical names, ownership, translation-unit membership, and link order remain unverified.
