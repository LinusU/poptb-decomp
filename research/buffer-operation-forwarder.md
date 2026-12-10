# Buffer operation forwarder

Status: **raw byte-exact**, 21/21 bytes at `0x0015b1f0`. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

`InvokeBufferOperation64` forwards two dword arguments to the operation at `0x0015b1b0` with `0x40` as the trailing size/count argument, returns the downstream result, and cleans twelve argument bytes. A direct-call scan found 14 callers, beginning at RVA `0x0000f878`.

The reconstruction is [`buffer_operation_forwarder.cpp`](../src/reconstructed/buffer_operation_forwarder.cpp), ordinary C++ with no assembly. Harness-only volatile filler places the empty downstream stub exactly `0x40` bytes before the reconstructed wrapper; the filler and stub are layout scaffolding only.

The linked map places the stub at candidate RVA `0x00001000` and the wrapper at candidate RVA `0x00001040`. The strict unmasked comparison in [the report](buffer-operation-forwarder-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](buffer-operation-forwarder-ranges.json). Historical naming, buffer semantics, translation-unit membership, and final whole-image link order remain unverified.
