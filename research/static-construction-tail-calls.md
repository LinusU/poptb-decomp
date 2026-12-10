# Static construction tail-call batch

Status: **raw byte-exact**, 40/40 bytes across four adjacent wrappers at `0x000b6750`, `0x000b6760`, `0x000b6790`, and `0x000b67a0`. Names are descriptive.

Each wrapper places a different static object address in `ecx` and tail-calls the shared constructor-like operation at `0x000ff560`:

- `InvokeStaticConstructionA`: object `0x009910e8`, reference `0x000b6750`
- `InvokeStaticConstructionB`: object `0x009bc1d8`, reference `0x000b6760`
- `InvokeStaticConstructionC`: object `0x00991078`, reference `0x000b6790`
- `InvokeStaticConstructionD`: object `0x009bc1c0`, reference `0x000b67a0`

A direct-call scan found no direct callers for these entries, consistent with indirect static-construction bookkeeping. Their reference spacing (`+0x10`, `+0x40`, `+0x50` from the first entry) was reproduced in the harness so all four independent tail displacements resolve to the same downstream stub.

The reconstruction is [`static_construction_tail_calls.cpp`](../src/reconstructed/static_construction_tail_calls.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jumps. Harness-only filler reproduces the forward displacements; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-construction-tail-calls-byteexact-report.json) has zero unmatched bytes, with the mappings in [the range manifest](static-construction-tail-calls-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
