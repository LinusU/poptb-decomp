# Framed lookup operations

Status: **raw byte-exact**, 94/94 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `LookupSmallIndex` at `0x0015e0e0` uses a signed small-index fast path: when the first argument is below `0x14`, it adds `0x1c` and calls the helper at `0x0015e010`; otherwise it adds `0x20` to the second argument and calls external indirect slot `0xd0c6f0`. A direct-call scan found two callers, beginning at RVA `0x0015e3bf`.
- `LookupBoundedIndirect` at `0x0015e110` uses the same inclusive pointer bounds as the adjacent bounded lookup. Inside the range it arithmetic-shifts the stride difference, adds `0x1c`, and invokes the framed indexed operation at `0x0015e080`; outside the range it adds `0x20` and calls external indirect slot `0xd0c680`. A direct-call scan found ten callers, beginning at RVA `0x0015ace2`.

The reconstructions are [`framed_small_index_lookup.c`](../src/reconstructed/framed_small_index_lookup.c) and [`framed_bounded_indirect_lookup.c`](../src/reconstructed/framed_bounded_indirect_lookup.c), ordinary C with no assembly. Both were compiled `/O2 /MT /Oy-` to reproduce the reference frame-pointer form. Harness-only padding places each downstream helper at the reference displacement; padding and empty downstream stubs are layout scaffolding, not reconstructed logic. Controlled data placement gives indirect slots their reference absolute addresses and is harness evidence only.

The strict unmasked comparisons in [the small-index report](framed-small-index-lookup-byteexact-report.json) and [the bounded-indirect report](framed-bounded-indirect-lookup-byteexact-report.json) have zero unmatched bytes, with mappings in the corresponding range manifests. Historical names, helper semantics, translation-unit membership, and final link order remain unverified.
