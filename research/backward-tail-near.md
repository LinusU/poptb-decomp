# Near backward tail call

Status: **raw byte-exact**, 5/5 bytes at `0x00011780`. Names are descriptive.

`InvokeBackwardTail` is a tail call to the operation at `0x00011660`. A direct-call scan found no direct callers; the aligned entry and surrounding padding provide location evidence, with indirect use remaining plausible.

The reconstruction is [`backward_tail_near.cpp`](../src/reconstructed/backward_tail_near.cpp), ordinary C++ with no assembly. The downstream stub is placed before the wrapper and harness-only filler reproduces the reference's short backward jump displacement. The strict unmasked comparison in [the report](backward-tail-near-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](backward-tail-near-ranges.json). Historical naming, ownership, translation-unit membership, and final link order remain unverified.
