# Leaf batch 2: byte tests and inverse scaling

Status: **raw byte-exact**, 147/147 bytes across 5 functions. Every entry is 16-aligned, `int3`-delimited, and referenced by an embedded `.data` pointer.

| function | range | bytes | `.data` pointer RVA |
|---|---|---:|---|
| `TestByte1or2` | `[0x000fefc0,0x000fefdb)` | 27 | `0x001d645c` |
| `TestByteCor10` | `[0x000ff460,0x000ff47b)` | 27 | `0x001d657c` |
| `TestByteCompound` | `[0x000ff480,0x000ff4a4)` | 36 | `0x001d6564` |
| `TestEitherNonzero` | `[0x000ff510,0x000ff52b)` | 27 | `0x001d65d0` |
| `ScaleFromStoredWord` | `[0x000c4db0,0x000c4dce)` | 30 | `0x001d961c` |

Recovered behavior:

- `TestByte1or2`/`TestByteCor10`/`TestEitherNonzero`: boolean byte-pair tests of the same shape as the already-committed `TestByte9orF`.
- `TestByteCompound`: returns `(byte == 0xc && next_byte == 0) || byte == 0x10` at `0x0089c6e7`. Operand order matters: writing the compound term first reproduces the reference evaluation order exactly; the reversed order compiles to a different test sequence.
- `ScaleFromStoredWord`: the inverse of the already-committed `ScaleStoreAndInvoke` — reads the sign-extended 16-bit word at `0x0089d16f`, computes `(word - 0x4c) * 150`, and stores it in the object `+0x34` dword. MSVC 4.2 strength-reduces the multiplication by 150 into exactly the reference `lea` chain (times 5, times 2, times 3, times 5), and the sign-extended word load reproduces the `movsx` encoding.

Reconstruction notes: ordinary C++ in [`byte_tests_scaling.cpp`](../src/reconstructed/byte_tests_scaling.cpp); no assembly and no harness filler. See [the range manifest](leaf-batch-2-ranges.json) and [the strict report](leaf-batch-2-byteexact-report.json). Historical naming and ownership remain unverified.
