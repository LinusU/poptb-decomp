# Indexed minus-three operation call

Status: **raw byte-exact**, 11/11 bytes at `0x00165860`. Names are descriptive.

`InvokeIndexedMinus3` invokes the operation at `0x00165550` with the signed dword constant `-3` and cleans the stack argument. A direct-call scan found 1 callers, beginning at RVA `0x015d753`.

The reconstruction is [`minus_three_call.cpp`](../src/reconstructed/minus_three_call.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](minus-three-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](minus-three-call-ranges.json). Historical naming, operation semantics, translation-unit membership, and final link order remain unverified.
