# State initialization operations (2 entries)

Status: **raw byte-exact**, 77/77 bytes across two entries.

| function | range | bytes |
|---|---|---:|
| UpdateIfCurrent | `[0x0008c420,0x0008c43a)` | 26 |
| InitStateBlock | `[0x000b64a0,0x000b64d3)` | 51 |

Recovered behavior:

- `UpdateIfCurrent` is `__stdcall` with two stack arguments (the second unused): when the object equals the current-object global at `0x00895db7`, the global is replaced with the query result for that object.
- `InitStateBlock` zeroes the five consecutive byte flags at `0x009910a8`–`0x009910ac` (emitted in the reference's non-ordered store sequence `ab,a8,a9,aa,ac` — matching source order directly), passes the state block at `0x009910b0` in `ecx` to a `__fastcall` initializer, and zeroes the dword at `0x009910e4`. The shared zero register (`ebx`) falls out naturally.

Reconstruction notes: ordinary C++ in [`state_init_operations.cpp`](../src/reconstructed/state_init_operations.cpp); no assembly. One filler iteration for the two independent call displacements. See [the range manifest](state-init-operations-ranges.json) and [the strict report](state-init-operations-byteexact-report.json). Historical naming and ownership remain unverified.
