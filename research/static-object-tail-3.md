# Static object tail call 3

Status: **raw byte-exact**, 10/10 bytes at `0x0001cdb0`. Names are descriptive.

`InvokeStaticObject3` places static object address `0x005fe2f0` in `ecx` and tail-calls the downstream operation at `0x0002cfd0`. A direct-call scan found no direct callers, consistent with indirect static-object bookkeeping.

The reconstruction is [`static_object_tail_3.cpp`](../src/reconstructed/static_object_tail_3.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-object-tail-3-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-object-tail-3-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
