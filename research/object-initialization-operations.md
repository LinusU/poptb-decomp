# Object initialization operations

Status: **raw byte-exact**, 33/33 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `GetGlobalObject` at `0x00125d00` tests byte `0x5e05e8`; when it is zero it calls the initializer at `0x001261b0`, then returns address `0x5e05e8`. A direct-call scan found three callers, beginning at RVA `0x00125e0e`.
- `InvokeFixedZero` at `0x00126dd0` passes zero to a thiscall-shaped method at `0x0012d430` with fixed receiver address `0xd0595c`. A direct-call scan found four callers, beginning at RVA `0x000111a3`.

The reconstructions are [`lazy_global_object.c`](../src/reconstructed/lazy_global_object.c) and [`fixed_zero_invocation.cpp`](../src/reconstructed/fixed_zero_invocation.cpp), ordinary C/C++ with no assembly. Harness-only padding places each downstream stub at the reference displacement. The padding and empty downstream stubs are layout scaffolding, not reconstructed logic. The lazy getter harness uses controlled data placement for byte `0x5e05e8`; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked comparisons in [the lazy report](lazy-global-object-byteexact-report.json) and [the fixed-invocation report](fixed-zero-invocation-byteexact-report.json) have zero unmatched bytes, with mappings in [this manifest](lazy-global-object-ranges.json) and [this manifest](fixed-zero-invocation-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.
