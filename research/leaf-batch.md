# Leaf operation batch: table clearing, sub-mode zero, byte test

Status: **raw byte-exact**, 77/77 bytes across 4 functions. Every entry is 16-aligned, `int3`-delimited, and referenced by an embedded `.data` pointer.

| function | range | bytes | `.data` pointer RVA |
|---|---|---:|---|
| `SetSubMode0` | `[0x000c4c10,0x000c4c20)` | 16 | `0x001d808c` |
| `ClearTableF440` | `[0x000b0bf0,0x000b0c01)` | 17 | `0x001980a0` |
| `ClearTableF140` | `[0x000b1df0,0x000b1e01)` | 17 | `0x001980a8` |
| `TestByte9orF` | `[0x000fefa0,0x000fefbb)` | 27 | `0x001d6498` |

Recovered behavior:

- `SetSubMode0`: the zero-storing sibling of the already-committed `SetSubMode1/2/3` operations, adjacent to them in both code and the `.data` handler table.
- `ClearTableF440`/`ClearTableF140`: zero 64 dwords at `0x0098f440`/`0x0098f140`. Ordinary counted `for` loops make MSVC 4.2 `/O2` emit exactly the reference `rep stosd` sequences, including `edi` save/restore — no intrinsic or assembly needed.
- `TestByte9orF`: returns whether the byte at `0x0089c6e7` equals 9 or 15. The plain `||` expression reproduces the exact dual-compare branch layout, with both tests jumping forward to the shared `mov eax, 1` block.

Reconstruction notes: ordinary C++ in [`leaf_operations_batch.cpp`](../src/reconstructed/leaf_operations_batch.cpp); no assembly and no harness filler — correct source structure alone reproduces every byte. See [the range manifest](leaf-batch-ranges.json) and [the strict report](leaf-batch-byteexact-report.json). Historical naming and ownership remain unverified.
