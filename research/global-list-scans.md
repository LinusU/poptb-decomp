# Global list scans

Status: **raw byte-exact**, 89/89 bytes across two operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

As with the other direct-global reconstructions, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source used one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x0002c170` | clear word `0x895d9e`; if bit 1 is clear in byte `0x5a8ae4`, count stride-`0x34` records from `0x5a8ab8` until the dword at record `+0x2c` has bit 1 set | 44 | `0x000a5120` |
| `0x000eca90` | clear bit 0 of word `+0x35` in every node of the linked lists headed at `0x890324` and `0x890330` | 45 | `0x0008026c`, `0x000a4b6f` |

The reconstruction is [`global_list_scans.c`](../src/reconstructed/global_list_scans.c), ordinary C with no assembly. The first counter and guard are volatile in the reconstruction to preserve the reference's externally visible memory ordering under MSVC 4.2. The strict unmasked comparison in [the report](global-list-scans-byteexact-report.json) matches all 89 reference bytes with zero unmatched candidate bytes. Historical names, record meanings, translation-unit membership, and final link order remain unverified.
