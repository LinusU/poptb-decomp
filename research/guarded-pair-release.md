# Guarded pair release (1 function, 62 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpB130` at `0x0000b130` (62 bytes, 4 refs) — two independent null-guarded release blocks: the first object through a near operation plus the shared teardown `0xef180`, the second through a `(byte-field, 7, 1)` operation into the already-byteexact `0x1b550` target then the same teardown. Key reusable discovery: declaring the callee's formal parameter as **`char`** reproduces MSVC's partial-register argument pattern — `mov al,[esi+0x2f]` interleaved between the pushes with no `movsx`/`movzx` extension — where an `int` formal forces full extension (verified negative) and `unsigned char` produces a different `xor eax,eax` sequence (verified negative). Four forward axes sharing one stub target twice — converged in two iterations.

Reconstruction notes: ordinary C++ in [`guarded_pair_release.cpp`](../src/reconstructed/guarded_pair_release.cpp); no assembly. See [the range manifest](guarded-pair-release-ranges.json) and [the strict report](guarded-pair-release-byteexact-report.json). Historical naming and ownership remain unverified.
