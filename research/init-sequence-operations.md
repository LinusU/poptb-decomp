# Initialization sequence operations (2 entries)

Status: **raw byte-exact**, 97/97 bytes across two entries.

| function | range | bytes |
|---|---|---:|
| InitModeFlags439 | `[0x000439a0,0x000439cb)` | 43 |
| InitResources5D | `[0x0005d870,0x0005d8a6)` | 54 |

Recovered behavior:

- `InitModeFlags439` stores `0x100` into the word at `0x00895dce`, copies the byte at `0x00895dd0` into the two adjacent bytes `+1`/`+2` (single shared load in `al`), calls a no-argument initializer, and registers the string constant at `0x0087cb03` with a one-argument callee.
- `InitResources5D` stores `0x40` at `0x00749ecc`, stores the result of a `0x100`-byte allocation at `0x00749ec0`, zeroes the two following dwords through the shared zeroed register, and registers the string constant at `0x0045d8b0` — an `.rdata` reference reproduced through the same `image_data` indexing idiom.

Reconstruction notes: ordinary C++ in [`init_sequence_operations.cpp`](../src/reconstructed/init_sequence_operations.cpp); no assembly. One coupled filler iteration for four call displacements (two backward, two forward). See [the range manifest](init-sequence-operations-ranges.json) and [the strict report](init-sequence-operations-byteexact-report.json). Historical naming and ownership remain unverified.
