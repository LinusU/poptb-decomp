# Device wrapper operations

Status: **raw byte-exact**, 231/231 bytes across seven entries. Names are descriptive; no historical ownership is claimed.

The family is part of the same embedded device-vtable cluster around `.rdata` RVA `0x00193f58`:

| RVA | descriptive name | bytes | embedded entry evidence |
|---|---|---:|---|
| `0x0016fa10` | `EmptyScalar` | 3 | `.rdata` RVA `0x00193f70` |
| `0x0016fa20` | `InvokeSlot800` | 50 | `.rdata` RVA `0x00193f58` |
| `0x0016fa60` | `GetFlags` | 4 | `.rdata` RVA `0x00193f7c` |
| `0x0016fa70` | `InvokeSlot7fc` | 50 | `.rdata` RVA `0x00193f5c` |
| `0x0016fab0` | `InvokeSlot804` | 26 | `.rdata` RVA `0x00193f60` |
| `0x00170070` | `InvokeSlot7cc` | 50 | `.rdata` RVA `0x00193f9c` |
| `0x001700b0` | `InvokeSlot7c8` | 48 | `.rdata` RVA `0x00193f94` |

The guarded invocations first invoke virtual slot zero and then forward to external table slots `0xd0c800`, `0xd0c7fc`, `0xd0c7cc`, or `0xd0c7c8`. `InvokeSlot804` is the unguarded mode-one invocation through `0xd0c804`. As with the neighboring wrappers, a nonzero external result maps to zero and a zero external result maps to `-1`.

The reconstruction is [`device_wrapper_operations.c`](../src/reconstructed/device_wrapper_operations.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](device-wrapper-operations-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
