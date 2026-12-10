# InvokeFlaggedOperation (0x000c3520)

Status: **raw byte-exact**, 31/31 bytes at `[0x000c3520,0xc353f)`.

Entry evidence: **embedded pointer** in `.data` at RVA `0x001d7c98` inside a `{2, 0x135, ptr, 0, 0}` record, consistent with a command/handler table entry; 16-aligned entry preceded by `int3` padding.

Behavior: tests bit `0x40` of the byte at `0x00895daa`; when clear it invokes `0x0005a3c0` with argument 2 and returns, otherwise it invokes `0x000c3340` with argument 0.

Reconstruction notes: ordinary C++ in [`flagged_operation_invoke.cpp`](../src/reconstructed/flagged_operation_invoke.cpp); no assembly. Direct absolute memory access uses the extern image-data array. Harness-only filler arrays reproduce the backward call displacements, and the filler sizes independently corroborate the reference target spacing where targets are shared; filler and stubs are layout scaffolding. See [the range manifest](flagged-operation-invoke-ranges.json) and [the strict report](flagged-operation-invoke-byteexact-report.json). Historical naming and ownership remain unverified.
