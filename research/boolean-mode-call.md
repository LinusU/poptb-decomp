# Boolean mode call

Status: **raw byte-exact**, 19/19 bytes at `0x001231c0`. The operation names are descriptive; no historical ownership is claimed.

`InvokeProcessMode` compares its byte argument with one using unsigned ordering, converts the result to a byte-sized nonzero test using `sbb al,al` and `inc al`, passes that mode byte to the operation at `0x00122c00`, and cleans the stack argument. A direct-call scan found 18 callers, beginning at RVA `0x00010e7c`.

The reconstruction is [`boolean_mode_call.cpp`](../src/reconstructed/boolean_mode_call.cpp), ordinary C++ with no assembly. Modeling the downstream mode parameter as `unsigned char` is required: a wider type makes MSVC use dword `sbb`/`inc` instructions instead of the reference byte forms. Harness-only volatile filler places the empty downstream stub exactly `0x5c0` bytes before the reconstructed wrapper; the filler and stub are layout scaffolding only.

The linked map places `ProcessMode` at candidate RVA `0x00001000` and `InvokeProcessMode` at candidate RVA `0x000015c0`. The strict unmasked comparison in [the report](boolean-mode-call-byteexact-report.json) covers only the reconstructed 19-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](boolean-mode-call-ranges.json). Historical naming, mode semantics, translation-unit membership, and final whole-image link order remain unverified.
