# State and copy operations (2 functions, 92 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op78c30` at `0x00078c30` (46 bytes) — conditional state transition: when the `0x10` bit of byte `+0xe` is clear, invokes an operation, writes `0x4b` to byte `+0x2c` and invokes a second operation; then **unconditionally** zeroes byte `+0x2d` and sets bit `0x40000000` in the dword at `+0xc` — the jump target landing mid-body proved the tail operations sit outside the conditional, and positive nesting reproduces the layout exactly.
- `OpB2200` at `0x000b2200` (46 bytes) — zeroes the global at `0x5cdf90`, invokes a thiscall member on the global object at `0xafc2f4` with argument 0, copies twelve bytes of the result through the output pointer, and returns 0. The output parameter access at `[esp+8]` pinned a **two-parameter** signature — the extra leading parameter shifts the frame by exactly one dword (verified against the one-parameter negative).

Reconstruction notes: ordinary C++ in [`state_copy_operations.cpp`](../src/reconstructed/state_copy_operations.cpp); no assembly. See [the range manifest](state-copy-operations-ranges.json) and [the strict report](state-copy-operations-byteexact-report.json). Historical naming and ownership remain unverified.
