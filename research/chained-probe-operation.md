# Chained probe operation (1 function, 102 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16A790` at `0x0016a790` (102 bytes, 3 refs) — chained probe: four operations into the same solved target `0x16a760` walking paired index fields. **Key decode: the first pair is a short-circuit `&&` chain** — the first test's forward jump targets the third sequence, skipping the entire second call (independent `if` forms produce wrong control flow — verified negative); the third stands alone; the fourth pre-increments the base pointer with a named temp reproducing the pre-increment field load. Iteration note: when all axes target the same function, the triangular system degenerates to a single filler and all errs move identically — converged in two iterations.

Reconstruction notes: ordinary C++ in [`chained_probe_operation.cpp`](../src/reconstructed/chained_probe_operation.cpp); no assembly. See [the range manifest](chained-probe-operation-ranges.json) and [the strict report](chained-probe-operation-byteexact-report.json). Historical naming and ownership remain unverified.
