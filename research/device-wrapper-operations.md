# Device wrapper operations

Status: **raw byte-exact**, 78/78 bytes across three functions. Names are descriptive; no historical ownership is claimed.

Each method invokes a function pointer stored in the external-interface table, passing the device handle at object offset `+0x0c`, zero, and one. Each converts a zero interface result to zero and a nonzero result to `-1` using the reference's `cmp`/`adc` form:

- `InvokeDeviceSlot804` uses table slot `0xd0c804`; its entry VA is embedded at `.rdata` RVA `0x00193f60`.
- `InvokeDeviceSlot800` uses table slot `0xd0c800`; its entry VA is embedded at `.rdata` RVA `0x00193f64`.
- `InvokeDeviceSlot7fc` uses table slot `0xd0c7fc`; its entry VA is embedded at `.rdata` RVA `0x00193f68`.

The reconstruction is [`device_wrapper_operations.c`](../src/reconstructed/device_wrapper_operations.c), ordinary C++ with no assembly. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference; this is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](device-wrapper-operations-byteexact-report.json) has zero unmatched bytes. Historical names, interface method ownership, translation-unit membership, and final link order remain unverified.
