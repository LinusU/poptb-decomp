# Guarded scope init second (1 function, 99 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpFD510` at `0x000fd510` (99 bytes) — structural twin of [`OpFD2F0`](guarded-scope-init.md): identical double-guarded lazy scope init shape with the same guards, targets, and eh-state layout — a genuine duplicate implementation in the original binary. The probe source is identical; only the iteration targets differ. Converged in two iterations.

Reconstruction notes: ordinary C++ in [`guarded_scope_init_second.cpp`](../src/reconstructed/guarded_scope_init_second.cpp); no assembly. See [the range manifest](guarded-scope-init-second-ranges.json) and [the strict report](guarded-scope-init-second-byteexact-report.json). Historical naming and ownership remain unverified.
