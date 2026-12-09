# Table lookup operations

Status: **raw byte-exact**, 90/90 bytes. Names are descriptive; no historical class or method ownership is claimed.

`LookupTableEntry` bounds-checks its index against the first table dword, optionally invokes virtual slot `+0x30` when its flag argument is nonzero, returns `-1` on either failure, and otherwise writes the table-relative indexed address through its output pointer. Its entry VA is embedded at `.rdata` RVA `0x00194278`. `GetTableCount` returns the first table dword or `-1` when the table pointer is null; its entry VA is embedded at `.rdata` RVAs `0x001941fc`, `0x0019423c`, and `0x00194274`.

The reconstruction is [`table_lookup_operations.c`](../src/reconstructed/table_lookup_operations.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the reference receiver setup and error-control flow exactly. The strict unmasked comparison in [the report](table-lookup-operations-byteexact-report.json) has zero unmatched bytes. Historical names, table ownership, translation-unit membership, and final link order remain unverified.
