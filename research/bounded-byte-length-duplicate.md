# Duplicate bounded byte length scan

Status: **raw byte-exact**, 44/44 bytes.

`BoundedByteLengthDuplicate` at RVA `0x0016c710` has byte-for-byte the same 44-byte body as `BoundedByteLength` at RVA `0x00164d60`; the earlier range's extra byte is trailing `int3` padding. The existing ordinary-C implementation in `src/reconstructed/bounded_length_operations.c` therefore represents both copies. The exact candidate bytes were independently produced by the pinned MSVC 4.2 `/O2 /MT` probe in `build/bounded-length-final/bounded_length_operations.exe` and compared in `research/bounded-byte-length-duplicate-byteexact-report.json` using `research/bounded-byte-length-duplicate-ranges.json`.

This is evidence for a duplicated CRT/compiler-support implementation, not yet evidence for the original object-file or link-order placement. No assembly is used.
