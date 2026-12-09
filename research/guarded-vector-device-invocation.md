# Guarded vector device invocation

Status: **raw byte-exact**, 154/154 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeGuardedVector` first invokes virtual slot zero. If that predicate succeeds and the third argument is zero while the fourth is nonzero, it invokes virtual slot `+0x78` with the first argument and input vector; a nonzero result rejects the operation. It then copies the input three-float vector into a stack record, exchanging the second and third lanes when the low bit of object field `+0x08` is clear. Finally it invokes external table slot `0xd0c7d8` with the object handle at `+0x0c`, the stack record, and zero, mapping a nonzero external result to zero and a zero external result to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fc8`.

The reconstruction is [`guarded_vector_device_invocation.c`](../src/reconstructed/guarded_vector_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](guarded-vector-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
