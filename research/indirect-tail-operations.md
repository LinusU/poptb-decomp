# Indirect and tail operations

Status: **raw byte-exact**, 26/26 bytes across two functions. Names are descriptive; no historical ownership is claimed.

- `InvokeIndirectBoolean` at `0x00126370` passes one cdecl argument through external indirect slot `0xd0c7a4` and returns `-1` when the result is zero and zero otherwise (`cmp eax,1; sbb eax,eax`). A direct-call scan found 76 callers, beginning at RVA `0x0000c755`.
- `TailVirtual1` at `0x001274f0` reloads its cdecl object argument as a thiscall receiver and tail-dispatches virtual slot `+0x04`. A direct-call scan found 16 callers, beginning at RVA `0x000112a4`.

The reconstruction is [`indirect_tail_operations.c`](../src/reconstructed/indirect_tail_operations.c), ordinary C++ with no assembly. The harness uses the established spanning-array data placement so the indirect-slot memory operand is exactly `0xd0c7a4`; that placement is harness evidence only. The strict unmasked comparison in [the report](indirect-tail-operations-byteexact-report.json) has zero unmatched bytes, with mappings in [the range manifest](indirect-tail-operations-ranges.json). Historical names, exact external-slot ownership, translation-unit membership, and final link order remain unverified.
