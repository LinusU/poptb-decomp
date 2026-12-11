# Stride table scan (1 function, 81 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op49000` at `0x00049000` (81 bytes) — flag-byte bit clear through memory-and, one-argument operation, sign-extended byte global load, then the stride-table index `base + x*3173` — **literal multiplication by 3173 reproduces MSVC's five-link pure-lea decomposition chain exactly** (3173 = 1+4×793, 793 = 1+8×99, 99 = 9×11, 11 = 1+2×5, 5 = 1+4), contrasting with the ×429 case documented in [the stride-leaf blocker](stride-leaf-blocker.md) where MSVC prefers a shift-sub form — the decomposition choice is constant-dependent, so affine strided indexing is reachable whenever the constant lacks a cheap shift-sub factorization. Conditional word zeroing with a three-argument cdecl operation inside the positive test, tail one-argument operation. Three forward axes converged in two iterations.

Reconstruction notes: ordinary C++ in [`stride_table_scan.cpp`](../src/reconstructed/stride_table_scan.cpp); no assembly. See [the range manifest](stride-table-scan-ranges.json) and [the strict report](stride-table-scan-byteexact-report.json). Historical naming and ownership remain unverified.
