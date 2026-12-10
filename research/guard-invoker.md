# GuardInvoker::Invoke at 0x00159620

Status: **raw byte-exact**, 56/56 bytes. 16-aligned, `int3`-delimited entry in the same `56578bf1` thiscall family as [ByteInvoker](byte-invoker.md).

Recovered behavior: identical dispatch structure to `ByteInvoker::Invoke` — vtable slot 1 receives argument 0 when the source byte is zero — but the byte copy into the field-8 target is additionally guarded by the member at offset `0x10`: the copy runs only when that member is **zero**. The inverted sense was confirmed by byte comparison: the reference uses `jne` to skip the copy when the guard is nonzero, and the guard-member layout (vtable 0, then dwords at 4, 8, 0xc, 0x10) extends the sibling object layout.

Reconstruction notes: ordinary C++ in [`guard_invoker.cpp`](../src/reconstructed/guard_invoker.cpp); no assembly, no harness filler. The first probe missed only the guard polarity — structural recovery, not filler iteration. See [the range manifest](guard-invoker-ranges.json) and [the strict report](guard-invoker-byteexact-report.json). Historical naming and ownership remain unverified.
