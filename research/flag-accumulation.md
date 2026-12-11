# Flag accumulation (1 function, 87 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op126A20` at `0x00126a20` (87 bytes, 2 refs) — flag-accumulation leaf: six operations into the same solved target `0x126a10` with immediates 0xb8/0x38/0x9d/0x1d/0x36/0x2a, or-combined into an accumulator that doubles itself after the second and fourth operations (`r|=T(x); r+=r` reproducing the `or esi,eax / add esi,esi` pairs exactly — a shift would compile differently). Degenerate single-target iteration (same geometry as [`chained-probe-operation`](chained-probe-operation.md)) converged in two rounds.

Reconstruction notes: ordinary C++ in [`flag_accumulation.cpp`](../src/reconstructed/flag_accumulation.cpp); no assembly. See [the range manifest](flag-accumulation-ranges.json) and [the strict report](flag-accumulation-byteexact-report.json). Historical naming and ownership remain unverified.
