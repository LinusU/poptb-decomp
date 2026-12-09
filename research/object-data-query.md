# Object data query

Status: **raw byte-exact**, 51/51 bytes. The name is descriptive; no historical class or method ownership is claimed.

`QueryObjectData` creates an eleven-dword stack buffer, initializes its first dword to the address of the second dword, invokes virtual slot `+0x18` with the buffer, input value, and zero, returns zero when that invocation fails, and otherwise returns the first buffer dword plus eight. Its entry VA is embedded at `.rdata` RVAs `0x00194208`, `0x00194248`, and `0x00194280`.

The reconstruction is [`object_data_query.c`](../src/reconstructed/object_data_query.c), ordinary C++ with no assembly. Direct virtual dispatch and the naturally sized stack array reproduce MSVC 4.2's exact stack layout and argument schedule. The strict unmasked comparison in [the report](object-data-query-byteexact-report.json) has zero unmatched bytes. Historical names, buffer ownership, translation-unit membership, and final link order remain unverified.
