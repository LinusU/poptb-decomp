# StoreAndInvokePair (0x000c5cd0)

Status: **raw byte-exact**, 31/31 bytes at `[0x000c5cd0,0xc5cef)`.

Entry evidence: **1 direct caller** at `0x00058ac8`; 16-aligned entry preceded by `int3` padding.

Behavior: stores 1 in the dword at `0x0059d104` and invokes the downstream operations at `0x00059940` and `0x0005a3c0`, each with argument 0.

Reconstruction notes: ordinary C++ in [`store_invoke_pair.cpp`](../src/reconstructed/store_invoke_pair.cpp); no assembly. Direct absolute memory access uses the extern image-data array. Harness-only filler arrays reproduce the backward call displacements, and the filler sizes independently corroborate the reference target spacing where targets are shared; filler and stubs are layout scaffolding. See [the range manifest](store-invoke-pair-ranges.json) and [the strict report](store-invoke-pair-byteexact-report.json). Historical naming and ownership remain unverified.
