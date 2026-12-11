# Guarded invoke chain (1 function, 65 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpB24F0` at `0x000b24f0` (65 bytes, 4 refs) — global-object invoke chain: member call on the object at `0xafc2f4` interleaved with an absolute-store zeroing of the global at `0x5cdf8c`, then the `(ptr, 1)` indexed-base operation, the one-argument getter chain, and a final self-contained reload member call — the same byte pattern family as the solved `ObjB06::M` including the `__stdcall` prototype idiom for the callee-cleaned frames. Tail: the unsigned `(unsigned)r>=1 ? -1 : 0` adc-booleanize. **Runner fix recorded:** forward-axis fillers must sit between the probe and the forward stub, not after it. Four-axis mixed iteration converged in two iterations.

Reconstruction notes: ordinary C++ in [`guarded_invoke_chain.cpp`](../src/reconstructed/guarded_invoke_chain.cpp); no assembly. See [the range manifest](guarded-invoke-chain-ranges.json) and [the strict report](guarded-invoke-chain-byteexact-report.json). Historical naming and ownership remain unverified.
