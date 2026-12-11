# Random seed update (1 function, 47 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op15D520` at `0x0015d520` (47 bytes, 4 refs) — linear congruential update on a state field at offset `0x14` of the object returned by a forward context operation: the classic MSVC runtime constants `state*214013+2531011`, stored back through the same pointer, returning the high bits masked-then-shifted as `(seed & 0x7fff0000) >> 16`. MSVC 4.2 decomposes the constant multiply into its own lea/shl chain, which the natural source reproduces exactly. Single forward axis, converged in two iterations. Runner note: backward call axes require fillers *before* the probe with the inverted sign (`filler -= err`), since moving the probe forward increases the backward displacement magnitude; `run56.py` initially omitted them and the backward-only sibling stalled at constant error.

Reconstruction notes: ordinary C++ in [`random_seed_update.cpp`](../src/reconstructed/random_seed_update.cpp); no assembly. See [the range manifest](random-seed-update-ranges.json) and [the strict report](random-seed-update-byteexact-report.json). Historical naming and ownership remain unverified.
