# Device triple invocations

Status: **raw byte-exact**, 202/202 bytes across two methods. Names are descriptive; no historical ownership is claimed.

`InvokeSwapped` copies a three-dword input vector to a stack triple, swapping the second and third fields when the low bit of object field `+0x08` is clear. It then invokes external table slot `0xd0c7e4` with the object handle at `+0x0c`, the first method argument, zero, the stack triple, and input fields `+0x18` and `+0x1c`. Its entry VA is embedded at `.rdata` RVA `0x00193fa8`.

`InvokeCopied` builds a 16-byte stack record beginning with size `0x10` followed by the input vector. It invokes external table slot `0xd0c7e0`; the middle arguments are `(first,0)` when the first method argument is nonzero and `(0,1)` when it is zero. Its entry VA is embedded at `.rdata` RVA `0x00193f90`.

Both methods use the same device-result convention as the neighboring wrappers: a nonzero external result maps to zero and a zero external result maps to `-1`. The reconstruction is [`device_triple_invocations.c`](../src/reconstructed/device_triple_invocations.c), ordinary C++ with no assembly. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference. The strict unmasked comparison in [the report](device-triple-invocations-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
