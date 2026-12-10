# Byte command wrappers

Status: **raw byte-exact**, 76/76 bytes across two adjacent wrappers. Names are descriptive.

`InvokeByteCommand22` at `0x000163e0` and `InvokeByteCommand23` at `0x00016410` each create a four-byte command area, store their byte argument after operation byte `0x16` or `0x17`, and invoke the operation at `0x000160d0` with mode `-2`, a pointer to the two operation bytes, size two, and two zero trailing arguments. Direct-call scans found 1 caller for the first wrapper, beginning at RVA `0x000107b8`, and 1 caller for the second, beginning at RVA `0x0001077b`.

The reconstruction is [`byte_command_wrappers.cpp`](../src/reconstructed/byte_command_wrappers.cpp), ordinary C++ with no assembly. Writing the value byte before the operation byte reproduces MSVC 4.2's exact local-store scheduling. Harness-only filler places the empty downstream stub before the wrappers at the reference-relative distance; filler and the stub are layout scaffolding only. The strict unmasked comparison in [the report](byte-command-wrappers-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](byte-command-wrappers-ranges.json). Historical naming, command semantics, translation-unit membership, and final link order remain unverified.
