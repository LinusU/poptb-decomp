# Triple-zero operation call

Status: **raw byte-exact**, 15/15 bytes at `0x00126ff0`. Names are descriptive.

`InvokeTripleZero` invokes the operation at `0x00126e90` with three zero dword arguments and cleans twelve argument bytes. A direct-call scan found 2 callers, beginning at RVA `0x0126db0`.

The reconstruction is [`triple_zero_call.cpp`](../src/reconstructed/triple_zero_call.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](triple-zero-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](triple-zero-call-ranges.json). Historical naming, operation semantics, translation-unit membership, and final link order remain unverified.
