# Small object operations (7 entries)

Status: **raw byte-exact**, 161/161 bytes across seven entries, each with direct caller evidence in the reference.

| function | range | bytes |
|---|---|---:|
| FwdBytePair | `[0x0014df90,0x0014dfa4)` | 20 |
| FwdIndexed16 | `[0x0016f190,0x0016f1a4)` | 20 |
| CallWhenFlagged | `[0x000eefd0,0x000eefe7)` | 23 |
| ReleaseField | `[0x001484a0,0x001484b7)` | 23 |
| CallWhenNonzero92 | `[0x00092fd0,0x00092fe8)` | 24 |
| ReleaseDirect | `[0x0012e130,0x0012e147)` | 24 |
| LookupNamed | `[0x000297c0,0x000297da)` | 26 |

Recovered behavior:

- `FwdBytePair` (`__stdcall`) sign-extends its byte argument into a **16-bit** register (`66 0f be`) — reproduced only when the target's first parameter is declared `short`; the `int` form emits the prefixless extension. Forwards with the constant 4.
- `FwdIndexed16` (`__fastcall` shape, ecx/edx/stack) indexes a stride-16 element array at object field `+0x28` and forwards the element in ecx.
- `CallWhenFlagged` invokes the target when any of the flag bits `0x482004` at object field `+0xc` are set.
- `ReleaseField` and `ReleaseDirect` are sibling release-and-clear members: the first makes a virtual slot-0 call with argument 1 through the field's vtable, the second a direct `__fastcall` — both then zero the field. The shared `this` save in `esi` and unmerged null-exit fall out naturally.
- `CallWhenNonzero92` and `LookupNamed` are conditional/lookup wrappers; the latter passes the string constant at `0x0059c328` and returns the callee's result.

Reconstruction notes: ordinary C++ in [`small_object_operations.cpp`](../src/reconstructed/small_object_operations.cpp); no assembly. Member functions must be referenced (harness instantiation) or MSVC discards the out-of-line bodies. One coupled filler iteration for six call displacements. See [the range manifest](small-object-operations-ranges.json) and [the strict report](small-object-operations-byteexact-report.json). Historical naming and ownership remain unverified.
