# Near static-object destructor tail call

Status: **raw byte-exact**, 10/10 bytes at `0x0012be80`. Names are descriptive.

`InvokeNearStaticDestructor` places static object address `0x00d05e58` in `ecx` and tail-calls the destructor-like operation at `0x0012bed0`. A direct-call scan found no callers. The adjacent operation at `0x0012be70` pushes this function's address and invokes a registration operation, providing indirect entry evidence consistent with static-destructor bookkeeping.

The reconstruction is [`static_tail_near_2.cpp`](../src/reconstructed/static_tail_near_2.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the short forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-tail-near-2-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-tail-near-2-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
