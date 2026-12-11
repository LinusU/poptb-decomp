# EH float constructor (1 function, 99 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16CE60` (`Obj16ce::Obj16ce`) at `0x0016ce60` (99 bytes, 1 ref) — the richest EH constructor yet: base-class invocation through the solved `0x184fd0`, embedded member at +8 through the solved `0x16e630` (shared with [`object-init-float`](object-init-float.md)), vtable store, three zero fields, and a `1.0f` field store with the final zero interleaved into the SEH epilogue. **Key structural decode: the embedded member's destructor must be trivial** — a non-trivial embedded dtor emits an extra `mov byte [ebp-4],1` state bump after the embedded ctor (verified negative); with a ctor-only embedded member the state machine matches byte-for-byte. Genuine C++ inheritance plus member construction reproduces everything naturally, including the xor-zero register reuse across field stores.

Reconstruction notes: ordinary C++ in [`eh_float_constructor.cpp`](../src/reconstructed/eh_float_constructor.cpp); no assembly. See [the range manifest](eh-float-constructor-ranges.json) and [the strict report](eh-float-constructor-byteexact-report.json). Historical naming and ownership remain unverified.
