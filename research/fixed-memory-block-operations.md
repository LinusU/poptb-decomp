# Fixed memory block operations

Status: **raw byte-exact**, 128/128 bytes across six operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

The family contains four fixed-address zero fills and two opposite-direction fixed block copies. Direct `call rel32` references independently support all six entries:

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x00022fa0` | zero `0x265b` dwords plus one trailing word at `0x6513e0` | 19 | `0x0002c961`, `0x000a5165` |
| `0x00030bb0` | zero `0x19e` dwords plus one trailing word at `0x683b70`, then `0xc0` dwords at `0x96a1bf` | 31 | `0x0002b309` |
| `0x00048c80` | zero `0x31` dwords at `0x9556e0` | 17 | `0x0002b281` |
| `0x00048ea0` | zero `0x6f` dwords at `0x969bd2` | 17 | `0x0002b30e` |
| `0x000f2760` | copy `0x80` dwords from `0x96a870` to `0x89b7a5` | 22 | `0x00042ca1` |
| `0x000f2780` | copy `0x80` dwords from `0x89b7a5` to `0x96a870` | 22 | `0x00042d3e` |

The reconstruction is [`fixed_memory_block_operations.c`](../src/reconstructed/fixed_memory_block_operations.c), ordinary C using the documented MSVC `memset` and `memcpy` intrinsics; it contains no assembly. Constant sizes reproduce the reference's dword `rep stosd`/`rep movsd` forms, including the trailing `stosw` instructions where the byte counts are not dword multiples. The pinned MSVC 4.2 `/O2 /MT` candidate maps the six operations to candidate RVAs `0x00001000` through `0x000010a0` in source order. The strict unmasked comparison in [the report](fixed-memory-block-operations-byteexact-report.json) matches all 128 reference bytes with zero unmatched candidate bytes.

The use of absolute addresses reflects exact instruction evidence but does not establish the meaning, ownership, or layout of those memory regions. Historical names, buffer identities, translation-unit membership, and final link order remain unverified.
