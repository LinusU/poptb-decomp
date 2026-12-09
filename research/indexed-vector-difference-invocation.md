# Indexed vector difference device invocation

Status: **raw byte-exact**, 106/106 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeIndexedDifference` subtracts the first input vector from the second input vector into a three-float stack record. When the low bit of object field `+0x08` is clear, the second and third result lanes are exchanged. It then invokes external table slot `0xd0c7f0` with the object handle at `+0x0c`, the index argument, zero, and the stack record. A nonzero external result maps to zero and a zero external result maps to `-1`.

The entry is not embedded directly in `.rdata`; it is anchored by the direct `call rel32` at RVA `0x0016fb4d` inside the larger `0x0016fb10` device operation. Its end is also bounded by int3 padding before the independently embedded `0x0016fc80` entry.

The reconstruction is [`indexed_vector_difference_invocation.c`](../src/reconstructed/indexed_vector_difference_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](indexed-vector-difference-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.


The 106-byte range includes the complete terminal `ret 0x0c` instruction; the earlier 104-byte range stopped inside that instruction. The object-layout spelling now exposes field `+0x04` explicitly while preserving the same binary layout used by the indexed vector caller.
