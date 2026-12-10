# Registration result operation

Status: **raw byte-exact**, 19/19 bytes at `0x0015bbc0`. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

`InvokeRegistration` forwards one dword argument to the operation at `0x0015bb30`. It returns `-1` when that result is zero and zero otherwise. A direct-call scan found 16 callers, beginning at RVA `0x000115ec`.

The reconstruction is [`registration_result.cpp`](../src/reconstructed/registration_result.cpp), ordinary C++ with no assembly. Writing the conversion as `result == 0 ? -1 : 0` reproduces MSVC 4.2's compact `cmp eax,1` / `sbb eax,eax` form exactly. Harness-only volatile filler places the empty downstream stub exactly `0x90` bytes before the reconstructed wrapper; the filler and stub are layout scaffolding only.

The linked map places the stub at candidate RVA `0x00001000` and the wrapper at candidate RVA `0x00001090`. The strict unmasked comparison in [the report](registration-result-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](registration-result-ranges.json). Historical naming, registration semantics, translation-unit membership, and final whole-image link order remain unverified.
