# Bracket out-parameter wrapper (1 function, 50 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op15BC20` at `0x0015bc20` (50 bytes) — fourth bracket-wrapper family member: prologue on the first parameter, three-argument middle operation passing `(x, y, &z)` — the out-parameter address is the incoming parameter's own stack slot, materialized by `lea` before the first call's cleanup — epilogue, middle result held in esi. Three all-forward axes with no near target; converged in two iterations with nested triangular residual updates.

Reconstruction notes: ordinary C++ in [`bracket_outparam_wrapper.cpp`](../src/reconstructed/bracket_outparam_wrapper.cpp); no assembly. See [the range manifest](bracket-outparam-wrapper-ranges.json) and [the strict report](bracket-outparam-wrapper-byteexact-report.json). Historical naming and ownership remain unverified.
