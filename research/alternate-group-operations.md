# Alternate group operations

Status: **raw byte-exact**, 129/129 bytes. Names are descriptive; no historical ownership is claimed.

These nearby functions share the same 56-byte-per-index group layout around `0x96070a`.

- `SetAlternateGroupBit` sets a zero-based bit in the indexed group dword. Seven direct calls support the entry, beginning at `0x00027b57`.
- `ClearAlternateGroupBit` clears a zero-based bit, then applies successive byte masks `0xf0` and `0x0f` at the bit-indexed byte in the group payload. The second mask makes the final byte zero; preserving both operations is necessary for byte equality. Three direct calls support the entry, beginning at `0x0002cad8`.
- `AlternateModePredicate` returns false only when the word in a 62-byte indexed record at `0x5a80d0` is `2` and bit zero of global byte `0x89d17d` is clear. Three direct calls support the entry, beginning at `0x0001adbf`.

The reconstruction is [`alternate_group_operations.c`](../src/reconstructed/alternate_group_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](alternate-group-operations-byteexact-report.json) has zero unmatched bytes. Historical names, bit meanings, translation-unit membership, and final link order remain unverified.
