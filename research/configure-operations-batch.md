# Configure operations batch (6 functions, 209 bytes)

Status: **raw byte-exact** for all six ranges, direct caller evidence each, aligned and `int3`-delimited.

- `ConfigureStoreA41` at `0x000a41b0` (34 bytes) — stores 1 into the dword at `0x5cd928`, then invokes a configure helper with the embedded `.data` table at `0x98e5c8`, the object argument, and `0x100` (stack-cleanup confirms cdecl target).
- `ConditionalPair78c` at `0x00078c00` (35 bytes) — when bit `0x10` of the byte at object+0xe is clear, invokes two helpers around a store of `0x4a` into byte +0x2c. The two helper targets share the surrounding helper family; geometric filler iteration converged after accounting for extraction positions inside the instruction stream.
- `ConfigureTriple` at `0x000b0140` (35 bytes) — `thiscall` member forwarding `field0/field4/field8` with two embedded `.data` tables to a five-argument configure, returning the first table pointer.
- `TwoStageConfigure151` at `0x00151360` (39 bytes) — two-stage configure: first passes argument *b* with two `.data` tables, then passes argument *a* with mode 1. The second argument load (`esp+0x10` before the `add esp,0xc` cleanup) identifies which parameter feeds the second stage.
- `ForwardTriplet` at `0x001598a0` (34 bytes) — virtual dispatch member: calls vtable slot 7, then forwards `(this+0x10, a, b)` to a three-argument cdecl helper. The argument-reload ordering (`eax` before `ecx`) fixes the parameter order.
- `TestByteChain` at `0x000f3590` (32 bytes) — queries once, then returns 1 only when the result is non-null *and* bit 0 of byte +0x6d is set. Notable codegen fact: the single-exit `if (r!=0 && (byte&1)!=0) return 1; return 0;` form reproduces the exact branch layout; the naive double-early-return form compiles to a different shape.

Reconstruction notes: ordinary C++ in [`configure_operations_batch.cpp`](../src/reconstructed/configure_operations_batch.cpp); no assembly. See [the range manifest](configure-operations-batch-ranges.json) and [the strict report](configure-operations-batch-byteexact-report.json). Historical naming and ownership remain unverified.
