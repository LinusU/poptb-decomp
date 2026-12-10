# InvokeThreeOperations (0x0016b460)

Status: **raw byte-exact**, 31/31 bytes at `[0x0016b460,0x16b47f)`.

Entry evidence: 16-aligned entry followed by `int3` padding after the final `ret`; no direct callers found, consistent with indirect use.

Behavior: invokes three downstream operations in sequence: `0x00165990` with `0xa`, `0x00163ae0` with `0x16`, and `0x0015d5a0` with 3.

Reconstruction notes: ordinary C++ in [`three_operation_invoke.cpp`](../src/reconstructed/three_operation_invoke.cpp); no assembly. Direct absolute memory access uses the extern image-data array. Harness-only filler arrays reproduce the backward call displacements, and the filler sizes independently corroborate the reference target spacing where targets are shared; filler and stubs are layout scaffolding. See [the range manifest](three-operation-invoke-ranges.json) and [the strict report](three-operation-invoke-byteexact-report.json). Historical naming and ownership remain unverified.
