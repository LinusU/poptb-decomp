# Virtual dispatch and bitfield operations (6 entries)

Status: **raw byte-exact**, 183/183 bytes across six entries, all with direct caller evidence (`DispatchOrFallback` has 64).

| function | range | bytes |
|---|---|---:|
| DispatchOrFallback | `[0x00151240,0x00151260)` | 32 |
| ForwardVirtual3 | `[0x0012a7e0,0x0012a800)` | 32 |
| Obj283::Obj283 | `[0x000283d0,0x000283ef)` | 31 |
| Forward3Args | `[0x0014df00,0x0014df1a)` | 26 |
| ClearBitAndCall | `[0x00101be0,0x00101c00)` | 32 |
| StaticInit126d | `[0x00126d50,0x00126d6e)` | 30 |

Recovered behavior and significant findings:

- `DispatchOrFallback` calls the function pointer at object field `+0x44` when present, else a direct fallback. **The struct-member access form is required** — writing the indirect call through a locally cached pointer or a double-indirect expression makes MSVC allocate the argument registers differently (the exact form reproduces `eax`=object, `ecx`=argument, `edx`=callback).
- `ForwardVirtual3` forwards three arguments to **vtable slot 14** (`+0x38`) of the global object at `0x00d05af0` — a pure virtual dispatch with no direct-call displacement at all.
- `Obj283::Obj283` writes the base vtable `0x58f190`, runs the base constructor, then overwrites with the derived vtable `0x58f198` and runs a member initializer — a two-stage construction sequence.
- `ClearBitAndCall` — significant encoding finding: the reference uses the imm16 form of `and` (`66 81 e1 dfff`) which MSVC never emits for ordinary short arithmetic (it shrinks to imm8 across four variants). **A C++ bitfield member** at offset `+0x76` embedded in the object struct reproduces the exact encoding — strong evidence the original object uses bitfield flags. The bitfield must be embedded in the object struct; access through a separate pointer variable changes the register allocation.
- `StaticInit126d` is a sibling of `InitPair126` — same dword-zero + two-fastcall-initializer pattern ending in a tail jump.

Reconstruction notes: ordinary C++ in [`virtual_dispatch_operations.cpp`](../src/reconstructed/virtual_dispatch_operations.cpp); no assembly. The reference target memory order for two multi-call entries required stub reordering before displacements converged (target of the second call lies *before* the first in `Obj283`). See [the range manifest](virtual-dispatch-operations-ranges.json) and [the strict report](virtual-dispatch-operations-byteexact-report.json). Historical naming and ownership remain unverified.
