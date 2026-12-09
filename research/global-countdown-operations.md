# Global countdown operations

Status: **raw byte-exact**, 74/74 bytes across three operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

The family contains a signed-byte countdown loop, a strided bit-clearing loop, and a fixed ten-byte zero fill. Direct `call rel32` references independently support all three entries:

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x0001c120` | for indices 0 through 5, decrement each positive signed byte at `0x89d168+index` | 27 | `0x000a4bba` |
| `0x0004fa30` | for `0x4000` stride-`0x10` records beginning at `0x8a03e4`, clear bit 2 in the first dword, clear the low nibble at byte `+0x0e`, and mask the word at `+0x08` with `0x3ff` | 30 | `0x0002b5a8`, `0x0002c836` |
| `0x0007ac10` | zero ten bytes at `0x89798d` | 17 | `0x000ad9a6` |

The reconstruction is [`global_countdown_operations.c`](../src/reconstructed/global_countdown_operations.c), ordinary C with no assembly. The ten-byte fill uses the documented MSVC `memset` intrinsic; the other two operations are direct loops. The pinned MSVC 4.2 `/O2 /MT` candidate maps them to candidate RVAs `0x00001000`, `0x00001020`, and `0x00001040`. The strict unmasked comparison in [the report](global-countdown-operations-byteexact-report.json) matches all 74 reference bytes with zero unmatched candidate bytes.

The absolute addresses are exact instruction evidence only. They do not establish the meaning, ownership, or layout of the memory regions. Historical names, translation-unit membership, and final link order remain unverified.
