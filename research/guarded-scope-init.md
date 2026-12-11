# Guarded scope init (1 function, 99 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpFD2F0` at `0x000fd2f0` (99 bytes, 11 refs) — double-guarded lazy scope init: the zero test on the guard global at `0x5d54d8` and the pre-decrement memory form `--guard2 == 0` on `0x5d5734` gate the scoped construction of the shared three-field object with `(string-global, 1)` through the solved copy-init ctor. Same EH/RAII reproduction as [`scoped-object-operation.md`](scoped-object-operation.md). Geometry note: direction is probe-relative — the ctor/dtor targets are forward of this low-address probe even though they are backward of the high-address `0x12dff0`; the forward layout converged in two iterations once corrected.

Reconstruction notes: ordinary C++ in [`guarded_scope_init.cpp`](../src/reconstructed/guarded_scope_init.cpp); no assembly. See [the range manifest](guarded-scope-init-ranges.json) and [the strict report](guarded-scope-init-byteexact-report.json). Historical naming and ownership remain unverified.
