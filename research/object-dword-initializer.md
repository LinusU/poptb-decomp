# Object dword initializer

Status: **raw byte-exact**, 113/113 bytes. The name is descriptive; no historical object type is claimed.

`0x00120740` receives an object in `ecx`, stores 1 at `+0xd18` and `0x7f` at `+0x6c4`, and zeroes fifteen other dword fields in a fixed order. The entry has no direct `call rel32` site in the scan, but the exact entry VA is embedded at `.rdata` RVA `0x0018f6cc`, consistent with a virtual-method or callback table reference.

The reconstruction is [`object_dword_initializer.c`](../src/reconstructed/object_dword_initializer.c), ordinary C with no assembly. The reusable zero temporary reproduces the reference's single `xor eax,eax` and ordered dword stores. The strict unmasked comparison in [the report](object-dword-initializer-byteexact-report.json) matches all 113 reference bytes with zero unmatched candidate bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
