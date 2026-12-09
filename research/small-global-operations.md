# Small global operations

Status: **raw byte-exact**, 40/40 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `GetGlobalDword` at `0x0004bb70` returns dword `0x59cd7c`. A direct-call scan found six callers, beginning at RVA `0x0001d08e`.
- `ClearRecordBit` at `0x00051350` clears bit `0x100` in the first word of the 30-byte indexed record based at `0x5a219c`. A direct-call scan found four callers, beginning at RVA `0x0005dc34`.
- `InvokeIndirectPair` at `0x00126410` passes its object argument and zero through external indirect slot `0xd0c7b0`. A direct-call scan found three callers, beginning at RVA `0x00092f32`.

The reconstruction is [`small_global_operations.c`](../src/reconstructed/small_global_operations.c), ordinary C with no assembly. The harness uses the established spanning-array data placement so global and indirect-slot operands land at their reference absolute addresses; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](small-global-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](small-global-operations-ranges.json). Historical names, data ownership, translation-unit membership, and final link order remain unverified.
