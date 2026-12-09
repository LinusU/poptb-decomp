# Indirect and tail operations

Status: **raw byte-exact**, 50/50 bytes across three functions. Names are descriptive; no historical ownership is claimed.

- `ModeRangePredicate` at `0x00093210` tests whether the dword at `0x89bc6a` is in the signed range 9 through 11. It returns one inside the range and zero otherwise. A disassembly direct-call scan found 351 callers, beginning at RVA `0x0000d924`.
- `InvokeIndirectBoolean` at `0x00126370` passes one cdecl argument through external indirect slot `0xd0c7a4` and returns `-1` when the result is zero and zero otherwise (`cmp eax,1; sbb eax,eax`). A direct-call scan found 76 callers, beginning at RVA `0x0000c755`.
- `TailVirtual1` at `0x001274f0` reloads its cdecl object argument as a thiscall receiver and tail-dispatches virtual slot `+0x04`. A direct-call scan found 16 callers, beginning at RVA `0x000112a4`.

The range predicate uses a volatile read of the externally mutable mode dword to preserve the single-load form observed in the reference. The reconstruction is [`indirect_tail_operations.c`](../src/reconstructed/indirect_tail_operations.c), ordinary C++ with no assembly. The harness uses the established spanning-array data placement so the indirect-slot memory operand is exactly `0xd0c7a4`; that placement is harness evidence only. The strict unmasked comparison in [the report](indirect-tail-operations-byteexact-report.json) has zero unmatched bytes, with mappings in [the range manifest](indirect-tail-operations-ranges.json). Historical names, exact external-slot ownership, translation-unit membership, and final link order remain unverified.
