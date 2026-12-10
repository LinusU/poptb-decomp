# Guarded release call

Status: **raw byte-exact**, 25/25 bytes at `0x00151480`. Names are descriptive.

`ReleaseIfBothPresent` invokes the operation at `0x0015bdd0` with its second argument only when both arguments are nonzero, then cleans the stack argument. A direct-call scan found 41 callers, beginning at RVA `0x00146f1a`.

The reconstruction is [`guarded_release_call.cpp`](../src/reconstructed/guarded_release_call.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the long forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](guarded-release-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](guarded-release-call-ranges.json). Historical naming, ownership semantics, translation-unit membership, and final link order remain unverified.
