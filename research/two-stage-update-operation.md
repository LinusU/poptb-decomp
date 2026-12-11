# Two-stage update operation (1 function, 76 bytes)

Status: **raw byte-exact** for the range, direct caller evidence (65 callers — one of the most-referenced mid-size operations in the binary).

- `OpE9D80` at `0x000e9d80` (76 bytes) — copies the pointee of the second argument into a stack temporary, invokes two helper operations in turn passing the object and the temporary's address each time (the second helper receives the *same* temporary — a key decode detail: passing the parameter's own address instead inhibits the register caching the reference exhibits, verified negative), copies the unaligned dword field `+0x53` to `+0x57`, then sets bit `0x1000` and clears bit `0x80` of the flag dword at `+0xc` through a named-register temporary — reproducing the reference's load-or-store-and-store continuation exactly (the plain `|=`/`&=` compound statements emit memory-op forms instead, verified negative).

Reconstruction notes: ordinary C++ in [`two_stage_update_operation.cpp`](../src/reconstructed/two_stage_update_operation.cpp); no assembly. See [the range manifest](two-stage-update-operation-ranges.json) and [the strict report](two-stage-update-operation-byteexact-report.json). Historical naming and ownership remain unverified.
