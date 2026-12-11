# Global release operations

Status: **raw byte-exact** for the one range, direct caller evidence (3 references), aligned and `int3`-delimited.

- `Release299d0` at `0x000299d0` (41 bytes) — invokes a `fastcall` registration/initialization target with the static object at `0x0067ac18` in `ecx`, then releases the object pointer held in the global at `0x0059c760` through vtable slot 2 when nonzero and zeroes the global. The indirect vtable call is stdcall-shaped (object pushed, no caller cleanup).

Reconstruction notes: ordinary C++ in [`global_release_operations.cpp`](../src/reconstructed/global_release_operations.cpp); no assembly. See [the range manifest](global-release-operations-ranges.json) and [the strict report](global-release-operations-byteexact-report.json). Historical naming and ownership remain unverified.
