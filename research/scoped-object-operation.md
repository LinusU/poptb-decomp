# Scoped object operation (1 function, 84 bytes) — EH/RAII family breakthrough

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op12DFF0` (`Host12e::M`) at `0x0012dff0` (84 bytes) — scoped-object member operation: constructs a local three-field object with `(this+0xf0, 1)`, invokes the release operation, scope exit destructs. **Major breakthrough: `/GX` reproduces MSVC's SEH frame byte-naturally** — the `fs:[0]` prologue/epilogue, the handler push, the eh-state stores (`mov [ebp-4],0` / `mov [ebp-4],-1`), and even the compiler-generated finally thunk with its `+0xd` relative call all emerge identical from genuine C++ RAII with no manual construction. This cracks open the entire EH family — dozens of functions sharing the `64a100000000` prologue that were previously considered out of reach.

Harness advance: the EH handler immediate is an absolute position-dependent reference to the compiler-generated handler thunk. Solved with a **three-constraint triangular system**: two backward relative axes plus a leading filler correcting the probe's absolute position (`fZ += herr`) so the handler thunk lands at the reference absolute address. Converged in three iterations. CRT note: `/GX` objects reference EH runtime symbols, so the harness links the real CRT — define `main` and let crt0 provide the entry rather than overriding `mainCRTStartup`.

Reconstruction notes: ordinary C++ in [`scoped_object_operation.cpp`](../src/reconstructed/scoped_object_operation.cpp); no assembly. See [the range manifest](scoped-object-operation-ranges.json) and [the strict report](scoped-object-operation-byteexact-report.json). Historical naming and ownership remain unverified.
