# Object indirect operation

Status: **raw byte-exact**, 10/10 bytes. The names are descriptive; no historical ownership is claimed.

`InvokeObjectIndirect` at `0x0012bd90` is a thiscall-shaped leaf. It loads the pointer at object offset zero, passes it through external indirect slot `0xd0c7a4`, and returns the result. The pinned export records seven references; disassembly shows multiple tail jumps to the entry, beginning at RVA `0x000fc8a2`.

The reconstruction is [`object_indirect_operation.c`](../src/reconstructed/object_indirect_operation.c), ordinary C++ with no assembly. The harness uses the established spanning-array data placement so the indirect-slot memory operand is exactly `0xd0c7a4`; that placement is harness evidence only. The strict unmasked comparison in [the report](object-indirect-operation-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-indirect-operation-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.
