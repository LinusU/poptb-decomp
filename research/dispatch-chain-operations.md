# Dispatch chain operations

Status: **raw byte-exact** for `Chain1fb8`, direct caller evidence, aligned and `int3`-delimited.

- `Chain1fb8` at `0x0001fb80` (43 bytes) — unconditional head call, then a byte-flag test at `0x5fc9f5`; when the flag is nonzero, a nested re-test of the same flag conditionally invokes a third operation between two unconditional calls, and the sequence ends in a tail jump. Notable geometric detail: the first, fourth, and fifth targets cluster within a few hundred bytes of each other while the second lies far forward — reproducing this required ordering the harness stubs by reference target position.

## Partial result — `0x0000b130` (62 bytes)

The conditional paired cleanup operation at `0x0000b130` matches in shape and three of four displacements, but the fourth target lies exactly 6 bytes after the second in the reference — a tighter spacing than object-file granularity can reproduce (the minimum achievable stub spacing was 7-12 bytes across merged-object and extern-C-array layouts). Probe artifacts are preserved in `build/probe-batch26/`. Re-entry condition: a harness technique for sub-object-byte target spacing control (e.g. hand-crafted COFF objects or multi-entry-point array stubs with exact intra-array offsets).

Reconstruction notes: ordinary C++ in [`dispatch_chain_operations.cpp`](../src/reconstructed/dispatch_chain_operations.cpp); no assembly. See [the range manifest](dispatch-chain-operations-ranges.json) and [the strict report](dispatch-chain-operations-byteexact-report.json). Historical naming and ownership remain unverified.
