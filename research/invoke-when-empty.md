# InvokeWhenEmpty at 0x0000dc70

Status: **raw byte-exact**, 47/47 bytes. 16-aligned, `int3`-delimited entry referenced through a `.data` pointer (census queue).

Recovered behavior: when the argument is zero, loads the pointer global at `0x005d8b8c` and tests the word it points to; when that word is also zero, calls a cdecl target with two arguments — the same pointer global reloaded, and a pointer-array element at `0x00972ba8` indexed by the dword at `0x005d8b88` (the scaled-index load). The reference reloads `0x005d8b8c` twice, which falls out of the natural source order.

Reconstruction notes: ordinary C++ in [`invoke_when_empty.cpp`](../src/reconstructed/invoke_when_empty.cpp); no assembly. Exact on the first shape probe — only the forward call displacement needed one filler iteration. The image-data extern array reproduces all three absolute memory references plus the scaled-index addressing. See [the range manifest](invoke-when-empty-ranges.json) and [the strict report](invoke-when-empty-byteexact-report.json). Historical naming and ownership remain unverified.
