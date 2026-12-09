# Paired scalar device invocation

Status: **raw byte-exact**, 34/34 bytes. Names are descriptive; no historical ownership is claimed.

`InvokePairedScalar` invokes external table slot `0xd0c7e8` with the object handle at `+0x0c`, the first argument, zero, and the second argument. A nonzero external result maps to zero and a zero external result maps to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fc0`.

The reconstruction is [`paired_scalar_device_invocation.c`](../src/reconstructed/paired_scalar_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](paired-scalar-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
