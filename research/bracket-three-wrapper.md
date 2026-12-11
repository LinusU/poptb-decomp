# Bracket three-argument wrapper (1 function, 50 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op15AEF0` at `0x0015aef0` (50 bytes, 6 refs) — bracket wrapper sibling of `Op15AD60`: invokes the one-argument prologue on the first parameter, the three-argument operation on all parameters in order, the one-argument epilogue, and returns the middle result held in esi. Decode pitfall recorded: the middle-call argument loads at `esp+0x18`/`esp+0x14` happen **before** the first call's `add esp,4` cleanup, so they are consecutive parameters (p3, p2), not (p4, p3) as a post-cleanup reading suggests. Three forward axes including a tiny `+0x21` displacement to the near middle target — converged in four iterations with the near-to-far triangular layout. The runner's reference-slice bug (missing rdelta in the slice end index, producing a 3122-byte reference window and phantom shape mismatch) was hit and fixed again; `run56.py` has the correct form.

Reconstruction notes: ordinary C++ in [`bracket_three_wrapper.cpp`](../src/reconstructed/bracket_three_wrapper.cpp); no assembly. See [the range manifest](bracket-three-wrapper-ranges.json) and [the strict report](bracket-three-wrapper-byteexact-report.json). Historical naming and ownership remain unverified.
