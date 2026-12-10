# Field operation test

Status: **raw byte-exact**, 33/33 bytes at `0x0016e3c0`. Names are descriptive.

`InvokeFieldOperationTest` loads an operation object from field `+0x20`. When absent it returns `0x190`; otherwise it invokes the object's operation at `0x001757a0` with the supplied argument and converts a zero result to `-1` while other nonnegative results become zero. A direct-call scan found 3 callers, beginning at RVA `0x0008b3c9`.

The reconstruction is [`field_operation_test.cpp`](../src/reconstructed/field_operation_test.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the long forward call displacement; filler and the empty downstream method stub are layout scaffolding only. The strict unmasked comparison in [the report](field-operation-test-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](field-operation-test-ranges.json). Historical naming, ownership semantics, translation-unit membership, and final link order remain unverified.
