# Global sequence initializers

Status: **raw byte-exact**, 83/83 bytes across three operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

As with the other direct-global reconstructions, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source used one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x00032230` | write zero to byte `0x89cf06`, then write ascending values 0 through 9 to bytes `0x89cf07` through `0x89cf10`; return zero | 22 | `0x0010033e` |
| `0x00048ec0` | zero `0x6f` dwords at `0x969bd2`, then set bit `0x10` in byte `0x969bd7` | 24 | `0x0008e3f6` |
| `0x000b0080` | if word `0x89bc1e` is nonzero, decrement it; when the decremented signed value is not positive, clear word `0x89bc20` | 37 | `0x000a4b0b` |

The reconstruction is [`global_sequence_initializers.c`](../src/reconstructed/global_sequence_initializers.c), ordinary C with no assembly. The strict unmasked comparison in [the report](global-sequence-initializers-byteexact-report.json) matches all 83 reference bytes with zero unmatched candidate bytes. Historical names, buffer meanings, translation-unit membership, and final link order remain unverified.
