# Bracket pair wrapper (1 function, 56 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op1856B0` at `0x001856b0` (56 bytes) — bracket-wrapper family member returning a **64-bit pair**: prologue and epilogue on the parameter, middle operation returning `__int64` in `edx:eax`, stored through two stack slots across the epilogue and reloaded as the pair return. The natural `__int64` source reproduces the store/reload sequence exactly. Mixed-direction axes: two backward calls plus one forward-near — the first batch to combine pre-probe sign-inverted backward fillers with a post-probe forward filler in one triangular system; converged in two iterations.

Reconstruction notes: ordinary C++ in [`bracket_pair_wrapper.cpp`](../src/reconstructed/bracket_pair_wrapper.cpp); no assembly. See [the range manifest](bracket-pair-wrapper-ranges.json) and [the strict report](bracket-pair-wrapper-byteexact-report.json). Historical naming and ownership remain unverified.
