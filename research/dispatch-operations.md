# Dispatch operations

Status: **raw byte-exact**, 59/59 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `DispatchRecord24` at `0x0005d7f0` loads index dword `0x749cec`, selects the first dword of the corresponding 24-byte record based at `0x5da03c`, and tail-jumps to that handler when nonzero. A direct-call scan found one caller at RVA `0x000c5c28`.
- `InitializeVtableObject` at `0x001764b0` stores table address `0x594388` in the object header, passes the object offset `+0x78` through external indirect slot `0xd0c6f8`, and returns. A direct-call scan found one caller at RVA `0x001701f8`.
- `InvokeDispatchPair` at `0x00157e40` invokes the callback at object offset `+0x24` with the object field at `+0x28` and its first argument, then removes both outgoing arguments. A direct-call scan found two callers, beginning at RVA `0x00150301`.

The reconstruction is [`dispatch_operations.cpp`](../src/reconstructed/dispatch_operations.cpp), ordinary C++ with no assembly. The harness uses controlled spanning-array placement for globals, tables, and indirect slots; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](dispatch-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](dispatch-operations-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.
