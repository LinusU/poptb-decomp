# Counter scope init (1 function, 115 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpFD260` at `0x000fd260` (115 bytes, 12 refs) — counter-gated scope init: outer zero test on guard `0x5d54d8`, inner zero test on the counter `0x5d5734` gating the scoped construction with `(string-global, 0)` and the solved `Obj12bd::Lock` operation with arg 1, then the counter increments inside the outer guard regardless of the inner test — the forward-jump targets decode the exact nesting. High-reference initialization sibling of the [`guarded-scope-init`](guarded-scope-init.md) family, sharing the copy-init ctor target. Byte-perfect on first compile including the eh-state store interleaved into the Lock call setup.

Reconstruction notes: ordinary C++ in [`counter_scope_init.cpp`](../src/reconstructed/counter_scope_init.cpp); no assembly. See [the range manifest](counter-scope-init-ranges.json) and [the strict report](counter-scope-init-byteexact-report.json). Historical naming and ownership remain unverified.
