# Member wrapper operations (6 entries)

Status: **raw byte-exact**, 99/99 bytes across six `thiscall` member wrappers, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| Obj12b::Reinit | `0x0012b780` | 19 |
| ObjB08::InvokePair | `0x000b0820` | 17 |
| Obj128::ConditionalInvoke | `0x001282d0` | 17 |
| Obj155::ForwardIfPresent | `0x00155410` | 17 |
| Obj16e::InvokeBoth | `0x0016e830` | 17 |
| Obj12a::Chain | `0x0012a480` | 12 |

Recovered behavior:

- `Obj12b::Reinit` — loads `field8` **before** overwriting the vtable pointer with `0x591b40` (the load ordering is significant and falls out of the natural source order), then forwards the field to a cdecl target. 20 callers — the most-referenced entry in this batch.
- `ObjB08::InvokePair` — virtual dispatch through slot 11 (`call [eax+0x2c]`) followed by a direct member call; the object pointer is preserved in `esi` across the virtual call and reloaded into `ecx` for the member call.
- `Obj128::ConditionalInvoke` — invokes `T(0, this)` only when the head dword at offset 0 is nonzero.
- `Obj155::ForwardIfPresent` — forwards the object-sized field at `+0x404` to a **stdcall** target when nonzero — the absence of caller cleanup identifies the callee convention.
- `Obj16e::InvokeBoth` — two member calls in sequence; the converged filler geometry independently corroborates that in the reference the *second* callee lies 0xd4 bytes closer than the first.
- `Obj12a::Chain` — invokes a member operation and returns `this` — the chaining-accessor shape.

Process note: member-to-member direct calls inside one translation unit compile to fixed small displacements; to reproduce reference displacements the callee members must be defined in separate stub translation units, exactly as with free functions.

Reconstruction notes: ordinary C++ in [`member_wrapper_operations.cpp`](../src/reconstructed/member_wrapper_operations.cpp); no assembly. See [the range manifest](member-wrapper-operations-ranges.json) and [the strict report](member-wrapper-operations-byteexact-report.json). Historical naming and ownership remain unverified.
