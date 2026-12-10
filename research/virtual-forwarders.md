# Virtual dispatch forwarders (4 copies)

Status: **raw byte-exact**, 152/152 bytes across 4 byte-identical copies of a conditional virtual-dispatch forwarder. Each copy is referenced from its own vtable in `.data` (at `0x001919b4`, `0x001919f4`, `0x00191a34`, `0x00191a74` — the tightly clustered references are vtable slots), and each entry is 16-aligned and `int3`-delimited.

| function | range | bytes | vtable pointer RVA |
|---|---|---:|---|
| copy 0 | `[0x00130c60,0x00130c86)` | 38 | `0x001919b4` |
| copy 1 | `[0x00134370,0x00134396)` | 38 | `0x00191a34` |
| copy 2 | `[0x00139b10,0x00139b36)` | 38 | `0x00191a74` |
| copy 3 | `[0x0013eb20,0x0013eb46)` | 38 | `0x001919f4` |

Recovered behavior: a `thiscall` member function taking three stack arguments. When bit `0x4` of the byte at `0x00d05b14` is set it forwards the call to vtable slot 2 (`call [eax+8]`); otherwise to vtable slot 3 (`call [eax+0xc]`). Both branches keep their own unmerged `ret 0xc` epilogues.

Key reconstruction facts:

- The function must be modeled as a real **member function**: `__fastcall` cannot reproduce the convention because MSVC passes its first two arguments in `ecx`/`edx`, while the reference passes only `this` in `ecx` and all three arguments on the stack (`ret 0xc`).
- Initial 32-byte size estimates were wrong: the `je` branch target lies past the first `ret`, and the true body spans both vslot call sites (38 bytes). This is another instance where padding-only boundary analysis undercounts, and disassembly of the branch structure is required — see the caveats in [the tail-fragment negative result](tail-fragment-negative-result.md).
- The argument marshalling (loading arguments into registers before the test, reloading the first argument after two pushes change the stack frame) is reproduced naturally by MSVC 4.2 `/O2` once the calling convention is correct.

Reconstruction notes: ordinary C++ in [`virtual_forwarders.cpp`](../src/reconstructed/virtual_forwarders.cpp); no assembly and no harness filler — indirect vtable calls need no displacement scaffolding. The four copies are four distinct class methods in the reference (distinct vtables); identical bytes reflect identical source shape compiled in different translation units. See [the range manifest](virtual-forwarders-ranges.json) and [the strict report](virtual-forwarders-byteexact-report.json). Historical naming and ownership remain unverified.
