# String operation wrapper

Status: **raw byte-exact**, 43/43 bytes at `0x0012a2b0`. Names are descriptive.

`MeasureAndInvokeString` measures its string argument with the MSVC inline `strlen` expansion, then invokes the object operation at `0x0012a080` with the original first argument, constant mode one, the string pointer, and the measured length. It uses the observed receiver-in-`ecx` convention with two stack arguments. A direct-call scan found 2 callers, beginning at RVA `0x0120e12`.

The reconstruction is [`string_operation_wrapper.cpp`](../src/reconstructed/string_operation_wrapper.cpp), ordinary C++ using the C library interface with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](string-operation-wrapper-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](string-operation-wrapper-ranges.json). Historical naming, string semantics, inheritance, translation-unit membership, and final link order remain unverified.
