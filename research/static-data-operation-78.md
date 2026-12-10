# Static data operation at 0x5e3c78

Status: **raw byte-exact**, 24/24 bytes at `0x00167260`. Names are descriptive.

`InvokeStaticDataOperation78` invokes the operation at `0x00167070` with its two dword arguments and the observed static-data address constant `0x5e3c78` as the trailing argument. It returns the downstream result and cleans twelve argument bytes. A direct-call scan found 1 callers, beginning at RVA `0x01672ec`.

The reconstruction is [`static_data_operation_78.cpp`](../src/reconstructed/static_data_operation_78.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-data-operation-78-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-data-operation-78-ranges.json). Historical naming, data ownership, operation semantics, translation-unit membership, and final link order remain unverified.
