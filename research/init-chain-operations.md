# Init and chain operations (2 functions, 112 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each, aligned and `int3`-delimited.

- `Init29c20` at `0x00029c20` (70 bytes) — five-call initialization sequence: two argument-free calls, a two-string registration with the constants at `0x0089cd23`/`0x00892713` (note the push order means the source passes them in that order), a four-argument call mixing a string, the global at `0x0087eff8`, `0x400`, and the address of a stack local, and a final argument-free call. The `sub esp,4`/`add esp,4` pair is the single-byte-aligned local's frame, balanced across the whole function.
- `Chain2ced0` at `0x0002ced0` (42 bytes) — copies the globals at `0x005fc9ac`/`0x005fc9c8` to `0x00749d10`/`0x00749d14`, then invokes three operations and tail-jumps back into the FIRST one — the head call and the tail jump share one target (`0x00100260` region), confirmed by the displacements differing by exactly the call-site distance.

Harness note: ordering all filler+stub pairs by the reference target positions made the ten-axis coupled iteration converge in two rounds; the wrong order converges never (negative filler sizes). Warm-starting fillers from a failed ordering is harmless.

Reconstruction notes: ordinary C++ in [`init_chain_operations.cpp`](../src/reconstructed/init_chain_operations.cpp); no assembly. See [the range manifest](init-chain-operations-ranges.json) and [the strict report](init-chain-operations-byteexact-report.json). Historical naming and ownership remain unverified.
