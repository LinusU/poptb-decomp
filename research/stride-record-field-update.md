# Stride-record field update

Status: **raw byte-exact**, 29/29 bytes. The names are descriptive; no historical ownership is claimed.

`SetRecord45Fields` at `0x00030e40` sign-extends a byte index, selects a 45-byte record based at `0x683b92`, sets bit `0x10` in the dword at record offset `0x21`, and stores the word argument at record offset `0x12`. A direct-call scan found six callers, beginning at RVA `0x0008ea9f`.

The reconstruction is [`stride_record_field_update.c`](../src/reconstructed/stride_record_field_update.c), ordinary C with no assembly. An explicitly packed record type preserves the observed offsets and 45-byte stride. The harness uses controlled spanning-array placement for the record table; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](stride-record-field-update-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](stride-record-field-update-ranges.json). Historical names, record ownership, translation-unit membership, and final link order remain unverified.
