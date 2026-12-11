# Mode-flag invoke operation (1 function, 53 bytes)

Status: **raw byte-exact**, direct caller evidence (13 references).

- `InvokeB9150` at `0x000b9150` (53 bytes) — when bit 0 of the byte at `0x00895dd6` is set, forwards five arguments to an operation at `0x000b9190` (only 15 bytes forward of the call site — the converged filler is 11 bytes, the smallest viable gap): the dword at `0x00895dd4`, a word loaded from the stride-**18** table at `0x005a8858` indexed by the sign-extended byte at `0x00895de0`, the byte at `0x00895de5`, and the constants 0 and 1. Key codegen facts: writing the index arithmetic as `idx*18` reproduces the factorization exactly — MSVC doubles the index with `add eax,eax` then folds the remaining ×9 into `[eax+eax*8+disp]` addressing, and getting this decomposition right also fixed the byte-in-al load and the argument push interleaving as downstream effects (the earlier ×16 and precomputed-double forms each produced different but consistent wrong schedules). The callee's typed `short`/`unsigned char` parameters reproduce the partial-register pushes.

Reconstruction notes: ordinary C++ in [`mode_invoke_operation.cpp`](../src/reconstructed/mode_invoke_operation.cpp); no assembly. See [the range manifest](mode-invoke-operation-ranges.json) and [the strict report](mode-invoke-operation-byteexact-report.json). Historical naming and ownership remain unverified.
