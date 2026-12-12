# Locked operation wrapper

Status: **raw byte-exact**, 58/58 bytes at `0x0015b1b0`. Names are descriptive.

`InvokeLockedOperation` acquires a lock/token with the operation at `0x0015eda0`, returns zero when acquisition fails, invokes the operation at `0x0015eb90` with its three arguments plus the token, releases the token through `0x0015e110`, and returns the operation result. A direct-call scan found 1 callers, beginning at RVA `0x0015b1fc`.

The reconstruction is [`invoke_locked_operation.cpp`](../src/reconstructed/invoke_locked_operation.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the three reference-relative forward call displacements; filler and empty downstream stubs are layout scaffolding only. The strict unmasked comparison in [the report](invoke-locked-operation-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](invoke-locked-operation-ranges.json). Historical naming, synchronization semantics, translation-unit membership, and final link order remain unverified.
