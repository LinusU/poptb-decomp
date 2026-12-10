# Indirect object operations

Status: **raw byte-exact**, 115/115 bytes across five functions. The names are descriptive; no historical ownership is claimed.

- `InvokeIndirectConstant` at `0x00126390` calls external indirect slot `0xd0c7a0` with its argument followed by `0,0,1`. A direct-call scan found one caller at RVA `0x00159984`.
- `InvokeIndirectQuad` at `0x001263b0` calls the same slot with its three arguments in positions one, two, and four, and zero in position three. A direct-call scan found four callers, beginning at RVA `0x0009ac63`.
- `InvokeIndirectBoolean` at `0x00126560` calls external indirect slot `0xd0c5f8` with its two arguments separated by zero and returns `-1` when the downstream result is zero. A direct-call scan found four callers, beginning at RVA `0x0002747f`.
- `ReleaseInnerObject` at `0x00129c50` invokes table slot `+0x08` through the object pointer stored at outer field `+0x4c`, passing that object pointer as an explicit argument; it then clears the field and returns zero. A direct-call scan found five callers, beginning at RVA `0x0012d8e8`.
- `ReleaseField14` at `0x0016e380` is a thiscall-shaped guard that releases nonzero field `+0x14` through external indirect slot `0xd0c918` and clears the field. A direct-call scan found four callers, beginning at RVA `0x0016e2b0`.

The reconstruction is [`indirect_object_operations.cpp`](../src/reconstructed/indirect_object_operations.cpp), ordinary C++ with no assembly. `ReleaseInnerObject` uses an explicit function-table structure because the reference passes the object as a stack argument and does not use the C++ `thiscall` receiver register. The harness uses controlled spanning-array placement for external indirect slots; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](indirect-object-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indirect-object-operations-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.
