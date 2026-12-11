# List teardown operation (1 function, 62 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `OpA9bf0` at `0x000a9bf0` (62 bytes) — two-phase teardown: if the global at `0x98e7f0` is nonzero, passes it to an operation; then if the global at `0x98e7f4` is nonzero, iterates the linked chain through field `+6` — reading the next pointer before each call, storing it back into the global after, continuing while nonzero — passing each node to the same operation. Both call sites share one target so the single-axis iteration converged in one round.

Reconstruction notes: ordinary C++ in [`list_teardown_operation.cpp`](../src/reconstructed/list_teardown_operation.cpp); no assembly. See [the range manifest](list-teardown-operation-ranges.json) and [the strict report](list-teardown-operation-byteexact-report.json). Historical naming and ownership remain unverified.
