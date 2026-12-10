# External invocation operations

Status: **raw byte-exact**, 92/92 bytes across four functions. The names are descriptive; no historical ownership is claimed.

- `InvokeIndirectFalse` at `0x00126540` calls external indirect slot `0xd0c794` with two arguments and returns `-1` when the downstream result is zero. A direct-call scan found three callers, beginning at RVA `0x00042ec0`.
- `InvokeOffsetPair` at `0x001769f0` is a stdcall wrapper that adds `0x7800` to its first argument, invokes external indirect slot `0xd0c724` with that pointer and the second argument, and returns the downstream result. A direct-call scan found three callers, beginning at RVA `0x00176a44`.
- `InitializeExternalObject` at `0x0012bd70` is a thiscall-shaped initializer. It invokes external indirect slot `0xd0c6d0` with `(0,1,1,0)`, stores the result in the object header, and returns the object pointer. A direct-call scan found six callers, beginning at RVA `0x000fc86d`.
- `InvokeGuardedObject` at `0x00126fd0` tests object pointer dword `0xd059b0`; when nonzero it reloads the pointer into `ecx` and tail-jumps to the method at `0x0012e060`, otherwise it returns zero. A direct-call scan found one caller at RVA `0x0009cc8a`.

The reconstructions are [`external_invocation_operations.cpp`](../src/reconstructed/external_invocation_operations.cpp) and [`guarded_object_dispatch.cpp`](../src/reconstructed/guarded_object_dispatch.cpp), ordinary C++ with no assembly. Harness-only padding places the guarded downstream method exactly `0x7090` bytes after its caller; the padding and empty downstream stub are layout scaffolding, not reconstructed logic. Controlled data placement gives globals and external indirect slots their reference absolute addresses and is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked comparisons in [the invocation report](external-invocation-operations-byteexact-report.json) and [the guarded-dispatch report](guarded-object-dispatch-byteexact-report.json) have zero unmatched bytes, with mappings in [this manifest](external-invocation-operations-ranges.json) and [this manifest](guarded-object-dispatch-ranges.json). Historical names, downstream semantics, translation-unit membership, and final link order remain unverified.
