# Static data forwarder

Status: **raw byte-exact**, 14/14 bytes at `0x0003dd20`. Names are descriptive.

`InvokeStaticDataForward` passes the observed static-data address constant `0x89798d` to the operation at `0x0003de90` and cleans the stack argument. A direct-call scan found 1 callers, beginning at RVA `0x00a4b51`.

The reconstruction is [`static_data_forwarder.cpp`](../src/reconstructed/static_data_forwarder.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](static-data-forwarder-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-data-forwarder-ranges.json). Historical naming, data ownership, operation semantics, translation-unit membership, and final link order remain unverified.
