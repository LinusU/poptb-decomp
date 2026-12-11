# Text convert operation (1 function, 45 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op15b650` at `0x0015b650` (45 bytes) — text conversion wrapper: invokes an eight-argument stdcall import through `0xd0c6b0` with `(0, 0, a, -1, buf, 0x14, 0, 0)` converting into a 20-byte stack buffer (the `-1` length and small buffer strongly suggest a multi-byte text conversion), then passes the buffer to an operation and returns its result. The combined `add esp,0x18` merges the cdecl argument cleanup with the local frame teardown.

Reconstruction notes: ordinary C++ in [`text_convert_operation.cpp`](../src/reconstructed/text_convert_operation.cpp); no assembly. See [the range manifest](text-convert-operation-ranges.json) and [the strict report](text-convert-operation-byteexact-report.json). Historical naming and ownership remain unverified.
