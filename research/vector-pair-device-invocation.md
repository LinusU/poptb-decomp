# Vector pair device invocation

Status: **raw byte-exact**, 146/146 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeVectorPair` first invokes virtual slot zero. If that predicate succeeds, it copies two input three-float records into adjacent stack records. When the low bit of object field `+0x08` is clear, the second and third lanes of both records are exchanged. It then invokes external table slot `0xd0c7d4` with the object handle at `+0x0c`, the two stack records, and zero, mapping a nonzero external result to zero and a zero external result to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fd0`.

The reconstruction is [`vector_pair_device_invocation.c`](../src/reconstructed/vector_pair_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](vector-pair-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
