# Mode operation forwarders

Status: **raw byte-exact**, 36/36 bytes across two adjacent wrappers. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

Both wrappers forward their dword argument to the shared operation at `0x0015d5c0`, differing only in the constant second argument. `InvokeModeOperation0` at `0x0015d580` supplies mode zero and has four direct callers, beginning at RVA `0x00100331`. `InvokeModeOperation1` at `0x0015d5a0` supplies mode one and has three direct callers, beginning at RVA `0x0015d848`. Both supply zero as the trailing argument, return the downstream result, and clean twelve argument bytes.

The reconstruction is [`mode_operation_forwarders.cpp`](../src/reconstructed/mode_operation_forwarders.cpp), ordinary C++ with no assembly. Their natural 18-byte bodies and 16-byte object alignment reproduce the reference layout: the second wrapper begins `0x20` after the first, and the empty downstream stub begins another `0x20` later. The stub is layout scaffolding only; the real downstream operation is not counted here.

The strict unmasked comparison in [the report](mode-operation-forwarders-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode-operation-forwarders-ranges.json). Historical naming, downstream semantics, translation-unit membership, and final whole-image link order remain unverified.
