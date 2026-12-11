# Struct copy invoke (1 function, 59 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op127CD0` at `0x00127cd0` (59 bytes, 4 refs) — copies a 16-byte struct parameter into a stack local with an inlined four-dword copy (MSVC reuses the source pointer register for the final load exactly as the naive assignment produces), invokes a no-argument thiscall member on the local, then a one-argument thiscall member on the global object at `0xd05ae0` passing the local address. Both member calls reproduce MSVC's thiscall byte pattern naturally through genuine C++ classes. Two coupled forward axes differing by only 63 bytes — converged in two iterations with the triangular residual update (`fF` corrects by `errs[0]-errs[1]`).

Reconstruction notes: ordinary C++ in [`struct_copy_invoke.cpp`](../src/reconstructed/struct_copy_invoke.cpp); no assembly. See [the range manifest](struct-copy-invoke-ranges.json) and [the strict report](struct-copy-invoke-byteexact-report.json). Historical naming and ownership remain unverified.
