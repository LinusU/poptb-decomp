# Small object copy operations

Status: **raw byte-exact**, 48/48 bytes. Names are descriptive; no historical ownership is claimed.

- `StoreByteA0IfValid` stores its second byte argument at object byte `+0xa0` unless it is `0xff`. Three direct calls support the entry, beginning at `0x00008c30`.
- `LoadGlobalIntoField30` copies global dword `0x5d54c8` into object dword `+0x30`. Its entry VA is embedded at `.data` RVA `0x001d9110`.
- `StoreField30IntoGlobal` copies object dword `+0x30` back to global dword `0x5d54c8`. Its entry VA is embedded at `.data` RVA `0x001d9114`.

The reconstruction is [`small_object_copy_operations.c`](../src/reconstructed/small_object_copy_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](small-object-copy-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
