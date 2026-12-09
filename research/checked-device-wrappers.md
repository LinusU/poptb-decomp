# Checked device wrapper operations

Status: **raw byte-exact**, 300/300 bytes across six methods. Names are descriptive; no historical ownership is claimed.

Each method first invokes virtual slot `+0x00` and returns `-1` when that predicate is zero. It then invokes a function pointer stored in the external-interface table, passing the device handle at object offset `+0x0c` and the method-specific argument list. Each converts a zero interface result to zero and a nonzero result to `-1` using the reference's `cmp`/`adc` form.

| method | table slot | embedded entry evidence |
| --- | ---: | --- |
| `InvokeSlot804Checked` | `0xd0c804` | `.rdata` RVA `0x00193f54` |
| `InvokeSlot800Checked` | `0xd0c800` | `.rdata` RVA `0x00193f58` |
| `InvokeSlot7fcChecked` | `0xd0c7fc` | `.rdata` RVA `0x00193f5c` |
| `InvokeSlot7d0Checked` | `0xd0c7d0` | `.rdata` RVA `0x00193fa0` |
| `InvokeSlot7ccChecked` | `0xd0c7cc` | `.rdata` RVA `0x00193f9c` |
| `InvokeSlot7c8Checked` | `0xd0c7c8` | `.rdata` RVA `0x00193f94` |

The reconstruction is [`checked_device_wrapper_operations.c`](../src/reconstructed/checked_device_wrapper_operations.c), ordinary C++ with no assembly. Direct virtual dispatch naturally reproduces MSVC 4.2's receiver reload and vtable call. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference; this is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](checked-device-wrappers-byteexact-report.json) has zero unmatched bytes. Historical names, interface method ownership, exact argument meanings, translation-unit membership, and final link order remain unverified.
