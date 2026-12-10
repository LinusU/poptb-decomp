# Mode flag leaves (2 entries)

Status: **raw byte-exact**, 103/103 bytes across two leaf entries, no harness filler needed.

| function | range | bytes |
|---|---|---:|
| AdjustModeFlags | `[0x00043910,0x00043949)` | 57 |
| SelectModeStore | `[0x000a3e50,0x000a3e7e)` | 46 |

Recovered behavior:

- `AdjustModeFlags` clears bit `0x4` of the mode dword at `0x00895da8`, then — when bit `0x2` of that dword is set — re-sets bit `0x4` unless bit `0x2` of the mode byte at `0x0089c666` is set, and finally raises or lowers bit `0x1` of the byte at `0x0096ead2` according to the retested bit `0x2`. The control-flow structure is significant: the reference **merges the outer-else path and the inner-clear path at one shared clear-and-return tail** — reproduced by an early `return` after the raise rather than an if/else. The if/else form was verified as a negative result (MSVC keeps separate je displacements into distinct merge points there).
- `SelectModeStore` writes mode `1` or `-1` to the dword at `0x005cd938` (always returning 1): the first argument selects `-1` only when equal to 1, and the second suppresses the positive store when zero. The correct layout places the negative-store tail at the end with the positive guard first — an early-return-if form, since MSVC otherwise inverts the leading test.

Reconstruction notes: ordinary C++ in [`mode_flag_leaves.cpp`](../src/reconstructed/mode_flag_leaves.cpp); no assembly. See [the range manifest](mode-flag-leaves-ranges.json) and [the strict report](mode-flag-leaves-byteexact-report.json). Historical naming and ownership remain unverified.
