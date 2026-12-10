# Tail call at 0x001786f0

Status: **raw byte-exact**, 5/5 bytes at `0x001786f0`. Names are descriptive.

`TailCall1786F0` tail-calls the operation at `0x00184ff0`. A direct-call scan found no direct callers; the aligned padding-surrounded entry provides location evidence, with indirect use remaining plausible.

The reconstruction is [`tail_call_1786f0.cpp`](../src/reconstructed/tail_call_1786f0.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](tail-call-1786f0-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](tail-call-1786f0-ranges.json). Historical naming and ownership remain unverified.
