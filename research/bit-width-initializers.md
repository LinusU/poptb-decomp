# Bit-width and record initializers

Status: **raw byte-exact**, 94/94 bytes across two operations. Names are descriptive; no historical allocator or compression subsystem is claimed.

As with the other direct-global reconstructions, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source used one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x0015ac30` | starting at the pointer in `0xd077ac`, initialize 256 stride-8 records with dword 1 and the loop index in bytes `+6`/`+7`; then store 256 at `0xd077a8` | 42 | `0x0015a7b9` |
| `0x0015ac60` | store a bit width at `0xd077a0`, derive low-bit and power-of-two masks at `0xd077b0`/`0xd077b8`, and decrement the latter when the width is 12 | 52 | `0x0015a7b1`, `0x0015aa63`, `0x0015aa72` |

The reconstruction is [`bit_width_initializers.c`](../src/reconstructed/bit_width_initializers.c), ordinary C with no assembly. The strict unmasked comparison in [the report](bit-width-initializers-byteexact-report.json) matches all 94 reference bytes with zero unmatched candidate bytes. Historical names, data ownership, translation-unit membership, and final link order remain unverified.
