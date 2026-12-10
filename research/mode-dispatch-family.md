# Mode dispatch family (5 entries)

Status: **raw byte-exact**, 129/129 bytes across five entries, all 16-aligned and `.data`-referenced.

| function | range | bytes | selector |
|---|---|---:|---|
| DispatchEntry4 | `[0x000c3850,0x000c3869)` | 25 | 4 |
| DispatchEntry5 | `[0x000c3870,0x000c3889)` | 25 | 5 |
| DispatchEntry9 | `[0x000c3930,0x000c3949)` | 25 | 9 |
| DispatchEntryB | `[0x000c3950,0x000c3969)` | 25 | 0xb |
| DispatchEntryGlobal | `[0x000c3890,0x000c38ad)` | 29 | dword at `0x005d4688` |

Recovered behavior: a coherent mode-dispatch family. Every entry tests the dword at
`0x00a6905c`; when nonzero it tail-delegates to the shared alternate implementation
at `0x000fea00` (the same target as [mode-tail-dispatch](mode-tail-dispatch.md)'s
first target — corroborating the mode-switch architecture). Otherwise it calls the
shared fallback operation at `0x0005a3c0` with a per-entry selector constant (or the
global selector dword). All ten jumps/calls share just two targets across the whole
family — the same source shape parameterized by selector, compiled per module.

Harness notes: seven parallel single-entry iterative builds; the five clean entries
converged byte-exact. Critical harness fix — the image-data object must link **first**
or filler iteration shifts every absolute memory reference by the filler size (the
first wave converged displacements perfectly while the `cmp dword[0xa6905c]` immediates
were all wrong). The two extended entries (`0xc3800`, `0xc3730`) are **not** standalone
functions: their gate branches jump into the immediately following bytes, which are
further chained dispatch tests — they are fragments of larger multi-way dispatch logic
and are deferred pending whole-region analysis (same lesson as the tail-fragment
negative result).

Reconstruction notes: ordinary C++ in [`mode_dispatch_family.cpp`](../src/reconstructed/mode_dispatch_family.cpp);
no assembly. See [the range manifest](mode-dispatch-family-ranges.json) and
[the strict report](mode-dispatch-family-byteexact-report.json). Historical naming
and ownership remain unverified.
