# Shutdown operations (1 function, 52 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op1009e0` at `0x001009e0` (52 bytes) — shutdown-or-reset sequence: when the byte flag at `0x89c6f3` is nonzero, clears it and invokes five argument-free teardown operations in a fixed order; unconditionally ends by invoking a sixth operation with argument `1` (the reference branch target lands on the final `push 1`, proving the last call sits outside the conditional).

Harness note: this six-axis iteration mixes three backward and three forward targets. The working layout nests each filler strictly between its stub and the probe (backward: `[stub][filler]…[probe]` ordered far-to-near; forward: `[probe][filler][stub]` ordered near-to-far) — a triangular system that converged in 4 iterations.

Reconstruction notes: ordinary C++ in [`shutdown_operations.cpp`](../src/reconstructed/shutdown_operations.cpp); no assembly. See [the range manifest](shutdown-operations-ranges.json) and [the strict report](shutdown-operations-byteexact-report.json). Historical naming and ownership remain unverified.
