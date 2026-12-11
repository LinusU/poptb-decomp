# Buffered invoke operation (1 function, 52 bytes)

Status: **raw byte-exact**, direct caller evidence (14 references).

- `InvokeBuf126500` at `0x00126500` (52 bytes) — sibling of `InvokeBuf126480` solved in the previous batch: same 260-byte stack buffer, same three-argument formatter target (`0x00125e00` — the fillers converged independently to matching geometry), same stdcall import-indirect invocation, but through the neighboring pointer at `0x00d0c7bc` and returning the raw `-1`/`0` mask rather than the normalized boolean. The return form `(r==0) ? -1 : 0` reproduces `cmp eax,1; sbb eax,eax` with no `inc`/`neg` normalization; the `(r==-1)` forms verified negative.

Reconstruction notes: ordinary C++ in [`invoke_buf_operation.cpp`](../src/reconstructed/invoke_buf_operation.cpp); no assembly. See [the range manifest](invoke-buf-operation-ranges.json) and [the strict report](invoke-buf-operation-byteexact-report.json). Historical naming and ownership remain unverified.
