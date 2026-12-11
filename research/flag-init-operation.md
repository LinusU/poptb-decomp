# Flag init operation (1 function, 41 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op7e500` at `0x0007e500` (41 bytes) — one-shot initialization gate: when bit 2 of the flag byte at `0x5fc9f4` is clear, sets it through the dword or-mask, writes 1 to the dword at `0x985ab0`, and invokes a three-argument operation with zero arguments.

Reconstruction notes: ordinary C++ in [`flag_init_operation.cpp`](../src/reconstructed/flag_init_operation.cpp); no assembly. See [the range manifest](flag-init-operation-ranges.json) and [the strict report](flag-init-operation-byteexact-report.json). Historical naming and ownership remain unverified.
