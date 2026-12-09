# Explicit-object virtual forwarders

Status: **raw byte-exact**, 51/51 bytes across three functions. The names are descriptive; no historical class or method ownership is claimed.

- `InvokeGuardedVirtual14` at `0x00016e030` has one direct caller at `0x0008c371`. It returns `0x130` for a null object and otherwise invokes virtual slot `+0x14`.
- `InvokeVirtual28` at `0x00016e050` has three direct callers, beginning at `0x0001706b2`. It invokes virtual slot `+0x28`.
- `InvokeVirtual2c` at `0x00016e060` has two direct callers, beginning at `0x000170f81`. It invokes virtual slot `+0x2c`.

The reconstruction is [`explicit_virtual_forwarders.c`](../src/reconstructed/explicit_virtual_forwarders.c), ordinary C++ with no assembly. Direct virtual dispatch naturally reproduces MSVC 4.2's receiver/vtable sequence and stdcall cleanup exactly.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](explicit-virtual-forwarders-byteexact-report.json) has zero unmatched bytes.
