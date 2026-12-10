# Object release operations

Status: **raw byte-exact**, 121/121 bytes across four functions. The names are descriptive; no historical ownership is claimed.

- `ReleaseFieldEC` at `0x00120b40` checks the object pointer at field `+0xec`, invokes table slot `+0x08` with that object as an explicit argument when nonzero, and clears the field. Entry evidence is an embedded VA at `.rdata` RVA `0x0018f6ec`.
- `StoreMethod8Result` at `0x0008c060` is a C++-member-shaped operation with `ecx` as the receiver and two stack arguments. When the second argument is nonzero, it invokes table slot `+0x08` on the first argument with the second as a parameter; when that result is nonzero, it stores the result in the second object's field `+0x08`. Entry evidence is four embedded VAs at `.rdata` RVAs `0x0018f5e0`, `0x0018f5f0`, `0x0018f600`, and `0x0018f610`.
- `ReleaseGlobalObject` at `0x0007c770` tests object dword `0x59df74`, invokes table slot `+0x08` when nonzero, and clears the dword. A direct-call scan found three callers, beginning at RVA `0x000b4d8a`.
- `InvokeRootMethod5C` at `0x000287c0` loads the root object from dword `0xafc2f4`, loads its field `+0x648`, and invokes table slot `+0x5c` with that inner object followed by the two input arguments. A direct-call scan found three callers, beginning at RVA `0x00056602`.

The reconstruction is [`object_release_operations.cpp`](../src/reconstructed/object_release_operations.cpp), ordinary C++ with no assembly. Table slots are modeled as explicit function-table structures because the reference passes objects explicitly on the stack rather than using the C++ `thiscall` receiver register for the inner object. `StoreMethod8Result` is nevertheless a member function for its outer receiver, reproducing MSVC 4.2's `ecx` plus two-stack-argument layout exactly. Harness-controlled spanning-array placement reproduces the reference absolute global addresses; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](object-release-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-release-operations-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.
