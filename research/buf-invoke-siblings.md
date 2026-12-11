# Buffer-invoke siblings (4 functions, 206 bytes)

Status: **raw byte-exact** for all four ranges, direct caller evidence each.

Four siblings of the already-reconstructed `InvokeBuf126480`/`InvokeBuf126500` family, all sharing the same preparation helper at `0x125e00` and invoking different import slots:

- `Op1262a0` at `0x001262a0` (42 bytes) — prepares the shared static buffer at `0xd05420` then invokes the stdcall import at `0xd0c790` with `(buffer, 0)`; returns -1 when the result is zero.
- `Op1262d0` at `0x001262d0` (40 bytes) — same preparation, one-argument invoke of the import at `0xd0c764`.
- `Op1263d0` at `0x001263d0` (60 bytes) — uses a local 260-byte buffer instead and invokes the import at `0xd0c7ac` with `(buf, *(int*)(buf+0x10c))` — passing back a dword the preparation helper wrote into the buffer.
- `Op1264c0` at `0x001264c0` (64 bytes) — local-buffer invoke of the same import slot `0xd0c7a8` as `InvokeBuf126480`, but returns 0 on -1 and otherwise masks the result with `0x10`.

All four use the volatile-indirect idiom (`*(FP volatile *)&image_data[x]`) documented in `forward-guard-operations.md` and each converged in a single displacement iteration — the sibling-copying workflow continues to be the highest-yield strategy.

Reconstruction notes: ordinary C++ in [`buf_invoke_siblings.cpp`](../src/reconstructed/buf_invoke_siblings.cpp); no assembly. See [the range manifest](buf-invoke-siblings-ranges.json) and [the strict report](buf-invoke-siblings-byteexact-report.json). Historical naming and ownership remain unverified.
