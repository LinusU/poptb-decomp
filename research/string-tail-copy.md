# String tail copy (1 function, 43 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op161D50` at `0x00161d50` (43 bytes, 4 refs) — when the offset parameter is nonzero, copies the nul-terminated string including its terminator into the tail at `p1+p2` through the backward memory operation, with the length from the inlined `strlen` intrinsic (`#pragma intrinsic(strlen)` reproduces MSVC's `repne scasb` sequence exactly, including the `not ecx` producing length+1). Newly confirmed reusable fact: MSVC 4.2 inlines `strlen` under `/O2` with the pragma, matching the reference sequence byte-for-byte — several other scan entries carry the same `f2ae` pattern. Single backward axis, converged in two iterations with the sign-inverted pre-probe filler.

Reconstruction notes: ordinary C++ in [`string_tail_copy.cpp`](../src/reconstructed/string_tail_copy.cpp); no assembly. See [the range manifest](string-tail-copy-ranges.json) and [the strict report](string-tail-copy-byteexact-report.json). Historical naming and ownership remain unverified.
