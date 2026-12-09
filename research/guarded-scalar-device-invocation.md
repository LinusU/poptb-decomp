# Guarded scalar device invocation

Status: **raw byte-exact**, 52/52 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeGuardedScalar` first invokes virtual slot zero. If that predicate succeeds, it invokes external table slot `0xd0c7d0` with the object handle at `+0x0c`, zero, one, and the scalar argument. A nonzero external result maps to zero and a zero external result maps to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fa0`.

The reconstruction is [`guarded_scalar_device_invocation.c`](../src/reconstructed/guarded_scalar_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](guarded-scalar-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
