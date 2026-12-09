# Nested object forwarders

Status: **raw byte-exact**, 42/42 bytes across three functions. The names are descriptive; no historical class or method ownership is claimed.

- `OuterVirtual::ForwardVirtual3c` at `0x00016d480` has one direct caller at `0x000170d55`. It loads the nested object at `+0x24` and invokes virtual slot `+0x3c` with one argument.
- `OuterDirect::ForwardUpper` at `0x00016d4c0` has one direct caller at `0x00016f10d`. It forwards one argument to the nested-object routine at `0x000170bd0` through object field `+0x20`.
- `OuterLowerDirect::ForwardLower` at `0x00016d990` has two direct callers, beginning at `0x00016d4b2`. It forwards one argument to the nested-object routine at `0x000170b10` through object field `+0x20`.

The reconstruction is [`nested_object_forwarders.c`](../src/reconstructed/nested_object_forwarders.c), ordinary C++ with no assembly. Direct virtual and member-function dispatch naturally reproduce MSVC 4.2's receiver scheduling. Harness-only padding places the two downstream direct-call stubs at their reference displacements (`0x3710` and `0x3180` bytes); the padding is layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked [virtual](nested-virtual-forwarder-byteexact-report.json), [upper](nested-upper-forwarder-byteexact-report.json), and [lower](nested-lower-forwarder-byteexact-report.json) reports all have zero unmatched bytes.
