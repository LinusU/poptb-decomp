# Nested guard dispatch (1 function, 65 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpF44D0` at `0x000f44d0` (65 bytes, 3 refs) — doubly-guarded dispatch chain: the `-1` sentinel test on the first backward operation's result, the nonzero test on the three-argument backward operation, then the seven-argument backward dispatch `(p1, r1, 4, p2, 0, 0, 0)`. Positive nesting reproduces the forward-skip jump layout. All three axes backward into the `0x627xx` solved-target family — the first triple-backward triangular iteration, converging in two iterations with chained sign-inverted residual updates. The `0x9a630` wide-char classification loop is logic-exact but stuck on a three-register allocation rotation (p/sum/wchar across esi/edi/ebx) — documented in the coloring partials.

Reconstruction notes: ordinary C++ in [`nested_guard_dispatch.cpp`](../src/reconstructed/nested_guard_dispatch.cpp); no assembly. See [the range manifest](nested-guard-dispatch-ranges.json) and [the strict report](nested-guard-dispatch-byteexact-report.json). Historical naming and ownership remain unverified.
