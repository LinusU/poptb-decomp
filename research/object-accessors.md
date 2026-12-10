# Object accessor family at 0x000c4c20-0x000c4d11

Status: **raw byte-exact**, 141/141 bytes across 6 newly reconstructed functions. Four sibling functions in the same region (`0x000c4c90`, `0x000c4cb0`, `0x000c4cd0`, `0x000c4d20`) were already covered by `global-setters-ranges.json` and `simple-global-leaf-ranges.json` and are not claimed here; the independent reprobes agreed byte-for-byte with that existing coverage, which is a consistency cross-check.

Entry evidence: every entry is 16-aligned and `int3`-delimited, and **every entry has an embedded pointer in `.data`** handler-table records:

| function | range | bytes | `.data` pointer RVA |
|---|---|---:|---|
| `SetSubMode1` | `[0x000c4c20,0x000c4c30)` | 16 | `0x001d80b8` |
| `SetSubMode2` | `[0x000c4c30,0x000c4c40)` | 16 | `0x001d80e4` |
| `SetSubMode3` | `[0x000c4c40,0x000c4c50)` | 16 | `0x001d8110` |
| `SetField28Mode0` | `[0x000c4c50,0x000c4c6d)` | 29 | `0x001d9348` |
| `ClearFlagAndInvoke` | `[0x000c4c70,0x000c4c8e)` | 30 | `0x001d934c` |
| `SetFlagAndInvoke` | `[0x000c4cf0,0x000c4d12)` | 34 | `0x001d9384` |

Recovered behavior:

- `SetSubMode1/2/3`: load the object pointer at `0x005d9e40`, follow its `+4` member, and store 1/2/3 in the inner object's `+0xc` dword. The adjacent `.data` records (`0x2c` apart) suggest three entries of one handler table.
- `SetField28Mode0`: copies the boolean byte at `0x00895db0` into the object `+0x28` dword as 1/0. The early-`return` structure reproduces the exact unmerged double-`ret` layout.
- `ClearFlagAndInvoke` / `SetFlagAndInvoke`: paired sibling operations on the flag bytes at `0x00895db0`/`0x00895db1`. Each tests the object `+0x28` dword, stores 1 or 0 into its flag byte, and tail-calls a downstream operation (`0x0008b480`, `0x0008b500`, `0x0008b8d0`). The branch structure — byte store then tail jump in each arm — reproduces exactly with early-`return` form.

Reconstruction notes: ordinary C++ in [`sub_mode_accessors.cpp`](../src/reconstructed/sub_mode_accessors.cpp), [`clear_flag_invoke.cpp`](../src/reconstructed/clear_flag_invoke.cpp) and [`set_flag_invoke.cpp`](../src/reconstructed/set_flag_invoke.cpp); no assembly. The leaf accessors needed no harness filler at all: with correct source structure MSVC 4.2 `/O2` reproduces every byte directly, including the unmerged branch tails. The invoke pair uses harness-only filler for the backward tail-jump displacements; filler and stubs are layout scaffolding. See [the range manifest](object-accessors-ranges.json) and [the strict report](object-accessors-byteexact-report.json). Historical naming and ownership remain unverified.
