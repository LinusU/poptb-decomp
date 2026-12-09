# Device handle operations

Status: **raw byte-exact**, 98/98 bytes across three functions. Names are descriptive; no historical ownership is claimed.

- `QueryDeviceHandle` zeroes its output pointer, conditionally invokes table slot `0xd0c820` with the handle at object offset `+0x0c` and the output pointer, and zeroes the output again when the interface result is nonzero. Its entry VA is embedded at `.rdata` RVA `0x00193e38`.
- `ReleaseDeviceHandle` conditionally invokes table slot `0xd0c81c` with the same handle, then clears the handle field. Its entry VA is embedded at `.rdata` RVA `0x00193e3c` and duplicated at `0x00193e64`.
- `InvokeDeviceSlot7e8` invokes table slot `0xd0c7e8` with the handle, its first argument, zero, and its second argument, converting a zero interface result to zero and a nonzero result to `-1`. Its entry VA is embedded at `.rdata` RVA `0x00193fc0`.

The reconstruction is [`device_handle_operations.c`](../src/reconstructed/device_handle_operations.c), ordinary C++ with no assembly. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference; this is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](device-handle-operations-byteexact-report.json) has zero unmatched bytes. Historical names, exact interface operation meanings, translation-unit membership, and final link order remain unverified.
