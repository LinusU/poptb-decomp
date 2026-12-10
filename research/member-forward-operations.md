# Member and forward operations (9 entries)

Status: **raw byte-exact**, 220/220 bytes across nine entries, all with direct caller evidence.

| function | range | bytes |
|---|---|---:|
| ConditionalForward160 | `[0x00160a30,0x00160a48)` | 24 |
| ObjCE::Operation | `[0x0016ce10,0x0016ce28)` | 24 |
| ObjE3::QueryStatus | `[0x0016e3a0,0x0016e3b8)` | 24 |
| FilterResult117 | `[0x00117200,0x00117219)` | 25 |
| InitPair126 | `[0x00126db0,0x00126dc9)` | 25 |
| StoreTripleResult | `[0x00146f30,0x00146f49)` | 25 |
| Obj173::Obj173 | `[0x00173c80,0x00173c99)` | 25 |
| HolderH::ReleaseH | `[0x001294c0,0x001294da)` | 26 |
| ZeroFillRegion | `[0x0002b910,0x0002b92b)` | 27 |

Recovered behavior:

- `ObjCE::Operation` forwards the argument to the sub-object member at `+0x38`, then raises bit `0x1` of the flags at `+0x14` — the object layout (`flags` at `+0x14`, sub-object at `+0x38`) is fixed by the exact byte shape.
- `ObjE3::QueryStatus` returns `0x190` when the field at `+0x20` is null, otherwise forwards it in ecx and converts the result with the branchless `cmp eax,1; sbb eax,eax` pair — `-1` exactly when the callee returns 0.
- `FilterResult117` filters the result of a fastcall through the global at `0x00afc2f4`: the specific error value `0x887601c2` (negative as signed) maps to 0, negative results pass through, non-negative results become 0. The nested negative-guard structure (not a compound condition) reproduces the exact `je`/`jl` layout.
- `InitPair126` is a three-operation static initializer ending in a **tail jump** — MSVC 4.2 emits the tail jump because the forwarded callee is `__fastcall` (register argument), confirming the earlier finding that stack-argument forwarding does not tail-optimize. The reference target memory order (`T126a` < `T126c` < `T126b`) had to be mirrored in the harness before displacements converged.
- `Obj173::Obj173` is the vtable-write constructor shape (vtable constant `0x594180` via `image_data`), with the `mov eax,esi` this-return falling out naturally.
- `ZeroFillRegion` — counted `for` loop reproducing `rep stosd` over `0x5e2` dwords at `0x008979d3`, plus tail dword store and call.

Reconstruction notes: ordinary C++ in [`member_forward_operations.cpp`](../src/reconstructed/member_forward_operations.cpp); no assembly. Member functions must be referenced cross-TU or MSVC discards/inlines the bodies — harness instantiation is the reliable pattern. Two coupled filler iterations for ten displacements. See [the range manifest](member-forward-operations-ranges.json) and [the strict report](member-forward-operations-byteexact-report.json). Historical naming and ownership remain unverified.
