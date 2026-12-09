# Vector block device invocation

Status: **raw byte-exact**, 112/112 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeVectorBlock` copies an input three-float vector into a 16-byte stack block whose first dword is `0x10`. When the first argument is nonzero it invokes external table slot `0xd0c7e0` with the object handle at `+0x0c`, that argument, zero, and the block. Otherwise it invokes the same slot with zero, one, and the block. A nonzero external result maps to zero and a zero external result maps to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193f90`.

The reconstruction is [`vector_block_device_invocation.c`](../src/reconstructed/vector_block_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](vector-block-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
