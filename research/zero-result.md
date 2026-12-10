# Zero result operation

Status: **raw byte-exact**, 3/3 bytes at `0x000a59e0`. Names are descriptive.

`ReturnZero` is a compact operation returning zero. A direct-call scan found 3 callers, beginning at RVA `0x000a3d37`.

The reconstruction is [`zero_result.cpp`](../src/reconstructed/zero_result.cpp), ordinary C++ with no assembly. The strict unmasked comparison in [the report](zero-result-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](zero-result-ranges.json). Historical naming, translation-unit membership, and final link order remain unverified.
