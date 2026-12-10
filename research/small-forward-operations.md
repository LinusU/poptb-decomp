# Small forward operations (3 entries)

Status: **raw byte-exact**, 87/87 bytes across three entries, all 16-aligned and `.data`-referenced.

| function | range | bytes |
|---|---|---:|
| InitOrClear30 | `[0x000c4e00,0x000c4e1d)` | 29 |
| ForwardWordPair | `[0x0004a050,0x0004a064)` | 20 |
| ResetWhenActive | `[0x000c4480,0x000c44a6)` | 38 |

Recovered behavior:

- `InitOrClear30` is the if/else sibling of the blocked `0x000c4exx` flag-init family: calls the query, then stores 1 **or 0** into field `+0x30` — both branches store, so the object reload is naturally hoisted ahead of the branch (the exact scheduling property the single-sided family members lack — corroborating the blocked analysis in [c4exx-family-negative-result.md](c4exx-family-negative-result.md): the hoist appears exactly when both paths use the object). Exact on the first shape compile.
- `ForwardWordPair` sign-extends the word at object offset +2 and forwards it as the second argument of a cdecl pair call with first argument 0.
- `ResetWhenActive` clears the object fields `+0x1c`/`+0x20` and the activation global at `0x005d4698` when active (the shared zero register falls out naturally), then forwards the object with mode 0.

Reconstruction notes: ordinary C++ in [`small_forward_operations.cpp`](../src/reconstructed/small_forward_operations.cpp); no assembly. One filler iteration for the three independent zone displacements. See [the range manifest](small-forward-operations-ranges.json) and [the strict report](small-forward-operations-byteexact-report.json). Historical naming and ownership remain unverified.
