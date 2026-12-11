# Halved metrics wrapper (2 functions, 98 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op1009B0` at `0x001009b0` (43 bytes, 6 refs) — reads two adjacent word metrics at `0x89c6cf`/`0x89c6d1`, signed-halves each through the `cdq; sub; sar` sequence MSVC emits for `x/2` on signed ints, truncates through a **signed** short cast — `(short)` reproduces `movsx` where `(unsigned short)` emits `movzx` (verified negative) — and invokes a two-argument operation. Found through the call-target scan; the runner's reference-slice bug (double rdelta) was fixed this batch.
- `Op15AD60` at `0x0015ad60` (55 bytes, 7 refs) — bracket wrapper: invokes the one-argument prologue on the fourth parameter, the four-argument operation on all parameters in order, the one-argument epilogue, and returns the middle result held in edi. Three coupled forward axes including a tiny `+0x1c` displacement to `0x15ada0` — converged in four iterations with the near-to-far triangular layout.

Reconstruction notes: ordinary C++ in [`halved_metrics_wrapper.cpp`](../src/reconstructed/halved_metrics_wrapper.cpp); no assembly. See [the range manifest](halved-metrics-wrapper-ranges.json) and [the strict report](halved-metrics-wrapper-byteexact-report.json). Historical naming and ownership remain unverified.
