# Group bit operations

Status: **raw byte-exact**, 120/120 bytes. Names are descriptive; no historical ownership is claimed.

All three cdecl functions use the same address calculation: a one-based bit number is decremented in `cl`, and the index is scaled to a dword at `0x96071a+index*56`. The mask is `1<<(bit-1)`.

- `IsGroupBitClear` returns one when the bit number is nonzero and the selected bit is clear. Eight direct calls support the entry, beginning at `0x0001a9b3`.
- `ClearGroupBit` clears the selected bit. Six direct calls support the entry, beginning at `0x0002b550`.
- `SetGroupBit` sets the selected bit. Five direct calls support the entry, beginning at `0x0002b53a`.

The reconstruction is [`group_bit_operations.c`](../src/reconstructed/group_bit_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](group-bit-operations-byteexact-report.json) has zero unmatched bytes. Historical names, bit meanings, translation-unit membership, and final link order remain unverified.
