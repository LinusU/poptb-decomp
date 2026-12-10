# Forwarding wrappers (6 entries)

Status: **raw byte-exact**, 78/78 bytes across 6 aligned 13-byte forwarding wrappers. Every entry is 16-aligned, and each is referenced from `.data` (vtable or handler-table slots at `0x192d24`, `0x1930a8`, `0x1930ac`, `0x193ec4`, `0x194138`, `0x194bb8`), giving strong entry evidence.

| function | range | shape |
|---|---|---|
| ForwardMemberValueA | `[0x00155e00,0x00155e0d)` | member field forwarder |
| ForwardMemberValueB | `[0x00159970,0x0015997d)` | member field forwarder |
| ForwardMemberValueC | `[0x00159980,0x0015998d)` | member field forwarder |
| ForwardStackValueA | `[0x0016f1b0,0x0016f1bd)` | stack argument forwarder |
| ForwardStackValueB | `[0x00173a50,0x00173a5d)` | stack argument forwarder |
| ForwardStackValueC | `[0x00178280,0x0017828d)` | stack argument forwarder |

Recovered behavior: the member family loads the pointer-sized field at offset `0x10` of the `__fastcall` object and passes it to a downstream callee (`cdecl` — the wrapper performs the `add esp,4` cleanup). The stack family forwards its own `__stdcall` argument to a `__stdcall` callee, which is why no cleanup appears between the call and `ret 4`. Call directions vary: `0x159970`/`0x159980`/`0x16f1b0` call backward, the others forward; the iterative harness reproduced all six displacements exactly in two rounds.

Screening note: two similar 13-byte candidates at `0x00087920` and `0x0016ea20` were rejected — they read `[ebp-0x10]` without establishing a frame, marking them as exception-handling funclets rather than standalone functions (see [the tail-fragment negative result](tail-fragment-negative-result.md)).

Reconstruction notes: ordinary C++ in [`forwarding_wrappers.cpp`](../src/reconstructed/forwarding_wrappers.cpp); no assembly. Harness-only filler arrays in `.text` reproduced the call displacements. See [the range manifest](forwarding-wrappers-ranges.json) and [the strict report](forwarding-wrappers-byteexact-report.json). Historical naming and ownership remain unverified.
