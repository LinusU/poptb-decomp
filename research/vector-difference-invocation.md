# Vector difference device invocation

Status: **raw byte-exact**, 99/99 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeDifference` subtracts the first input vector from the second input vector into a three-float stack record. When the low bit of object field `+0x08` is clear, the second and third result lanes are exchanged. It then invokes external table slot `0xd0c7ec` with the object handle at `+0x0c`, the stack record, and zero, mapping a nonzero external result to zero and a zero external result to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fb0`.

The reconstruction is [`vector_difference_invocation.c`](../src/reconstructed/vector_difference_invocation.c), ordinary C++ with no assembly. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference. The strict unmasked comparison in [the report](vector-difference-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
