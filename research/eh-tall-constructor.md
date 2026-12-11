# EH tall constructor (1 function, 82 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16F380` (`Obj16f3::Obj16f3`) at `0x0016f380` (82 bytes) — fifth member of the EH constructor hierarchy: implicit base invocation through the solved `0x171130` (shared with [`eh-wide-constructor`](eh-wide-constructor.md)), vtable `0x593f38`, three zero fields at +0xc/+0x4/+0x60 — the non-monotonic store order reproduces naturally, and the field offsets land correctly with a minimal base declaration since only the derived layout matters for the body bytes.

Reconstruction notes: ordinary C++ in [`eh_tall_constructor.cpp`](../src/reconstructed/eh_tall_constructor.cpp); no assembly. See [the range manifest](eh-tall-constructor-ranges.json) and [the strict report](eh-tall-constructor-byteexact-report.json). Historical naming and ownership remain unverified.
