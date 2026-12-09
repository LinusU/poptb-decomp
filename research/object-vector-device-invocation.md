# Object vector device invocation

Status: **raw byte-exact**, 90/90 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeObjectVector` copies the leading three-float vector from the input record into a stack record, exchanging the second and third lanes when the low bit of object field `+0x08` is clear. It then invokes external table slot `0xd0c7e4` with the object handle at `+0x0c`, the first argument, zero, the stack vector, and the input-record fields `+0x18` and `+0x1c`. A nonzero external result maps to zero and a zero external result maps to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fa8`.

The reconstruction is [`object_vector_device_invocation.c`](../src/reconstructed/object_vector_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](object-vector-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
