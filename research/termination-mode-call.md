# Termination mode call

Status: **raw byte-exact**, 11/11 bytes at `0x0015e370`. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

`InvokeTerminationMode1` invokes the operation at `0x0015e380` with mode one and cleans the stack argument. A direct-call scan found one caller at RVA `0x0015dfc0`.

The reconstruction is [`termination_mode_call.cpp`](../src/reconstructed/termination_mode_call.cpp), ordinary C++ with no assembly. The 11-byte body naturally ends before the next 16-byte object boundary, so the empty downstream stub lands exactly `0x10` bytes later without filler; it is layout scaffolding only and is not counted as reconstructed logic.

The strict unmasked comparison in [the report](termination-mode-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](termination-mode-call-ranges.json). Historical naming, termination semantics, translation-unit membership, and final whole-image link order remain unverified.
