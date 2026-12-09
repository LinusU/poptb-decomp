# Global flag operations

Status: **raw byte-exact**, 96/96 bytes across two operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

As with the other direct-global reconstructions, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source used one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x0009cfe0` | select a constant using bits 0, 2, and 1 of byte `0x96ead4`, in that order | 48 | `0x000a45a6`, `0x000a479b` |
| `0x000a5d40` | when guard bits permit and dword `0x96a85c` is positive, subtract dword `0x96a864`, saturate at zero, and store the result | 48 | `0x000a576e`, `0x000a5819`, `0x000a59a8` |

The reconstruction is [`global_flag_operations.c`](../src/reconstructed/global_flag_operations.c), ordinary C with no assembly. The strict unmasked comparison in [the report](global-flag-operations-byteexact-report.json) matches all 96 reference bytes with zero unmatched candidate bytes. Historical names, buffer meanings, translation-unit membership, and final link order remain unverified.
