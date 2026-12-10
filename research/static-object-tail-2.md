# Static object tail call 2

Status: **raw byte-exact**, 10/10 bytes at `0x00029160`. Names are descriptive.

`InvokeStaticObject2` places static object address `0x0065ca38` in `ecx` and tail-calls the downstream operation at `0x00060970`. A direct-call scan found one caller at RVA `0x0001fba1`.

The reconstruction is [`static_object_tail_2.cpp`](../src/reconstructed/static_object_tail_2.cpp), ordinary C++ with no assembly. Modeling the downstream operation as `__fastcall` reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-object-tail-2-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-object-tail-2-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
