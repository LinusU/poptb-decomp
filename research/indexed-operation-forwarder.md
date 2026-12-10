# Indexed operation forwarder

Status: **raw byte-exact**, 26/26 bytes at `0x0012fb70`. Names are descriptive.

`InvokeIndexedOperation15` invokes the operation at `0x0012fa60` with its first argument, constant index `15`, its second argument, and its third argument. It returns the downstream result and cleans sixteen argument bytes. A direct-call scan found 1 callers, beginning at RVA `0x01471f7`.

The reconstruction is [`indexed_operation_forwarder.cpp`](../src/reconstructed/indexed_operation_forwarder.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](indexed-operation-forwarder-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-operation-forwarder-ranges.json). Historical naming, index semantics, translation-unit membership, and final link order remain unverified.
