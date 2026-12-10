# Periodic record dispatch

Status: **raw byte-exact**, 39/39 bytes at `0x0001c6d0`. The names are descriptive; no historical ownership is claimed.

`CheckPeriodicRecord` tests bit `0x20` in byte `0x89d17c`. When set, it subtracts the dword at `0x89d188` from the dword at `0x96aa92`, divides the unsigned interval by 12, and tail-dispatches to the periodic-record operation at reference RVA `0x0001c520` when the quotient is zero. A direct-call scan found one caller at RVA `0x0001b5ff`.

The reconstruction is [`periodic_record_dispatch.cpp`](../src/reconstructed/periodic_record_dispatch.cpp), ordinary C++ with no assembly. The natural unsigned division reproduces the reference's explicit zero-extension and one-operand `div`. Harness-controlled data placement reproduces the absolute memory operands. A placeholder downstream operation plus referenced filler entries reproduce the target's reference-relative backward displacement; the placeholder and filler are linkage evidence only and are not claims about the downstream operation's implementation.

The strict unmasked comparison in [the report](periodic-record-dispatch-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](periodic-record-dispatch-ranges.json). Historical names, the downstream operation body, translation-unit membership, and final link order remain unverified.
