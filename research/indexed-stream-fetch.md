# Indexed stream record fetch

Status: **raw byte-exact**, 116/116 bytes. The entry VA `0x001755a0` is embedded at `.rdata` RVA `0x00194368`. Names are descriptive; no historical ownership is claimed.

`FetchRecord` validates the object handle at `+0x0c`, bounds-checks an index against the first word of the table at `+0x08`, conditionally invokes virtual slot `+0x30`, seeks through external slot `0xd0c92c`, and copies 40 bytes through external slot `0xd0c930` using the pointer supplied by the caller.

The reconstruction is [`indexed_stream_fetch.c`](../src/reconstructed/indexed_stream_fetch.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](indexed-stream-fetch-byteexact-report.json) has zero unmatched bytes. Historical names, exact class ownership, translation-unit membership, and final link order remain unverified.
