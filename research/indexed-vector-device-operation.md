# Indexed vector device operation

Status: **raw byte-exact**, 245/245 bytes. The entry VA `0x0016fb10` is embedded at `.rdata` RVA `0x00193fa4`. Names are descriptive; no historical ownership is claimed.

`InvokeIndexedVector` validates the index against object field `+0x04`. In its primary vector mode it can first invoke the already reconstructed `InvokeIndexedDifference` member, copies the first vector in the flag-selected component order, and invokes external slot `0xd0c7f4`. In its alternate mode it copies the second vector triple and invokes external slot `0xd0c7f8`. External-call failures share a `-1` exit; successful invocations return zero.

The reconstruction is [`indexed_vector_device_operation.c`](../src/reconstructed/indexed_vector_device_operation.c), ordinary C++ with no assembly. The candidate links this translation unit before the existing [`indexed_vector_difference_invocation.c`](../src/reconstructed/indexed_vector_difference_invocation.c), placing the helper exactly `0x100` bytes after the caller as in the reference. Consequently the internal relative call, the external memory operands, the sparse conditional structure, and all epilogues compare exactly.

The 245-byte range includes the complete terminal `ret 0x18` instruction; the original task's 243-byte estimate stopped inside that instruction. The strict unmasked comparison in [the report](indexed-vector-device-operation-byteexact-report.json) also revalidates the helper over its corrected 106-byte range. Historical names, exact structure ownership, translation-unit membership, and final link order beyond this adjacent pair remain unverified.
