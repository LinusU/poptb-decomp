# Three-argument forwarder

Status: **raw byte-exact**, 24/24 bytes at `0x00126280`. The operation name is descriptive; no historical ownership or CRT attribution is claimed.

`InvokeFileOperation` forwards three dword arguments unchanged to the operation at `0x00126300`, returns its result, and cleans all twelve argument bytes in the outer frame. A direct-call scan found 29 callers, beginning at RVA `0x0000c740`. The downstream operation uses file-related system resources, but this wrapper's historical CRT or helper name remains unverified.

The reconstruction is [`three_arg_forward.cpp`](../src/reconstructed/three_arg_forward.cpp), ordinary C++ with no assembly. Harness-only volatile filler places the empty implementation stub exactly `0x80` bytes after the reconstructed wrapper, reproducing the forward call displacement. The filler and stub are layout scaffolding only.

The linked map places `InvokeFileOperation` at candidate RVA `0x00001000` and `InvokeFileOperationImplementation` at candidate RVA `0x00001080`. The strict unmasked comparison in [the report](three-arg-forward-byteexact-report.json) covers only the reconstructed 24-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](three-arg-forward-ranges.json). Historical naming, downstream semantics, translation-unit membership, and final whole-image link order remain unverified.
