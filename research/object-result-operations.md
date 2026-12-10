# Object result operations

Status: **raw byte-exact**, 88/88 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `ReleaseExternalHandle` at `0x00175740` checks a handle at object offset `+0x00`; when it is not `-1`, it passes the handle and the context pointer at `+0x04` through external indirect slot `0xd0c924`, then stores `-1` back into the handle field. A direct-call scan found one caller at RVA `0x0016e2d6`.
- `NotifyInnerObject` at `0x00129e60` loads the object at record field `+0x4c`, invokes table slot `+0x80` with that object and zero, then clears record field `+0x18`. A direct-call scan found 17 callers, beginning at RVA `0x0002abb5`.
- `InvokeTableResult` at `0x00030b90` invokes table slot `+0x80` with the input object and zero, then applies a bitwise nonzero mask to the result. The `result & (result ? -1 : 0)` formulation reproduces MSVC 4.2's `cmp`/`adc`/`and` sequence exactly. A direct-call scan found five callers, beginning at RVA `0x00028e13`.

The reconstruction is [`object_result_operations.cpp`](../src/reconstructed/object_result_operations.cpp), ordinary C++ with no assembly. The table operations are modeled as explicit function-table structures because the object is passed as an explicit stack argument rather than through the C++ `thiscall` receiver register. Harness-controlled spanning-array placement reproduces the absolute external-slot operand in `ReleaseExternalHandle`; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](object-result-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-result-operations-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.
