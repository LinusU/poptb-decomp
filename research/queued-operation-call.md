# Queued operation call

Status: **raw byte-exact**, 25/25 bytes at `0x0005b6c0`. Names are descriptive.

`InvokeQueuedOperationZeroingFlag` clears dword `0x00749cdc`, forwards dword `0x00749cd8` to the immediately following operation at `0x0005b6e0`, and returns after removing the stack argument. A direct-call scan found one caller at RVA `0x0002ceeb`.

The reconstruction is [`queued_operation_call.cpp`](../src/reconstructed/queued_operation_call.cpp), ordinary C++ with no assembly. The extern image-data array reproduces the reference's direct absolute memory operands. Harness layout places the downstream stub at the next aligned function boundary, matching the reference's short forward displacement; the stub is layout scaffolding only. The strict unmasked comparison in [the report](queued-operation-call-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](queued-operation-call-ranges.json). Historical naming, data ownership, translation-unit membership, and final link order remain unverified.
