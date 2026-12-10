# Byte and wide operation forwarders

Status: **raw byte-exact**, 44/44 bytes across two small wrappers. The operation names are descriptive; no historical ownership or CRT attribution is claimed.

`InvokeByteOperation4` at `0x00165000` forwards its dword argument to the operation at `0x00165020` with trailing constants zero and four. It has one direct caller at RVA `0x0015d7bf`.

`InvokeWideOperationZero` at `0x0015c2e0` forwards three dword arguments to the operation at `0x0015c300` and appends a zero fourth argument. It has one direct caller at RVA `0x000262e7`.

The reconstructions are [`byte_operation_forwarder.cpp`](../src/reconstructed/byte_operation_forwarder.cpp) and [`wide_operation_forwarder.cpp`](../src/reconstructed/wide_operation_forwarder.cpp), ordinary C++ with no assembly. Their 18- and 26-byte bodies naturally place each empty downstream stub at the next 16-byte boundary, exactly `0x20` after the corresponding wrapper. Those stubs are layout scaffolding only and are not counted as reconstructed logic.

The strict unmasked comparison in [the report](other-operation-forwarders-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](other-operation-forwarders-ranges.json). Historical naming, downstream semantics, translation-unit membership, and final whole-image link order remain unverified.
