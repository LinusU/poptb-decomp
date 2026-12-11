# Table scan operations (2 functions, 97 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op98370` at `0x00098370` (40 bytes) — table initialization: strides a `0x4000`-entry table at `0x8a03e4` in `0x10`-byte steps writing the word `0x64` at each entry's `+4` (the constant rematerializes inside the loop exactly as the literal write produces), then invokes a three-argument operation `(0, 0x40, 1)`.
- `Op8ed50` at `0x0008ed50` (57 bytes) — keyed list walk: scans the chain headed at global `0x683b74` comparing each node's packed word key at `+0x1c` against the argument, and for matches computes the record index as `(node - 0x683b92) / 0x2d` — signed division by the stride 45 emitted as a true `cdq; idiv` — passing it to an operation, then advances through the unaligned next pointer at `+0x29` (pragma-pack layout).

Reconstruction notes: ordinary C++ in [`table_scan_operations.cpp`](../src/reconstructed/table_scan_operations.cpp); no assembly. See [the range manifest](table-scan-operations-ranges.json) and [the strict report](table-scan-operations-byteexact-report.json). Historical naming and ownership remain unverified.
