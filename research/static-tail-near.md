# Near static-object constructor tail call

Status: **raw byte-exact**, 10/10 bytes at `0x0012be60`. Names are descriptive.

`InvokeNearStaticConstructor` places static object address `0x00d05e58` in `ecx` and tail-calls the constructor-like operation at `0x0012be90`. A direct-call scan found one caller at RVA `0x0012be50`; the adjacent preceding operation passes the following related wrapper address to a registration operation, so this pair is consistent with static-object construction/destruction bookkeeping.

The reconstruction is [`static_tail_near.cpp`](../src/reconstructed/static_tail_near.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the short forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-tail-near-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-tail-near-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
