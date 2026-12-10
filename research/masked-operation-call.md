# Masked operation call

Status: **raw byte-exact**, 24/24 bytes at `0x0015c7b0`. The names are descriptive.

`InvokeMaskedOperation` clears bit `0x00080000` in its second dword argument, forwards both arguments to the operation at `0x0015c770`, returns the downstream result, and cleans eight argument bytes. A direct-call scan found one caller at RVA `0x001617ba`.

The reconstruction is [`masked_operation_call.cpp`](../src/reconstructed/masked_operation_call.cpp), ordinary C++ with no assembly. Harness-only filler places the empty downstream stub exactly `0x40` bytes before the wrapper; filler and stub are layout scaffolding only. The strict unmasked comparison in [the report](masked-operation-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](masked-operation-call-ranges.json). Historical naming, semantics, translation-unit membership, and final link order remain unverified.
