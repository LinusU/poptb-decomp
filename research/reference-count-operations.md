# Reference count operations

Status: **raw byte-exact**, 52/52 bytes across two methods. Names are descriptive; no historical ownership is claimed.

`AddReference` passes the address of the dword at object offset `+0x04` to external table slot `0xd0c6b8`. `ReleaseReference` passes the same address to slot `0xd0c6b4`; when the result is zero it conditionally invokes virtual slot `+0x08` with argument one, then returns zero, otherwise it reloads and returns the count field. Their entry VAs are embedded at `.rdata` RVAs `0x00193e3c` and `0x00193e38` respectively, and are duplicated in the related vtable at `0x00193e64` and `0x00193e60`.

The reconstruction is [`reference_count_operations.c`](../src/reconstructed/reference_count_operations.c), ordinary C++ with no assembly. The external table is modeled through the project's spanning byte-array layout so the linked candidate contains the same absolute memory operands as the reference. The strict unmasked comparison in [the report](reference-count-operations-byteexact-report.json) has zero unmatched bytes. Historical names, exact interface ownership, translation-unit membership, and final link order remain unverified.
