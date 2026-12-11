# Triple release operation (1 function, 60 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Obj769::M` at `0x000769f0` (60 bytes) — thiscall three-field release member: frees field `+8` through the teardown operation at `0x15ad50` (the same target as the `OpA9bf0` chain), clears it, then repeats for fields `+0` and `+4` in that order — the reference interleaving (loading the next field before clearing the previous) falls out of the naive source ordering exactly. All three call sites share one target so the iteration converged in one round.

Reconstruction notes: ordinary C++ in [`triple_release_operation.cpp`](../src/reconstructed/triple_release_operation.cpp); no assembly. See [the range manifest](triple-release-operation-ranges.json) and [the strict report](triple-release-operation-byteexact-report.json). Historical naming and ownership remain unverified.
