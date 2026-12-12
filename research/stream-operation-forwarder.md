# Stream operation forwarder

Later evidence in [startup options](startup-options.md) identifies this as the CRT atoi wrapper. The original probe follows.

Status: **raw byte-exact**, 14/14 bytes at `0x0015d4d0`. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

`InvokeStreamOperation` forwards one dword argument to the operation at `0x0015d420`, returns the downstream result, and cleans the stack argument. A direct-call scan found five callers, beginning at RVA `0x000a5452`.

The reconstruction is [`stream_operation_forwarder.cpp`](../src/reconstructed/stream_operation_forwarder.cpp), ordinary C++ with no assembly. Harness-only volatile filler places the empty downstream stub exactly `0xb0` bytes before the reconstructed wrapper. The filler and stub are layout scaffolding only.

The linked map places the stub at candidate RVA `0x00001000` and the wrapper at candidate RVA `0x000010b0`. The strict unmasked comparison in [the report](stream-operation-forwarder-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](stream-operation-forwarder-ranges.json). Historical naming, stream semantics, translation-unit membership, and final whole-image link order remain unverified.
