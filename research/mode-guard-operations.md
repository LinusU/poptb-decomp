# Mode-guard operations (2 entries)

Status: **raw byte-exact**, 53/53 bytes across two entries, both 16-aligned and `int3`-delimited with `.data` references.

| function | range | bytes |
|---|---|---:|
| GuardedFieldTail | `[0x00043800,0x00043819)` | 25 |
| SignExtendedBoolCall | `[0x000250f0,0x0002510c)` | 28 |

Recovered behavior:

- `GuardedFieldTail`: when bit 2 of the mode byte at `0x0089c661` is clear and the argument object's field `+0x1b` equals 1, tail-delegates to a mode operation. Uses the argument-free tail-jump emission confirmed in [mode-tail-dispatch.md](mode-tail-dispatch.md).
- `SignExtendedBoolCall`: sign-extends the byte at `0x0089c6f0` (`movsx`), passes it with the argument object to a two-argument cdecl target, and booleanizes the result — the reference's `cmp eax,1; sbb eax,eax; inc eax` idiom falls out of `return target(...)!=0` directly.

Reconstruction notes: ordinary C++ in [`mode_guard_operations.cpp`](../src/reconstructed/mode_guard_operations.cpp); no assembly. Both shapes were exact on the first probe compile; only the two forward displacements needed one filler iteration each (independent per-object layout). See [the range manifest](mode-guard-operations-ranges.json) and [the strict report](mode-guard-operations-byteexact-report.json). Historical naming and ownership remain unverified.
