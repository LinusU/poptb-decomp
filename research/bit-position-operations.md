# Bit position operations

Status: **raw byte-exact**, 50/50 bytes. Names are descriptive; no historical class or method ownership is claimed.

`SetBitPosition` stores eight times its position argument at object dword `+0x11c4`; its entry VA is embedded at `.rdata` RVA `0x001940f8`. `InvokeBitTarget4` forwards its argument to virtual slot `+0x04` of the target object at `+0x440c` and then clears word `+0x2404`; its entry VA is embedded at `.rdata` RVA `0x00194b80`.

The reconstruction is [`bit_position_operations.c`](../src/reconstructed/bit_position_operations.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the reference receiver reload exactly. The strict unmasked comparison in [the report](bit-position-operations-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
