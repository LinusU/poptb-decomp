# Static object tail call

Status: **raw byte-exact**, 10/10 bytes at `0x0001fb10`. Names are descriptive.

`InvokeStaticObject` places static object address `0x005fe2f0` in `ecx` and tail-calls the downstream operation at `0x0002d380`. A direct-call scan found 2 callers, beginning at RVA `0x0001892c`.

The reconstruction is [`static_object_tail.cpp`](../src/reconstructed/static_object_tail.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-object-tail-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-object-tail-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
