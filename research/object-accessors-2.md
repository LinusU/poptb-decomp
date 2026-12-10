# Object accessor family continued: 0x000c4d40-0x000c4dfb

Status: **raw byte-exact**, 130/130 bytes across 4 functions, continuing [the accessor family](object-accessors.md). Every entry is 16-aligned, `int3`-delimited, and referenced by an embedded `.data` handler-table pointer.

| function | range | bytes | `.data` pointer RVA |
|---|---|---:|---|
| `ClampVolumeAndInvoke` | `[0x000c4d40,0x000c4d64)` | 36 | `0x001d95e8` |
| `CopyResultToField` | `[0x000c4d70,0x000c4d8d)` | 29 | `0x001d93b8` |
| `SelectByField28` | `[0x000c4d90,0x000c4da4)` | 20 | `0x001d93bc` |
| `ScaleStoreAndInvoke` | `[0x000c4dd0,0x000c4dfd)` | 45 | `0x001d9620` |

Recovered behavior:

- `ClampVolumeAndInvoke`: the `0x00895db5` sibling of the already-covered clamp at `0x000c4cb0`, followed by a tail call to `0x0008b350`.
- `CopyResultToField`: calls `0x000998b0` and copies its boolean result into the object `+0x28` dword as 1/0. The call result is tested before the object pointer reload, matching the reference scheduling exactly with the early-`return` form.
- `SelectByField28`: diamond tail call — invokes `0x000998c0` when the object `+0x28` dword is nonzero and `0x000998e0` otherwise. Harness filler independently corroborates the reference geometry: the two targets are exactly 32 bytes apart (`0x20`), and the required filler separation came out 31 bytes plus the one-byte stub, i.e. exactly 32.
- `ScaleStoreAndInvoke`: signed-divides the object `+0x34` dword by 150, adds `0x4c`, clamps to `[0, 0x200]`, stores the result as a **16-bit word** at `0x0089d16f` (the reference uses operand-size override `66 a3`), and tail-calls `0x000a3530`. The divisor load in `ecx` precedes the object load, which MSVC reproduces naturally.

Reconstruction notes: ordinary C++ in [`clamp_volume_invoke.cpp`](../src/reconstructed/clamp_volume_invoke.cpp), [`copy_result_field.cpp`](../src/reconstructed/copy_result_field.cpp), [`select_field28.cpp`](../src/reconstructed/select_field28.cpp) and [`scale_store_invoke.cpp`](../src/reconstructed/scale_store_invoke.cpp); no assembly. Harness-only filler arrays reproduce the backward call/jump displacements; filler and stubs are layout scaffolding. The nearby downstream targets `0x000998b0`/`0x000998c0`/`0x000998e0` are themselves small aligned operations spaced 16-32 bytes apart, consistent with another sibling cluster worth reconstructing. See [the range manifest](object-accessors-2-ranges.json) and [the strict report](object-accessors-2-byteexact-report.json). Historical naming and ownership remain unverified.
