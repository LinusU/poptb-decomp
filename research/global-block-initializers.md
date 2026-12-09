# Global block initializers

Status: **raw byte-exact**, 114/114 bytes across two operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

As with the other direct-global reconstructions, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source used one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x000b26c0` | zero `0x40` dwords plus one byte at `0x98f650`, store word 1 at `0x98f748` and `0x98f74a`, then store dword -1 at `0x98f70a` and `0x98f70e` | 50 | `0x000a5111` |
| `0x00108e40` | zero `0xc0` dwords at `0x897681` and `0x897381`, copy the range endpoints at `0x897379`/`0x89737d` to output fields, and store their difference | 64 | `0x0002a5af` |

The reconstruction is [`global_block_initializers.c`](../src/reconstructed/global_block_initializers.c), ordinary C with no assembly. The strict unmasked comparison in [the report](global-block-initializers-byteexact-report.json) matches all 114 reference bytes with zero unmatched candidate bytes. Historical names, buffer meanings, translation-unit membership, and final link order remain unverified.
