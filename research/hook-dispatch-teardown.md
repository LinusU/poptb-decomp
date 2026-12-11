# Hook dispatch teardown (1 function, 88 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpFE9A0` at `0x000fe9a0` (88 bytes, 3 refs) — guarded teardown: early return on the zero global at `0xa69060`, nested positive `if (T93210x()) T54120x()` dispatch, the forward operation passing the global by value, four consecutive zero stores reproducing the xor-eax reuse — including the `cmp [mem],eax` register-compare form of the final hook test, which falls out naturally once eax is the live zero. Conditional memory-indirect hook invocation `(0)` through the volatile-fp idiom inside the guard, unconditional final zeroing of the hook slot outside it. Two backward axes plus one forward converged in two iterations.

Reconstruction notes: ordinary C++ in [`hook_dispatch_teardown.cpp`](../src/reconstructed/hook_dispatch_teardown.cpp); no assembly. See [the range manifest](hook-dispatch-teardown-ranges.json) and [the strict report](hook-dispatch-teardown-byteexact-report.json). Historical naming and ownership remain unverified.
