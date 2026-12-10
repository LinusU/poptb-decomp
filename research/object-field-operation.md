# Object field operation

Status: **raw byte-exact**, 13/13 bytes at `0x00176800`. Names are descriptive.

`InvokeFieldOperation` invokes the object operation at `0x00176940` using the observed receiver-in-`ecx` convention, then returns the dword field at object offset `+0x24`. A direct-call scan found 2 callers, beginning at RVA `0x0170e83`.

The reconstruction is [`object_field_operation.cpp`](../src/reconstructed/object_field_operation.cpp), ordinary C++ with no assembly. Harness-only filler places the empty downstream stub exactly `0x140` bytes after the wrapper; filler and stub are layout scaffolding only. The strict unmasked comparison in [the report](object-field-operation-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-field-operation-ranges.json). Historical naming, object semantics, translation-unit membership, and final link order remain unverified.
