# Object state reset

Status: **raw byte-exact**, 21/21 bytes at `0x00127500`. Names are descriptive.

`ResetState` invokes the base reset operation at `0x00127320` using the observed receiver-in-`ecx` convention, then clears dword fields at object offsets `+0xc`, `+0x10`, and `+0x14`. A direct-call scan found 2 callers, beginning at RVA `0x001168b`.

The reconstruction is [`object_state_reset.cpp`](../src/reconstructed/object_state_reset.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](object-state-reset-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-state-reset-ranges.json). Historical naming, inheritance, object semantics, translation-unit membership, and final link order remain unverified.
