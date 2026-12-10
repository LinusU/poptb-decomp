# Constructor array loops (9 entries)

Status: **raw byte-exact**, 252/252 bytes across 9 aligned 28-byte static-array construction loops. Every entry is 16-aligned; spacing evidence is strong — for example the constructor target at `0x0007e2c0` sits exactly between the sibling loops at `0x0007e2a0` and `0x0007e2d0`, and several loops share constructor targets (`0x000283d0` ×3, `0x000e4550` ×2 — the latter already reconstructed independently, cross-validating the layout).

| function | range | array base | elements | stride |
|---|---|---|---:|---:|
| ConstructArray283B0 | `[0x000283b0,0x000283cc)` | `0x0067a348` | 4 | 96 |
| ConstructArray7E2A0 | `[0x0007e2a0,0x0007e2bc)` | `0x00985908` | 12 | 8 |
| ConstructArray7E2D0 | `[0x0007e2d0,0x0007e2ec)` | `0x00985980` | 32 | 8 |
| ConstructArrayB6770 | `[0x000b6770,0x000b678c)` | `0x0098f758` | 12 | 24 |
| ConstructArrayB67E0 | `[0x000b67e0,0x000b67fc)` | `0x00991620` | 64 | 96 |
| ConstructArrayB6800 | `[0x000b6800,0x000b681c)` | `0x0098f878` | 64 | 96 |
| ConstructArrayE4590 | `[0x000e4590,0x000e45ac)` | `0x00a64c48` | 6 | 96 |
| ConstructArrayE45B0 | `[0x000e45b0,0x000e45cc)` | `0x00a33f20` | 384 | 100 |
| ConstructArrayE4C30 | `[0x000e4c30,0x000e4c4c)` | `0x00a3d520` | 256 | 100 |

Recovered behavior: count-down construction loops over static object arrays. The loop counter runs from `count` down to 0 inclusive (`count+1` elements) because MSVC compiles the decrement-then-test as `dec`/`jns`; the object pointer advances before the constructor call in the emitted schedule, matching a do-while body written in increment-last order.

Reconstruction notes: ordinary C++ in [`constructor_array_loops.cpp`](../src/reconstructed/constructor_array_loops.cpp); no assembly. The array bases are `image_data` addresses so the immediates land on the original `.data` VAs. Harness filler arrays reproduced the nine constructor-call displacements; the first run converged in two rounds, and a warm-started correction run converged immediately after fixing a transcription error in two target displacements. See [the range manifest](constructor-array-loops-ranges.json) and [the strict report](constructor-array-loops-byteexact-report.json). Historical naming and ownership remain unverified.
