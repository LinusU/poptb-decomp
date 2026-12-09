# Direct record operations

Status: **raw byte-exact**, 61/61 bytes. Names are descriptive; no historical ownership is claimed.

- `StoreCommandTriple` stores one byte and two low words at `0x969e96`, `0x969e8c`, and `0x969e8e`, then clears bytes `0x969e99` and `0x969e98`. Eight direct calls support the entry, beginning at `0x000424df`.
- `IndexedRecordAddress` returns `0x98ea30 + index*12` and uses the stdcall `ret 4` form. Five direct calls support the entry, beginning at `0x000b2212`.

The reconstruction is [`direct_record_operations.c`](../src/reconstructed/direct_record_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](direct-record-operations-byteexact-report.json) has zero unmatched bytes. Historical names, record ownership, translation-unit membership, and final link order remain unverified.
