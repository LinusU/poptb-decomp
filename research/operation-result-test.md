# Operation result test

Status: **raw byte-exact**, 28/28 bytes at `0x00146e80`. The operation names are descriptive; no historical ownership or allocation-API attribution is claimed.

`InvokeOperationTest` invokes the three-argument operation at `0x00146e20` with its first argument, a zero middle argument, and its second argument. It returns one when the downstream dword result is zero and zero otherwise. A direct-call scan found three callers, beginning at RVA `0x00128328`.

The reconstruction is [`operation_result_test.cpp`](../src/reconstructed/operation_result_test.cpp), ordinary C++ with no assembly. Storing the downstream result in an unsigned local and writing the test as `result == 0` is required: MSVC 4.2 then emits the reference's `cmp eax,1` / `sbb eax,eax` / `neg eax` conversion. A direct unsigned `< 1` expression instead uses an `mov`/`adc` form.

Harness-only volatile filler places the empty downstream stub exactly `0x60` bytes before the reconstructed wrapper. The filler and stub are layout scaffolding only. The linked map places the stub at candidate RVA `0x00001000` and the wrapper at candidate RVA `0x00001060`. The strict unmasked comparison in [the report](operation-result-test-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](operation-result-test-ranges.json). Historical naming, downstream semantics, translation-unit membership, and final whole-image link order remain unverified.
