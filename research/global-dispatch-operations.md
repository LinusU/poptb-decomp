# Global dispatch operations

Status: **raw byte-exact**, 193/193 bytes across five functions. The names are descriptive; no historical ownership is claimed.

- `InvokeGlobalPairFirst` at `0x00127b10` creates an eight-byte pair on the stack, invokes table slot `+0x08` through the table pointer at dword `0x5e0900` with dword `0x5e0904`, the pair address, and the input value, then returns the first pair element. The wrapper explicitly cleans the cdecl arguments and local frame. A direct-call scan found 42 callers, beginning at RVA `0x00015b32`.
- `InvokeGlobalPairSecond` at `0x00127b40` is the same operation except it returns the second pair element. A direct-call scan found 84 callers, beginning at RVA `0x00015c40`.
- `InvokeGlobalMethod30` at `0x00127eb0` loads the dispatch object from dword `0xd05af0` and invokes virtual slot `+0x30` with five input arguments. A direct-call scan found three callers, beginning at RVA `0x000e3d4c`.
- `InvokeGlobalMethod3C` at `0x0012c300` uses the same receiver and five-argument shape but invokes virtual slot `+0x3c`. A direct-call scan found three callers, beginning at RVA `0x00116395`.
- `ReleaseGuardedObjectField` at `0x0012be20` is a member-shaped release operation. When object field `+0x04` is nonzero and field `+0x08` is zero, it invokes external indirect slot `0xd0c6c8` with field `+0x00`, one, and zero, then clears field `+0x04`. A direct-call scan found 16 callers, beginning at RVA `0x000fcb1d`.

The reconstruction is [`global_dispatch_operations.cpp`](../src/reconstructed/global_dispatch_operations.cpp), ordinary C++ with no assembly. The pair operation is modeled as an explicit cdecl function-table slot because the reference does not place the table pointer in the `thiscall` receiver register and the wrapper explicitly cleans the arguments. In contrast, the five-argument dispatch wrappers use ordinary C++ virtual dispatch, which naturally reproduces MSVC 4.2's receiver-in-`ecx` sequence. Harness-controlled spanning-array placement gives globals and external slots their reference absolute addresses; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](global-dispatch-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](global-dispatch-operations-ranges.json). Historical names, table ownership, downstream pair semantics, translation-unit membership, and final link order remain unverified.
