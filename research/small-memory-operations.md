# Small memory operations

Status: **raw byte-exact**, 94/94 bytes across two functions. `SwapByteRanges` and `WriteRecordFields` are descriptive names; no historical symbols are claimed.

`SwapByteRanges` exchanges two byte ranges in place until the postdecremented count reaches zero, with a direct exit when the ranges have the same start address. `WriteRecordFields` stores a byte and a repeated group of 16-bit values in the observed object fields at `+0x68` through `+0x72`. Its stack arguments behave as dword values whose low words are truncated into the object fields.

The reconstructions in `src/reconstructed/byte_range_swap.c` and `src/reconstructed/record_field_write.c` are ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT, with `SwapByteRanges` at candidate RVA `0x1000` and `WriteRecordFields` at `0x1030`. The strict unmasked comparison in [the report](small-memory-operations-byteexact-report.json) matched all 94 reference bytes. Complete object layout, historical naming, translation-unit boundaries, and final link order remain unverified.
