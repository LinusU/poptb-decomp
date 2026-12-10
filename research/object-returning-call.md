# Object-returning operation call

Status: **raw byte-exact**, 12/12 bytes at `0x0016e7b0`. Names are descriptive.

`InvokeOperation` invokes the object operation at `0x0016e630` using the observed receiver-in-`ecx` convention, then returns the original object pointer. A direct-call scan found one caller at RVA `0x0016ccfe`.

The reconstruction is [`object_returning_call.cpp`](../src/reconstructed/object_returning_call.cpp), ordinary C++ with no assembly. Harness-only filler places the empty downstream stub exactly `0x180` bytes before the wrapper; filler and stub are layout scaffolding only. The strict unmasked comparison in [the report](object-returning-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-returning-call-ranges.json). Historical naming, object semantics, translation-unit membership, and final link order remain unverified.
