# Indirect and record operations

Status: **raw byte-exact**, 84/84 bytes across six functions. The names are descriptive; no historical ownership is claimed.

- `InvokeObject30A` at `0x00174bf0` passes the object field at `+0x30` through external indirect slot `0xd0c6f0`. A direct-call scan found one caller at RVA `0x0017472b`.
- `InvokeObject30B` at `0x00174c00` passes the same field through external indirect slot `0xd0c680`. A direct-call scan found one caller at RVA `0x001749dc`.
- `InvokeIndirectValue` at `0x00127b80` forwards its argument through external indirect slot `0xd0c6e0`. A direct-call scan found one caller at RVA `0x0016f42a`.
- `StoreGlobalInField28` at `0x000c5990` copies dword `0x5d54cc` into object field `+0x28`. Its entry VA is embedded at `.data` RVA `0x001d9498`.
- `StoreField28InGlobal` at `0x000c59a0` copies object field `+0x28` back to dword `0x5d54cc`. Its entry VA is embedded at `.data` RVA `0x001d949c`.
- `StoreIncrementedRecordByte` at `0x00030fc0` sign-extends a byte index, selects a 45-byte record based at `0x683b92`, and stores the incremented byte argument at record offset `0x1f`. A direct-call scan found one caller at RVA `0x000fb5d2`.

The reconstruction is [`indirect_record_operations.c`](../src/reconstructed/indirect_record_operations.c), ordinary C++ with no assembly. Explicit packed records preserve the observed offsets and stride. The harness uses controlled spanning-array placement for globals, record tables, and indirect slots; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](indirect-record-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indirect-record-operations-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.
