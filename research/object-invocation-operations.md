# Object invocation operations

Status: **raw byte-exact**, 82/82 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `InvokeTable4Zero` at `0x0015a150` invokes virtual slot `+0x04` on its third argument with the first two arguments, discards the downstream result, returns zero, and cleans twelve stack bytes. A scan found no direct calls or embedded pointers; its compiler-aligned padding and complete stdcall body are the current entry evidence, so its reachability remains unverified.
- `InvokeInner20` at `0x001782b0` is a member-shaped forwarder with `ecx` as the outer receiver. It loads the inner object at field `+0x14` and invokes virtual slot `+0x20` with the three input arguments. A scan found no direct calls or embedded pointers; its compiler-aligned padding and complete member body are the current entry evidence, so its reachability remains unverified.
- `SynchronizeField10` at `0x00159d00` invokes virtual slot `+0x14` on the object at field `+0x04`. When the result differs from field `+0x10`, it invokes virtual slot `+0x0c` with that field and zero. A direct-call scan found four callers, beginning at RVA `0x00159afe`.

The reconstruction is [`object_invocation_operations.cpp`](../src/reconstructed/object_invocation_operations.cpp), ordinary C++ with no assembly. Ordinary virtual dispatch is essential: MSVC 4.2 places the receiver in `ecx` and does not push it, matching the reference exactly. Explicit function-table formulations incorrectly added an object push in probes and were rejected.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](object-invocation-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-invocation-operations-ranges.json). Historical names, class ownership, translation-unit membership, final link order, and the reachability of the first two aligned bodies remain unverified.
