# Guarded once init (1 function, 50 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op1676E0` at `0x001676e0` (50 bytes, 4 refs) — double-checked one-shot initialization of the dword counter at `0x5e3cbc`: outer zero test, bracketed lock/unlock pair on slot `0xb` (backward calls to `0x15e010`/`0x15e080`), inner zero test, forward near call to the initializer at `0x167720`, counter increment. Harness advance documented in the runner: backward call axes require fillers placed *before* the probe with sign-inverted updates (`filler -= err`), with the triangular coupling solved by updating the farther axis by the residual `errs[0]-errs[2]`; converged in two iterations after the fix.

Reconstruction notes: ordinary C++ in [`guarded_once_init.cpp`](../src/reconstructed/guarded_once_init.cpp); no assembly. See [the range manifest](guarded-once-init-ranges.json) and [the strict report](guarded-once-init-byteexact-report.json). Historical naming and ownership remain unverified.
